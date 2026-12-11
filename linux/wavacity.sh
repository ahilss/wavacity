#!/bin/sh

lib="${0%/*}/lib/wavacity"
share="${0%/*}/share/wavacity"

export LD_LIBRARY_PATH="${lib}:${LD_LIBRARY_PATH}"
export WAVACITY_MODULES_PATH="${WAVACITY_MODULES_PATH}:${lib}/modules"
export WAVACITY_PATH="${WAVACITY_PATH}:${share}"

exec "${0%/*}/bin/wavacity" "$@"
