import assert from 'node:assert/strict';
import { runBrowserCheck } from './run-browser-check.mjs';

await runBrowserCheck(async ({
  click, clickLabel, evaluate, pressKey, send, waitFor
}) => {
  const edit = await evaluate("positions.get('Edit')");
  const generate = await evaluate("positions.get('Generate')");
  const effect = await evaluate("positions.get('Effect')");
  const select = await evaluate("positions.get('Select')");
  const clear = () => evaluate('positions.clear()');
  const has = text => evaluate('positions.has(' + JSON.stringify(text) + ')');
  const escape = () => pressKey('Escape', 27);

  async function history(undo, redo) {
    await clear();
    await click(edit[0] + 4, edit[1] - 4);
    await waitFor(() => has(undo), undo);
    assert(await has(redo), 'Expected ' + redo);
  }

  async function tone() {
    await clear();
    await click(generate[0] + 4, generate[1] - 4);
    await clickLabel('Tone...');
    await waitFor(() => has('Preview'), 'Tone dialog');
  }

  async function amplify() {
    await clear();
    await click(effect[0] + 4, effect[1] - 4);
    await clickLabel('Volume and Compression');
    await clickLabel('Amplify...');
    await waitFor(() => has('Apply'), 'Amplify dialog');
  }

  async function hasWaveform() {
    return evaluate(`(() => {
      const canvas = document.getElementById('canvas');
      const context = canvas.getContext('2d');
      const x = Math.floor(canvas.width / 2);
      const pixels = context.getImageData(x, 0, 1, canvas.height).data;
      let blue = 0;

      for (let i = 0; i < pixels.length; i += 4) {
        if (pixels[i + 2] > pixels[i] + 60) blue++;
      }
      return blue > 40;
    })()`);
  }

  async function closeTone() {
    const [x, y] = await evaluate(`(() => {
      const dialog = [...document.querySelectorAll('.toplevel canvas')]
        .find(canvas => canvas.clientWidth);
      const rect = dialog.getBoundingClientRect();
      return [rect.right - 16, rect.top + 16];
    })()`);
    await click(x, y);
  }

  async function selectAudio(from, to) {
    const mouse = (type, x, buttons) => send('Input.dispatchMouseEvent', {
      type, x, y: 220, button: 'left', buttons, clickCount: 1
    });
    await mouse('mouseMoved', from, 0);
    await mouse('mousePressed', from, 1);
    await mouse('mouseMoved', to, 1);
    await mouse('mouseReleased', to, 0);
  }

  async function dismissSpaceWarning() {
    await waitFor(() => evaluate(`[...positions.keys()].some(
      text => text.includes('not enough room'))`), 'insufficient space warning');
    await clickLabel('OK');
    await history('Undo Split Delete', 'Redo');
  }

  await history('Undo Import', 'Redo');
  const undo = await evaluate("positions.get('Undo Import')");
  await clickLabel('Undo Import');
  await tone();

  // In 0.9.3 Undo removed the temporary track before the close callback.
  await clear();
  await click(edit[0] + 4, edit[1] - 4);
  await click(undo[0] + 4, undo[1] - 4);
  await closeTone();
  await history('Undo', 'Redo Import');
  await escape();

  await tone();
  await clickLabel('Cancel');
  await history('Undo', 'Redo Import');
  await escape();

  await tone();
  await clickLabel('Preview');
  await waitFor(() => has('Stop'), 'Tone preview');
  await clickLabel('Stop');
  await waitFor(() => evaluate(`[...document.querySelectorAll('.toplevel canvas')]
    .filter(canvas => canvas.clientWidth).length === 1`), 'preview to stop');
  await closeTone();
  await history('Undo', 'Redo Import');
  await escape();

  await tone();
  await clickLabel('Generate');
  await history('Undo Tone', 'Redo');
  assert(await hasWaveform(), 'Missing generated waveform');
  await clickLabel('Undo Tone');
  await history('Undo', 'Redo Tone');
  assert(!await hasWaveform(), 'Undo left the tone visible');
  await clickLabel('Redo Tone');
  await history('Undo Tone', 'Redo');
  assert(await hasWaveform(), 'Redo did not restore the waveform');
  console.log('GENERATOR_UNDO_PASSED');
  await escape();

  await click(select[0] + 4, select[1] - 4);
  await clickLabel('All');
  await amplify();
  await clickLabel('Cancel');
  await history('Undo Tone', 'Redo');
  await escape();

  await amplify();
  await clickLabel('Apply');
  await history('Undo Amplify', 'Redo');
  await clickLabel('Undo Amplify');
  await history('Undo Tone', 'Redo Amplify');
  await clickLabel('Redo Amplify');
  await history('Undo Amplify', 'Redo');
  await escape();

  await click(effect[0] + 4, effect[1] - 4);
  await clickLabel('Repeat Amplify');
  await history('Undo Amplify', 'Redo');
  await clickLabel('Undo Amplify');
  await history('Undo Amplify', 'Redo Amplify');
  console.log('EFFECT_UNDO_PASSED');
  await escape();

  await selectAudio(225, 435);
  await history('Undo Amplify', 'Redo Amplify');
  await clickLabel('Copy');
  await selectAudio(510, 565);
  await click(edit[0] + 4, edit[1] - 4);
  await clickLabel('Remove Special');
  await clickLabel('Delete and leave gap');
  await click(525, 220);
  await history('Undo Split Delete', 'Redo');
  await clickLabel('Paste');
  await dismissSpaceWarning();
  await click(edit[0] + 4, edit[1] - 4);

  await click(525, 220);
  await tone();
  await clickLabel('Generate');
  await dismissSpaceWarning();
  console.log('PASTE_AND_GENERATOR_RECOVERY_PASSED');
});
