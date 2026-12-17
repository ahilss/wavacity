import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtemp, readFile, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { setTimeout as delay } from 'node:timers/promises';

export async function runBrowserCheck(check) {
  const url = new URL(process.argv[2]);
  const embedded = process.argv.includes('--embedded');
  const chrome = process.env.CHROME_BIN ||
    '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome';
  const profile = await mkdtemp(join(tmpdir(), 'wavacity-check-'));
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

  function observeEditor() {
    const positions = new Map();
    window.positions = positions;
    window.draws = new Map();
    const draw = CanvasRenderingContext2D.prototype.fillText;
    CanvasRenderingContext2D.prototype.fillText = function (text, x, y, ...args) {
      const bounds = this.canvas.getBoundingClientRect();

      if (bounds.width && bounds.height) {
        const point = new DOMPoint(x, y).matrixTransform(this.getTransform());
        const sx = bounds.left + point.x * bounds.width / this.canvas.width;
        const sy = bounds.top + point.y * bounds.height / this.canvas.height;
        positions.set(text, [sx, sy]);
        window.draws.set(text + '@' + sx, [text, sx, sy]);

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
        browserError = Error('Editor renderer crashed');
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
    async function pressKey(key, code) {
      for (const type of ['keyDown', 'keyUp']) {
        await send('Input.dispatchKeyEvent', {
          type, key, code: key, windowsVirtualKeyCode: code
        });
      }
    }
    async function clickLabel(label) {
      const [x, y] = await waitFor(
        () => evaluate('window.positions?.get(' + JSON.stringify(label) + ')'),
        label, 60000);
      await click(x + 3, y - 4);
    }

    await send('Page.enable');
    await send('Runtime.enable');
    await send('Inspector.enable');
    await send('Page.addScriptToEvaluateOnNewDocument', {
      source: '(' + observeEditor.toString() + ')()'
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
    await waitFor(() => evaluate(
      "document.title === 'Drake_Stafford' && window.positions.has('Edit')"),
      'the demo track', 90000);
    await check({click, clickLabel, evaluate, pressKey, send, waitFor});

    if (browserError) throw browserError;
  } finally {
    socket?.close();
    if (child.pid && child.exitCode === null) child.kill();
    if (child.pid) await exited;
    await rm(profile, {recursive: true, force: true, maxRetries: 3});
  }
}
