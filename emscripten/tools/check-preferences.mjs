import assert from 'node:assert/strict';
import { setTimeout as delay } from 'node:timers/promises';
import { runBrowserCheck } from './run-browser-check.mjs';

await runBrowserCheck(async ({
  click, clickLabel, evaluate, pressKey, send, waitFor
}) => {
  await clickLabel('Edit');
  const menuLabel = await waitFor(() => evaluate(
    "[...window.positions.keys()].find(text => /^Preferences(?:\\.\\.\\.|…)?$/.test(text))"
  ), 'the Preferences menu item');
  await clickLabel(menuLabel);
  const heading = await waitFor(() => evaluate('window.prefHeading'),
    'Preferences dialog');
  const firstPage = heading.slice('Preferences: '.length);
  const [left] = await evaluate('window.positions.get(' + JSON.stringify(firstPage) + ')');
  const [, top] = await evaluate('window.positions.get(window.prefHeading)');
  const [, bottom] = await evaluate("window.positions.get('Cancel')");
  const rows = () => evaluate(`[...window.draws.values()].filter(
    ([label,x,y]) => x >= ${left - 2} && x <= ${left + 45}
      && y > ${top + 4} && y < ${bottom - 22}
  ).sort((a,b) => a[2] - b[2])`);
  const pages = new Map((await rows()).map(row => [row[0], row]));
  assert(['Devices', 'Audio Settings'].includes(firstPage), 'Unexpected first Preferences category ' + firstPage);
  assert(pages.has(firstPage), 'Selected page missing from the category tree');
  async function checkArrow(key, code, page) {
    await pressKey(key, code);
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
        await pressKey('ArrowRight', 39);
        await delay(200);
        visited.add(name);
        for (const row of await rows()) pages.set(row[0], row);
      }
    }
    await evaluate('window.draws.clear()');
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
    'Shortcuts'
  ];
  for (const name of baseline) {
    assert(visited.has(name), 'Missing baseline Preferences page: ' + name);
  }

  await clickLabel('Cancel');
  await evaluate('window.positions.clear()');
  await click(66, 12);
  await waitFor(() => evaluate(
    'window.positions.has(' + JSON.stringify(menuLabel) + ')'),
    'the editor to respond after closing Preferences');
  console.log('PREFERENCES_PASSED', JSON.stringify([...visited]));
});
