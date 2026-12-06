# Copyright (c) 2012 The Native Client Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# needed for RLIMIT_CPU
EnableGlibcCompat

ConfigureStep() {

  SetupCrossEnvironment

  local extra_args=""
  if [ "${TOOLCHAIN}" = "pnacl" ]; then
    extra_args="--cc=pnacl-clang"
  elif [ "${TOOLCHAIN}" = "clang-newlib" ]; then
    extra_args="--cc=${CC}"
  elif [ "${TOOLCHAIN}" = "emscripten" ]; then
    extra_args="--cc=${CC} --ar=${AR} --ranlib=${RANLIB} --strip=${STRIP}"
    extra_args+=" --nm=${NACL_TOOLCHAIN_ROOT}/emnm"
  fi

  if [ "${NACL_ARCH}" = "pnacl" ]; then
    extra_args+=" --arch=pnacl"
  elif [ "${NACL_ARCH}" = "arm" ]; then
    extra_args+=" --arch=arm --disable-asm"
  elif [ "${TOOLCHAIN}" = "emscripten" ]; then
    extra_args+=" --arch=wasm32"
  else
    extra_args+=" --arch=x86"
  fi

  LogExecute ${SRC_DIR}/configure \
    --cross-prefix=${NACL_CROSS_PREFIX}- \
    --target-os=linux \
    --enable-static \
    --enable-cross-compile \
    --disable-xlib \
    --disable-programs \
    --disable-inline-asm \
    --disable-ssse3 \
    --disable-mmx \
    --disable-amd3dnow \
    --disable-amd3dnowext \
    --disable-bzlib \
    --disable-libmp3lame \
    --disable-libvorbis \
    --disable-libtheora \
    --disable-libvpx \
    --disable-ffplay \
    --disable-ffserver \
    --disable-swresample \
    --disable-swscale \
    --disable-everything \
    --enable-decoder=aac \
    --enable-decoder=aac_latm \
    --enable-protocol=file \
    --enable-demuxer=mpegvideo \
    --enable-demuxer=aac \
    --enable-demuxer=mov \
    --enable-parser=aac \
    --enable-parser=aac_latm \
    --prefix=${PREFIX} \
    ${extra_args}
}
