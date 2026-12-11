#!/usr/bin/env bash

conan --version

if [ ! -d "wavacity" ]
then
    git clone https://github.com/audacity/audacity
fi

mkdir -p build

cd build

cmake_options=(
    -G "Unix Makefiles"
    -DCMAKE_BUILD_TYPE=Release
    -Dwavacity_lib_preference=system # Change the libs default to 'system'
    -Dwavacity_obey_system_dependencies=On # And force it!
    -Dwavacity_use_wxwidgets=local # wxWidgets 3.1 is not available
    -Dwavacity_use_expat=system
    -Dwavacity_use_lame=system
    -Dwavacity_use_sndfile=system
    -Dwavacity_use_soxr=system
    -Dwavacity_use_portaudio=local # System portaudio is not yet usable
    -Dwavacity_use_sqlite=local # We prefer using the latest version of SQLite
    -Dwavacity_use_ffmpeg=loaded
    -Dwavacity_use_id3tag=system # This library has bugs, that are fixed in *local* version
    -Dwavacity_use_nyquist=local # This library is not available
    -Dwavacity_use_vamp=local # The dev package for this library is not available
    -Dwavacity_use_ogg=system
    -Dwavacity_use_vorbis=system
    -Dwavacity_use_flac=system
    -Dwavacity_use_lv2=system
    -Dwavacity_use_midi=system
    -Dwavacity_use_portmixer=local # This library is not available
    -Dwavacity_use_portsmf=system
    -Dwavacity_use_sbsms=local # We prefer using the latest version of sbsms
    -Dwavacity_use_soundtouch=system
    -Dwavacity_use_twolame=system
    -Dwavacity_has_networking=yes
    -Dwavacity_use_curl=system
)

cmake "${cmake_options[@]}" ../wavacity

exit_status=$?

if [ $exit_status -ne 0 ]; then
    exit $exit_status
fi

make -j`nproc`

cd bin/Release
mkdir -p "Portable Settings"

ls -la .
