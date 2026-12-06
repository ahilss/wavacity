# wasm-ld exits after printing its version when CMake passes -Wl,-v.
unset(CMAKE_C_VERBOSE_LINK_FLAG)
unset(CMAKE_CXX_VERBOSE_LINK_FLAG)

# CMake reads ABI markers directly from the linked probe.
get_property(probing GLOBAL PROPERTY IN_TRY_COMPILE)
if(probing)
  set(CMAKE_EXECUTABLE_SUFFIX ".wasm")
endif()
