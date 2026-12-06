SRC_DIR="$WAVACITY_SOURCE_ROOT"

DownloadStep() {
  test -f "$SRC_DIR/src/AudacityApp.cpp"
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
    -DwxWidgets_CONFIG_EXECUTABLE=${NACL_PREFIX}/bin/wx-config \
    -Daudacity_conan_enabled=OFF \
    -Daudacity_use_wxwidgets=system \
    -Daudacity_use_expat=system \
    -Daudacity_use_lame=system \
    -Daudacity_use_sndfile=system \
    -Daudacity_use_soxr=system \
    -Daudacity_use_portaudio=system \
    -Daudacity_use_sqlite=local \
    -Daudacity_use_ffmpeg=linked \
    -Daudacity_use_id3tag=system \
    -Daudacity_use_mpg123=system \
    -Daudacity_use_nyquist=ON \
    -Daudacity_use_vamp=off \
    -Daudacity_use_ogg=system \
    -Daudacity_use_vorbis=system \
    -Daudacity_use_flac=system \
    -Daudacity_use_lv2=off \
    -Daudacity_use_midi=off \
    -Daudacity_use_portmixer=off \
    -Daudacity_use_portsmf=off \
    -Daudacity_use_sbsms=off \
    -Daudacity_use_soundtouch=system \
    -Daudacity_use_twolame=off \
    -Daudacity_has_vst3=OFF \
    -Daudacity_use_vst=off"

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
