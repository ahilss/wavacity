import os
sdk = os.environ['WAVACITY_ROOT_DIR'] + '/sdk'
upstream = os.path.join(sdk, '3.1.12-wasm32')
LLVM_ROOT = os.path.join(upstream, 'bin')
BINARYEN_ROOT = upstream
EMSCRIPTEN_ROOT = os.path.join(upstream, 'emscripten')
NODE_JS = os.path.join(sdk, 'node/bin/node')
PYTHON = os.path.join(sdk, 'python/bin/python3')
TEMP_DIR = os.environ['TMPDIR']
