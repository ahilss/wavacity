ConfigureStep() {
  EXTRA_CMAKE_ARGS="-DWASM=1 -DPA_BUILD_SHARED=OFF"
  ConfigureStep_CMake
}
