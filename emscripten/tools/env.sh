#!/bin/bash
set -eu
repo=$(cd "$(dirname "$0")/../.." && pwd -P)
r="$repo/build/emscripten"
p="$repo/emscripten/tools"
version=$(cat "$p/emscripten-version.txt")
out="$r/out/$version"
em="$r/sdk/$version-wasm32/emscripten"
node="$r/sdk/node-22.16.0/bin"
prefix="$em/system/local"
mkdir -p "$r/tmp/$version" "$out/logs" "$r/out/cache"
exec env -i HOME="$HOME" USER="${USER:-ahilss}" LANG=C LC_ALL=C COPYFILE_DISABLE=1 \
  WAVACITY_SOURCE_ROOT="$repo" WAVACITY_OUT="$out" WAVACITY_DOWNLOAD_CACHE="$r/out/cache" WAVACITY_ROOT_DIR="$r" compiler_dir="$em" prefix="$prefix" PORT_ROOT="$p" \
  PATH="$p:$em:$prefix/bin:$node:$r/sdk/python/bin:/Library/Frameworks/Python.framework/Versions/2.7/bin:/Applications/CMake.app/Contents/bin:/Library/Developer/CommandLineTools/usr/bin:/usr/local/bin:/opt/homebrew/bin:/usr/bin:/bin:/usr/sbin:/sbin" \
  TMPDIR="$r/tmp/$version" EM_CONFIG="$p/config.py" EM_CACHE="$r/cache/$version" \
  NODE_JS="$node/node" EMSDK_PYTHON="$r/sdk/python/bin/python3" \
  EMSCRIPTEN="$r/sdk/$version" EM_VERSION="$version" EMSCRIPTEN_VERSION="$version" \
  WASM_ARCH=wasm32 NACL_ARCH=wasm32 NACL_SDK_ROOT="$r/sdk/pepper_49" \
  PEPPER_VERSION=pepper_49 NACL_GLIBC=0 TOOLCHAIN=emscripten OS_JOBS=8 EMCC_CORES=8 \
  PKG_CONFIG_PATH="$prefix/lib/pkgconfig" PKG_CONFIG_LIBDIR="$prefix/lib/pkgconfig" \
  PYTHONDONTWRITEBYTECODE=1 GIT_TERMINAL_PROMPT=0 \
  GIT_AUTHOR_NAME="Wavacity build" GIT_AUTHOR_EMAIL=build@localhost \
  GIT_COMMITTER_NAME="Wavacity build" GIT_COMMITTER_EMAIL=build@localhost "$@"
