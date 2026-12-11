#[[
Library for label track.
]]

set( SOURCES
   AnalysisTracks.cpp
   AnalysisTracks.h
   LabelTrack.cpp
   LabelTrack.h
   LabelTrackEditing.cpp
)
set( LIBRARIES
   lib-effects-interface
)
wavacity_library( lib-label-track "${SOURCES}" "${LIBRARIES}"
   "" ""
)
