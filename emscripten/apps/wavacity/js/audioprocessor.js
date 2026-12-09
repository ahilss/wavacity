// Thread-local:
var threadInfoStruct = 0; // Info area for this thread in Emscripten HEAP (shared). If zero, this worker is not currently hosting an executing pthread.

var noExitRuntime;

// Cannot use console.log or console.error in a web worker, since that would risk a browser deadlock! https://bugzilla.mozilla.org/show_bug.cgi?id=1049091
// Therefore implement custom logging facility for threads running in a worker, which queue the messages to main thread to print.
var Module = {};

var ENVIRONMENT_IS_PTHREAD = true;

var wasmModule = null;
var wasmMemory = null;
var buffer;

function threadPrint() {
  var text = Array.prototype.slice.call(arguments).join(' ');
  console.log(text);
}
function threadPrintErr() {
  var text = Array.prototype.slice.call(arguments).join(' ');
  console.error(text);
  console.error(new Error().stack);
}

var out = threadPrint;
var err = threadPrintErr;

Module['instantiateWasm'] = function(info, receiveInstance) {
  // Instantiate from the module posted from the main thread.
  // We can just use sync instantiation in the worker.
  var instance = new WebAssembly.Instance(wasmModule, info);
  // We don't need the module anymore; new threads will be spawned from the main thread.
  receiveInstance(instance); // The second 'module' parameter is intentionally null here, we don't need to keep a ref to the Module object from here.
  delete Module['wasmModule'];
  Module['wasmModule'] = null;
  return instance.exports;
}

var performance = {
  now: function () { return new Date().getTime(); }
};

var postMessage = null;

var BYTES_PER_SAMPLE = Float32Array.BYTES_PER_ELEMENT;
var MAX_CHANNEL_COUNT = 32;
var RENDER_QUANTUM_FRAMES = 128;

class WASMWorkletProcessor extends AudioWorkletProcessor {
  constructor(options) {
    super(options);

    var processorOptions = options.processorOptions;

    wasmModule = processorOptions.wasmModule;
    wasmMemory = processorOptions.wasmMemory;
    buffer = wasmMemory.buffer;

    Module['wasmModule'] = wasmModule;
    Module['wasmMemory'] = wasmMemory;
    Module['buffer'] = wasmMemory.buffer;
    Module['ENVIRONMENT_IS_PTHREAD'] = true;
    Module['__performance_now_clock_drift'] = 0.0;

    postMessage = this.port.postMessage.bind(this.port);

    loadRuntime();

    var stackMax = processorOptions.stackBase;
    var stackTop = processorOptions.stackBase + processorOptions.stackSize;

    Module['_emscripten_stack_set_limits'](stackTop, stackMax);
    Module['stackRestore'](stackTop);

    var channelSize = BYTES_PER_SAMPLE * RENDER_QUANTUM_FRAMES;
    var channelAddress = Module._GetSampleBuffer();

    this.totalFrames = 0;
    this.channelData = [];

    for (var i = 0; i < MAX_CHANNEL_COUNT; ++i, channelAddress += channelSize) {
      this.channelData[i] = new Float32Array(buffer, channelAddress, RENDER_QUANTUM_FRAMES);
    }
  }

  process(inputs, outputs, parameters) {
    var input = inputs[0];
    var inputChannelCount = input.length;

    if (inputChannelCount >= 2) {
      for (var i = 0; i < inputChannelCount; ++i) {
        this.channelData[i].set(input[i]);
      }
    } else if (inputChannelCount == 1) {
      this.channelData[0].set(input[0]);
      this.channelData[1].set(input[0]);
    } else {
      this.channelData[0].fill(0);
      this.channelData[1].fill(0);
    }

    try {
      var outFrames = Module._AudioCallback();
      this.totalFrames += outFrames;
    } catch (e) {
      console.log(e.stack);
    }

    //console.log('totalFrames: ' + this.totalFrames + ', time: ' + this.totalFrames / 44100.0);

    var output = outputs[0];
    var outputChannelCount = output.length;

    if (outputChannelCount >= 2) {
      for (var i = 0; i < outputChannelCount; ++i) {
        output[i].set(this.channelData[i]);
      }
    } else if (outputChannelCount === 1) {
      var monoOutput = output[0];
      var channelData0 = this.channelData[0];
      var channelData1 = this.channelData[1];

      for (var i = 0; i < RENDER_QUANTUM_FRAMES; ++i) {
        monoOutput[i] = (channelData0[i] + channelData1[i]) / 2.0;
      }
    }

    return true;
  }
}

registerProcessor('audio-processor', WASMWorkletProcessor);

var loadRuntime = function () {
