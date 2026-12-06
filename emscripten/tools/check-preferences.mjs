import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtemp, readFile, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { setTimeout as delay } from 'node:timers/promises';

const url = new URL(process.argv[2]);
const embedded = process.argv.includes('--embedded');
const chrome = process.env.CHROME_BIN ||
  '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome';
const profile = await mkdtemp(join(tmpdir(), 'wavacity-prefs-'));
const child = spawn(chrome, [
  '--headless=new', '--disable-background-networking', '--disable-sync',
  '--no-first-run', '--mute-audio', '--window-size=1280,800',
  '--remote-debugging-address=127.0.0.1', '--remote-debugging-port=0',
  '--no-proxy-server',
  '--host-resolver-rules=MAP * ~NOTFOUND, EXCLUDE 127.0.0.1, EXCLUDE localhost',
  '--user-data-dir=' + profile, 'about:blank'
], { stdio: 'ignore' });
const exited = once(child, 'exit');
let socket;
let browserError;
child.on('error', error => { browserError = error; });

async function waitFor(read, label, timeout = 10000) {
  const until = Date.now() + timeout;
  while (Date.now() < until) {
    if (browserError) throw browserError;
    assert.equal(child.exitCode, null, 'Chrome exited during ' + label);
    const value = await read();
    if (value) return value;
    await delay(100);
  }
  throw Error('Timed out waiting for ' + label);
}

function observePreferences() {
  const positions = new Map();
  window.prefPositions = positions;
  window.prefDraws = new Map();
  const draw = CanvasRenderingContext2D.prototype.fillText;
  CanvasRenderingContext2D.prototype.fillText = function (text, x, y, ...args) {
    const bounds = this.canvas.getBoundingClientRect();

    if (bounds.width && bounds.height) {
      const point = new DOMPoint(x, y).matrixTransform(this.getTransform());
      const sx = bounds.left + point.x * bounds.width / this.canvas.width;
      const sy = bounds.top + point.y * bounds.height / this.canvas.height;
      positions.set(text, [sx, sy]);
      window.prefDraws.set(text + '@' + sx, [text, sx, sy]);

      if (text.startsWith('Preferences: ')) window.prefHeading = text;
    }
    return draw.call(this, text, x, y, ...args);
  };
}

