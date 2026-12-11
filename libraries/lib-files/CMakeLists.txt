#[[
A library of utilities relating generally to files and file names, including
an exception type for file errors.

Also the definition of certain significant file paths, such as the directory
for temporary projects.

Also the global logger which can save to a file.
]]

set( SOURCES
   WavacityLogger.cpp
   WavacityLogger.h
   FileException.cpp
   FileException.h
   FileIO.cpp
   FileIO.h
   FileNames.cpp
   FileNames.h
   PathList.cpp
   PathList.h
   PlatformCompatibility.cpp
   PlatformCompatibility.h
   PlatformCompatibilityWX.cpp # requires a wxWidgets app ; alternative impl needed if not using wxWidgets.
   TempDirectory.cpp
   TempDirectory.h
   wxFileNameWrapper.h
)
set( LIBRARIES
   lib-exceptions-interface
   lib-preferences-interface
)
set(DEFINES
   PRIVATE
      -DWAVACITY_VERSION=${WAVACITY_VERSION}
)
wavacity_library( lib-files "${SOURCES}" "${LIBRARIES}" "${DEFINES}" "")
