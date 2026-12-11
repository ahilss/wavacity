include(WxBaseRestrictions)

function( wasm_package target prefix requirement )
   pkg_check_modules( ${prefix} REQUIRED IMPORTED_TARGET GLOBAL "${requirement}" )
   add_library( ${target} ALIAS PkgConfig::${prefix} )
endfunction()

wasm_package( ZLIB::ZLIB wasm_zlib "zlib>=1.2.11" )
wasm_package( expat::expat wasm_expat "expat>=2.1.0" )
wasm_package( libmp3lame::libmp3lame wasm_lame "lame>=3.100" )
wasm_package( libid3tag::libid3tag wasm_id3tag "id3tag>=0.15.1b" )
wasm_package( mpg123::libmpg123 wasm_mpg123 "libmpg123" )
wasm_package( portaudio::portaudio wasm_portaudio "portaudio-2.0>=19" )
wasm_package( SndFile::sndfile wasm_sndfile "sndfile>=1.0.28" )
wasm_package( Opus::opus wasm_opus "opus" )
wasm_package( opusfile::opusfile wasm_opusfile "opusfile" )
set( USE_LIBOPUS ON CACHE INTERNAL "" FORCE )
set( USE_OPUSFILE ON CACHE INTERNAL "" FORCE )
wasm_package( Ogg::ogg wasm_ogg "ogg" )
wasm_package( FLAC::FLAC wasm_flac "flac" )
wasm_package( FLAC::FLAC++ wasm_flacpp "flac++" )
wasm_package( Vorbis::vorbis wasm_vorbis "vorbis" )
wasm_package( Vorbis::vorbisfile wasm_vorbisfile "vorbisfile" )
wasm_package( Vorbis::vorbisenc wasm_vorbisenc "vorbisenc" )
wasm_package( wavpack::wavpack wasm_wavpack "wavpack>=5.2.0" )
set( USE_WAVPACK ON CACHE INTERNAL "" FORCE )
set( USE_LIBFLAC ON CACHE INTERNAL "" FORCE )
set( USE_LIBOGG ON CACHE INTERNAL "" FORCE )
set( USE_LIBVORBIS ON CACHE INTERNAL "" FORCE )
set( USE_SNDFILE ON CACHE INTERNAL "" FORCE )
find_path( wasm_rapidjson_include rapidjson/document.h REQUIRED )
add_library( rapidjson::rapidjson INTERFACE IMPORTED GLOBAL )
target_include_directories( rapidjson::rapidjson INTERFACE "${wasm_rapidjson_include}" )
set( USE_LIBMPG123 ON CACHE INTERNAL "" FORCE )
set( USE_LIBID3TAG ON CACHE INTERNAL "" FORCE )

execute_process(
   COMMAND "${wxWidgets_CONFIG_EXECUTABLE}" --cxxflags
   OUTPUT_VARIABLE wx_cxxflags OUTPUT_STRIP_TRAILING_WHITESPACE
   COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
   COMMAND "${wxWidgets_CONFIG_EXECUTABLE}" --libs adv,base,core,html,net,qa,xml
   OUTPUT_VARIABLE wx_libs OUTPUT_STRIP_TRAILING_WHITESPACE
   COMMAND_ERROR_IS_FATAL ANY
)
separate_arguments( wx_cxxflags UNIX_COMMAND "${wx_cxxflags}" )
separate_arguments( wx_libs UNIX_COMMAND "${wx_libs}" )
add_library( wxwidgets::wxwidgets INTERFACE IMPORTED GLOBAL )
target_compile_options( wxwidgets::wxwidgets INTERFACE ${wx_cxxflags} )
target_link_libraries( wxwidgets::wxwidgets INTERFACE ${wx_libs} )
add_library( wxwidgets::base ALIAS wxwidgets::wxwidgets )
add_library( wxBase ALIAS wxwidgets::wxwidgets )

add_library( libuuid::libuuid INTERFACE IMPORTED GLOBAL )
target_link_libraries( libuuid::libuuid INTERFACE uuid )
