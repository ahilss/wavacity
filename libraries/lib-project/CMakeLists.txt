#[[
A library defining the top Project object, which is little more than a
container for attached objects built by registered factories, and an event
handler.

Also a global array of existing projects.

Also ProjectStatus, an abstraction of the status bar, just holding some strings
and formatter functions, and emitting events when changed.
]]

set( SOURCES
   Project.cpp
   Project.h
   ProjectFormatVersion.cpp
   ProjectFormatVersion.h
   ProjectStatus.cpp
   ProjectStatus.h
)
set_property( SOURCE ProjectFormatVersion.cpp APPEND PROPERTY COMPILE_DEFINITIONS
   "WAVACITY_PROJECT_FORMAT_VERSION=${WAVACITY_PROJECT_FORMAT_VERSION}"
   "WAVACITY_BASE_PROJECT_FORMAT_VERSION=${WAVACITY_BASE_PROJECT_FORMAT_VERSION}" )
set( LIBRARIES
   lib-registries-interface
   lib-xml-interface
)
wavacity_library( lib-project "${SOURCES}" "${LIBRARIES}"
   "" ""
)
