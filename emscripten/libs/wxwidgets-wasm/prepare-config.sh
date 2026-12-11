#!/bin/bash
set -eu

lib="$prefix/lib"
for component in net xml; do
  target="libwx_baseu_${component}-3.1-emscripten.a"
  alias="libwx_wasmunivu_${component}-3.1-emscripten.a"
  test -f "$lib/$target"
  if [[ ! -e "$lib/$alias" ]]; then
    ln -s "$target" "$lib/$alias"
  fi
done
