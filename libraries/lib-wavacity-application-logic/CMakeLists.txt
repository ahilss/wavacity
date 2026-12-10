#[[
A UI-agnostic, high-level library implementing the behavior of Wavacity.
]]

set( SOURCES
   WavacityApplicationLogic.cpp
   WavacityApplicationLogic.h
   WavacityApplicationLogicTypes.h
)
set( LIBRARIES
   lib-audio-io-interface
   lib-effects-interface
   lib-menus-interface
   lib-project-file-io-interface
   lib-viewport-interface
)
wavacity_library( lib-wavacity-application-logic "${SOURCES}" "${LIBRARIES}"
   "" ""
)
