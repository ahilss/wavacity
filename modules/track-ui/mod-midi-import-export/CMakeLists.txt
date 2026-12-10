#[[
Adds MIDI import and export, using the portsmf library
]]

set( SOURCES
   ExportMIDI.cpp
   ImportMIDI.cpp
)
set( LIBRARIES PRIVATE
   Wavacity
)
wavacity_module( mod-midi-import-export "${SOURCES}" "${LIBRARIES}"
   "" "" )
