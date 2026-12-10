# conan_package_options variable can be used to pass additional options to the conan install command.
if( NOT CMAKE_SYSTEM_NAME MATCHES "Windows|Darwin" )
   if( NOT libjpeg_turbo_probed )
      message(STATUS "Probing for libjpeg-turbo 3")
      find_package(libjpeg-turbo 3 QUIET)
      set(libjpeg_turbo_probed True CACHE INTERNAL "")
      mark_as_advanced(libjpeg_turbo_probed)

      if(TARGET libjpeg-turbo::jpeg AND NOT ${_OPT}force_local_jpeg)
         message(STATUS "Found libjpeg-turbo 3")
         message(STATUS "Forcing system version of libjpeg-turbo 3")
         set( ${_OPT}use_jpeg "system" CACHE STRING "Use system libjpeg-turbo" FORCE )
      endif()
   endif()
endif()

wavacity_find_package(ZLIB REQUIRED)
wavacity_find_package(PNG QUIET CONAN_PACKAGE_NAME libpng)
wavacity_find_package(JPEG QUIET CONAN_PACKAGE_NAME libjpeg-turbo)

wavacity_find_package(EXPAT REQUIRED)

wavacity_find_package(wxWidgets REQUIRED FIND_PACKAGE_OPTIONS COMPONENTS adv base core html qa xml net)

wavacity_find_package(libmp3lame REQUIRED)

wavacity_find_package(mpg123 OPTION_NAME libmpg123)

wavacity_find_package(libid3tag)

wavacity_find_package(WavPack)
wavacity_find_package(Ogg OPTION_NAME libogg)
wavacity_find_package(FLAC OPTION_NAME libflac)
wavacity_find_package(Opus OPTION_NAME libopus)
wavacity_find_package(opusfile OPTION_NAME opusfile)
wavacity_find_package(Vorbis OPTION_NAME libvorbis)
wavacity_find_package(SndFile CONAN_PACKAGE_NAME libsndfile OPTION_NAME libsndfile)

# Allow building with ASIO for windows users
cmake_dependent_option(
   ${_OPT}has_asio_support
   "Build Wavacity with ASIO support"
   True
   "WIN32 AND IS_64BIT"
   False
)

# Conan expects Python boolean, CMake will convert values to
# ON/OFF

if( ${_OPT}has_asio_support )
   list(APPEND conan_package_options "use_asio=True")
endif()

if(UNIX AND NOT APPLE)
   find_package(JACK QUIET)

   if( JACK_FOUND )
      list(APPEND conan_package_options  "use_jack=True")
   endif()
endif()

wavacity_find_package(PortAudio REQUIRED)

if( ${_OPT}has_networking )
   wavacity_find_package(ThreadPool REQUIRED)
   wavacity_find_package(CURL REQUIRED CONAN_PACKAGE_NAME libcurl)
endif()

wavacity_find_package(RapidJSON REQUIRED)

wavacity_find_package(PortMidi OPTION_NAME midi)

if(${_OPT}has_crashreports)
   wavacity_find_package(breakpad REQUIRED)
   if(${_OPT}crashreport_backend STREQUAL crashpad)
      wavacity_find_package(crashpad REQUIRED)
   endif()
endif()

if(${_OPT}has_vst3)
   wavacity_find_package(vst3sdk REQUIRED)
endif()

if( ${_OPT}has_tests )
   wavacity_find_package(Catch2 REQUIRED)
endif()

if(NOT CMAKE_SYSTEM_NAME MATCHES "Darwin|Windows")
   find_package(libuuid REQUIRED)
endif()
