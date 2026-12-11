#!/bin/bash
set -euo pipefail
if [[ -z ${WAVACITY_OUT:-} || ${1:-} != --isolated ]]; then
  root=$(cd "$(dirname "$0")" && pwd -P)
  exec "$root/emscripten/tools/env.sh" "$root/build_emscripten.sh" --isolated
fi
r="$WAVACITY_ROOT_DIR"
app="$WAVACITY_SOURCE_ROOT/emscripten/apps/wavacity"
cd "$PORT_ROOT"
"$r/sdk/python/bin/python3" "$PORT_ROOT/preflight.py"
for port in zlib expat libid3tag flac lame rapidjson mpg123 libogg opus opusfile libvorbis libsndfile wavpack ffmpeg soundtouch soxr portaudio wxwidgets-wasm; do
  bin/webports --from-source -v install "$port"
done
"$WAVACITY_SOURCE_ROOT/emscripten/libs/wxwidgets-wasm/prepare-config.sh"
wx="$prefix/bin/wx-config"
[[ "$(command -v wx-config)" = "$wx" ]]
[[ "$("$wx" --prefix)" = "$prefix" ]]
"$wx" --cxxflags
"$wx" --libs base,core,html
"$r/sdk/python/bin/python3" "$PORT_ROOT/check-wx.py"
bin/webports --no-deps -f -v install wavacity
test -f "$WAVACITY_OUT/build/wavacity/build_wasm32_emscripten/src/private/configunix.h"
cd "$app"
args=("EMSCRIPTEN=$compiler_dir" "V=1")
make -n -B "${args[@]}" > "$WAVACITY_OUT/logs/wrapper-dry-run.log"
if grep -F -e "$HOME/Downloads/" -e "$HOME/transitionsdj/" -e "$HOME/emsdk/" \
    "$WAVACITY_OUT/logs/wrapper-dry-run.log"; then
  exit 1
fi
make -j8 "${args[@]}"
version=$(cat "$PORT_ROOT/wavacity-version.txt")
./deploy.sh "$version" --package-only
echo "Wavacity $version browser bundle: $WAVACITY_OUT/$version/web"