try {
  const port = await waitFor(async () => {
    try {
      return (await readFile(join(profile, 'DevToolsActivePort'), 'utf8'))
        .split('\n')[0];
    } catch (error) {
      if (error.code !== 'ENOENT') throw error;
    }
  }, 'Chrome to start', 90000);
  const tabs = await (await fetch('http://127.0.0.1:' + port + '/json/list'))
    .json();
  socket = new WebSocket(tabs.find(tab => tab.type === 'page').webSocketDebuggerUrl);
  await once(socket, 'open');
  let sequence = 0;
  const pending = new Map();
  const contexts = new Map();
  let contextId;
  socket.addEventListener('message', ({data}) => {
    const message = JSON.parse(data);
    if (message.id) {
      const request = pending.get(message.id);
      pending.delete(message.id);
      if (message.error) request.reject(Error(message.error.message));
      else request.resolve(message.result);
    } else if (message.method === 'Runtime.executionContextCreated') {
      const {id, auxData} = message.params.context;
      if (auxData?.isDefault) contexts.set(auxData.frameId, id);
    } else if (message.method === 'Runtime.exceptionThrown') {
      const details = message.params.exceptionDetails;
      browserError = Error(details.exception?.description || details.text);
    } else if (message.method === 'Inspector.targetCrashed') {
      browserError = Error('Preferences renderer crashed');
    }
  });
  function send(method, params = {}) {
    const id = ++sequence;
    return new Promise((resolve, reject) => {
      const timer = setTimeout(() => reject(Error('No reply to ' + method)), 20000);
      pending.set(id, {
        resolve(value) { clearTimeout(timer); resolve(value); },
        reject(error) { clearTimeout(timer); reject(error); }
      });
      socket.send(JSON.stringify({id, method, params}));
    });
  }
  async function evaluate(expression) {
    const reply = await send('Runtime.evaluate', {expression, contextId, returnByValue: true});
    if (reply.exceptionDetails) throw Error(reply.exceptionDetails.text);
    return reply.result.value;
  }
  async function click(x, y) {
    await send('Input.dispatchMouseEvent', {type: 'mouseMoved', x, y});
    for (const type of ['mousePressed', 'mouseReleased']) {
      await send('Input.dispatchMouseEvent', {type, x, y, button: 'left', clickCount: 1});
    }
    await delay(180);
  }
  async function pressArrow(key, code) {
    for (const type of ['keyDown', 'keyUp']) {
      await send('Input.dispatchKeyEvent', {
        type, key, code: key, windowsVirtualKeyCode: code
      });
    }
  }
  async function clickLabel(label) {
    const [x, y] = await waitFor(
      () => evaluate('window.prefPositions?.get(' + JSON.stringify(label) + ')'),
      label, 60000);
    await click(x + 3, y - 4);
  }

  await send('Page.enable');
  await send('Runtime.enable');
  await send('Inspector.enable');
  await send('Page.addScriptToEvaluateOnNewDocument', {
    source: '(' + observePreferences.toString() + ')()'
  });
  const start = embedded ? new URL('/__preview__.html', url) : url;
  await send('Page.navigate', {url: start.href});

  if (embedded) {
    contextId = await waitFor(async () => {
      const {frameTree} = await send('Page.getFrameTree');
      const child = frameTree.childFrames?.find(({frame}) =>
        frame.url === url.href);
      return child && contexts.get(child.frame.id);
    }, 'the embedded editor');
  }
  await waitFor(() => evaluate("document.title === 'Drake_Stafford'"),
    'the demo track', 90000);
  await clickLabel('Edit');
  const menuLabel = await waitFor(() => evaluate(
    "[...window.prefPositions.keys()].find(text => /^Preferences(?:\\.\\.\\.|…)?$/.test(text))"
  ), 'the Preferences menu item');
  await clickLabel(menuLabel);
  const heading = await waitFor(() => evaluate('window.prefHeading'),
    'Preferences dialog');
  const firstPage = heading.slice('Preferences: '.length);
  const [left] = await evaluate('window.prefPositions.get(' + JSON.stringify(firstPage) + ')');
  const [, top] = await evaluate('window.prefPositions.get(window.prefHeading)');
  const [, bottom] = await evaluate("window.prefPositions.get('Cancel')");
  const rows = () => evaluate(`[...window.prefDraws.values()].filter(
    ([label,x,y]) => x >= ${left - 2} && x <= ${left + 45}
      && y > ${top + 4} && y < ${bottom - 22}
  ).sort((a,b) => a[2] - b[2])`);
  const pages = new Map((await rows()).map(row => [row[0], row]));
  assert(['Devices', 'Audio Settings'].includes(firstPage), 'Unexpected first Preferences category ' + firstPage);
  assert(pages.has(firstPage), 'Selected page missing from the category tree');
  async function checkArrow(key, code, page) {
    await pressArrow(key, code);
    const heading = JSON.stringify('Preferences: ' + page);
    await waitFor(() => evaluate('window.prefHeading === ' + heading),
      key + ' to select ' + page);
  }
  await checkArrow('ArrowDown', 40, 'Playback');
  await checkArrow('ArrowUp', 38, firstPage);
  const [, playbackX, playbackY] = pages.get('Playback');
  await click(playbackX + 4, playbackY - 4);
  await checkArrow('ArrowDown', 40, 'Recording');
  await checkArrow('ArrowUp', 38, 'Playback');
  console.log('PREFERENCES_CATEGORY_ARROWS_PASSED');

  const visited = new Set();

  while (visited.size < pages.size) {
    for (const [name, [, x, y]] of pages) {
      if (!visited.has(name)) {
        console.log('PREF_CLICK', name);
        await click(x + 4, y - 4);
        const title = JSON.stringify('Preferences: ' + name);
        await waitFor(() => evaluate('window.prefHeading === ' + title), name);
        console.log('PREF_PAGE', name);
        await pressArrow('ArrowRight', 39);
        await delay(200);
        visited.add(name);
        for (const row of await rows()) pages.set(row[0], row);
      }
    }
    await evaluate('window.prefDraws.clear()');
    await send('Input.dispatchMouseEvent', {
      type: 'mouseWheel', x: left + 10, y: bottom - 50,
      deltaX: 0, deltaY: Math.floor((bottom - top) / 2)
    });
    await delay(250);
    for (const row of await rows()) pages.set(row[0], row);
  }
  const baseline = [
    firstPage, 'Playback', 'Recording', 'Interface', 'Tracks',
    'Tracks Behaviors', 'Spectrograms', 'Import / Export', 'Effects',
    'Shortcuts', 'Mouse'
  ];
  for (const name of baseline) {
    assert(visited.has(name), 'Missing baseline Preferences page: ' + name);
  }

  await clickLabel('Cancel');
  await evaluate('window.prefPositions.clear()');
  await click(66, 12);
  await waitFor(() => evaluate(
    'window.prefPositions.has(' + JSON.stringify(menuLabel) + ')'),
    'the editor to respond after closing Preferences');
  console.log('PREFERENCES_PASSED', JSON.stringify([...visited]));
} finally {
  socket?.close();
  if (child.pid && child.exitCode === null) child.kill();
  if (child.pid) await exited;
  await rm(profile, {recursive: true, force: true, maxRetries: 3});
}
