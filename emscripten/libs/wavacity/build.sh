SRC_DIR="$WAVACITY_SOURCE_ROOT"

DownloadStep() {
  test -f "$SRC_DIR/src/WavacityApp.cpp"
}

PatchStep() {
  :
}

ExtractStep() {
  :
}

ConfigureStep() {
  EXTRA_CMAKE_ARGS=" \
    -DWASM=1 \
    -DWAVACITY_BUILD_LEVEL=2 \
    -DwxWidgets_CONFIG_EXECUTABLE=${NACL_PREFIX}/bin/wx-config \
    -Dwavacity_conan_enabled=OFF \
    -Dwavacity_use_wxwidgets=system \
    -Dwavacity_use_expat=system \
    -Dwavacity_use_lame=system \
    -Dwavacity_use_sndfile=system \
    -Dwavacity_use_soxr=system \
    -Dwavacity_use_portaudio=system \
    -Dwavacity_use_sqlite=local \
    -Dwavacity_use_ffmpeg=linked \
    -Dwavacity_use_id3tag=system \
    -Dwavacity_use_mpg123=system \
    -Dwavacity_use_nyquist=ON \
    -Dwavacity_use_vamp=off \
    -Dwavacity_use_ogg=system \
    -Dwavacity_use_vorbis=system \
    -Dwavacity_use_flac=system \
    -Dwavacity_use_lv2=off \
    -Dwavacity_use_midi=off \
    -Dwavacity_use_portmixer=off \
    -Dwavacity_use_portsmf=off \
    -Dwavacity_use_sbsms=off \
    -Dwavacity_use_soundtouch=system \
    -Dwavacity_use_twolame=off \
    -Dwavacity_has_vst3=OFF \
    -Dwavacity_use_vst=off"

  DefaultConfigureStep
}

InstallStep() {
  DefaultInstallStep

  for lib in lib-src/libnyquist cmake-proxies/sqlite ; do
    pushd "$lib"
    LogExecute make install "DESTDIR=${DESTDIR}"
    popd
  done 
}
