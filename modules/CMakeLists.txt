#[[
A directory of directories of module targets.  Sub-directories group modules in
some common area of functionality, such as import/export, and each group becomes
a cluster in the modules.dot file generated at configuration time.
]]

# Include the modules that we'll build

# The list of module sub-folders is ordered so that each folder occurs after any
# others that it depends on
set( FOLDERS
   etc
   import-export
   track-ui
   scripting
   nyquist
   sharing
)

foreach( FOLDER ${FOLDERS} )
   add_subdirectory("${FOLDER}")
endforeach()

if( WASM )
   get_directory_property( MODULES DIRECTORY import-export DEFINITION MODULES )
   set( wasm_modules )
   foreach( module IN LISTS MODULES )
      list( APPEND wasm_modules "$<TARGET_FILE:${module}>" )
   endforeach()
   if( TARGET lib-ffmpeg-support )
      list( APPEND wasm_modules "$<TARGET_FILE:lib-ffmpeg-support>" )
   endif()
   file( GENERATE OUTPUT "${CMAKE_BINARY_DIR}/wasm-modules.mk"
      CONTENT "FORMAT_ARCHIVES := $<JOIN:${wasm_modules}, >\n" )
endif()

#propagate collected edges and subgraphs up to root CMakeLists.txt
set( GRAPH_EDGES "${GRAPH_EDGES}" PARENT_SCOPE )
set( GRAPH_SUBGRAPHS "${GRAPH_SUBGRAPHS}" PARENT_SCOPE )
