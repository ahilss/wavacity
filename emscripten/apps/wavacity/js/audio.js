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

  const context = new AudioContext({latencyHint: latency});
  audioContext = context;

  console.log('audio latency: ' + Math.round(1000 * latency) + ' ms');
  console.log('output channels: ' + context.destination.channelCount);

  var source;

  if (enableMicrophone) {
    try {
      const stream = await navigator.mediaDevices.getUserMedia({
        video: false,
        audio: {
          echoCancellation: false,
          noiseSuppression: false,
          autoGainControl: false
        }
      });

      if (context !== audioContext) {
        stream.getTracks().forEach(track => track.stop());
        return;
      }
      recordStream = stream;
    } catch (e) {
      if (context === audioContext) {
        closeAudio();
        showJavascriptError('Error opening microphone: ' + e.message);
      }
      return;
    };
    source = context.createMediaStreamSource(recordStream);
  } else {
    source = new ConstantSourceNode(context, {offset: 0.0});
  }

  try {
    await context.audioWorklet.addModule('audioprocessor.js?v=267');
  } catch (e) {
    if (context === audioContext) {
      closeAudio();
      showJavascriptError('Error opening audio: ' + e.message);
    }
    return;
  };

  if (context !== audioContext) {
    return;
  }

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

  const worklet = new SharedWorkletNode(context, workletOptions);
  source.connect(worklet).connect(context.destination);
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
