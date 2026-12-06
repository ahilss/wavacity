if (!ENVIRONMENT_IS_PTHREAD) {

var hasAudioContext = typeof AudioContext !== 'undefined'
var hasAudioWorklet = typeof AudioWorkletNode !== 'undefined'

if (!hasAudioWorklet) {
  AudioWorkletNode = function () {
    return {};
  };
}

class SharedWorkletNode extends AudioWorkletNode {

  constructor(context, options, data) {
    super(context, 'audio-processor', options);
  }
}

var defaultSampleRate = hasAudioContext ? new AudioContext().sampleRate : 44100;

var audioContext = null;
var recordStream = null;
var stackSize = 262144;
var stackBase = null;

var showJavascriptError = cwrap('ShowJavascriptError', 'void', ['string']);

var openAudio = async function (enableMicrophone) {
  console.log('openAudio');

  if (!hasAudioContext || !hasAudioWorklet) {
    showJavascriptError('Audio not supported on this browser');
    return;
  }

  var latency = 1024 / 44100;

  if ('queryParams' in Module && 'latency' in Module['queryParams']) {
    latency = parseInt(Module['queryParams']['latency']) / 1000;
  }

  audioContext = new AudioContext({latencyHint: latency});

  console.log('audio latency: ' + Math.round(1000 * latency) + ' ms');
  console.log('output channels: ' + audioContext.destination.channelCount);

  var source;

  if (enableMicrophone) {
    try {
      recordStream = await navigator.mediaDevices.getUserMedia({
        video: false,
        audio: true
      })
    } catch (e) {
      showJavascriptError('Error opening microphone: ' + e.message);
      return;
    };
    source = audioContext.createMediaStreamSource(recordStream);
  } else {
    source = new ConstantSourceNode(audioContext, {offset: 0.0});
  }

  try {
    await audioContext.audioWorklet.addModule('audioprocessor.js?v=266');
  } catch (e) {
    showJavascriptError('Error opening audio: ' + e.message);
    return;
  };

  if (stackBase == null) {
    stackBase = _malloc(stackSize);
  }

  var processorOptions = {
    'wasmModule': wasmModule,
    'wasmMemory': wasmMemory,
    'stackBase': stackBase,
    'stackSize': stackSize
  };

  var workletOptions = {
    processorOptions: processorOptions
  };

  const worklet = new SharedWorkletNode(audioContext, workletOptions);
  source.connect(worklet).connect(audioContext.destination);
  console.log("audio started");
};

var closeAudio = function () {
  console.log('closeAudio');

  if (audioContext) {
    audioContext.close();
    audioContext = null;
  }

  if (recordStream) {
    recordStream.getTracks().forEach(track => track.stop());
    recordStream = null;
  }
};

}
