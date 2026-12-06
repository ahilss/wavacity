# Copyright 2014 The Native Client Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

if [ "${NACL_ARCH}" != "wasm32_simd128" ]; then
  EXECUTABLES="pngtest${NACL_EXEEXT} pngvalid${NACL_EXEEXT} pngfix${NACL_EXEEXT}"
fi
