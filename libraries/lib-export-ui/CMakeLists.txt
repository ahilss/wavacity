#[[
UI extension for exporting classes.
]]

set( SOURCES
   ExportOptionsUIServices.cpp
   ExportOptionsUIServices.h
)
set( LIBRARIES
   lib-shuttlegui-interface
)
wavacity_library( lib-export-ui "${SOURCES}" "${LIBRARIES}"
   "" ""
)
