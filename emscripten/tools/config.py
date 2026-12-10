import os
sdk = os.environ['WAVACITY_ROOT_DIR'] + '/sdk'
EMSCRIPTEN_ROOT = os.environ['compiler_dir']
upstream = os.path.dirname(EMSCRIPTEN_ROOT)
LLVM_ROOT = os.path.join(upstream, 'bin')
BINARYEN_ROOT = upstream
NODE_JS = os.environ['NODE_JS']
PYTHON = os.path.join(sdk, 'python/bin/python3')
TEMP_DIR = os.environ['TMPDIR']
