ConfigureStep() {
  :
}

BuildStep() {
  :
}

InstallStep() {
  MakeDir "${DESTDIR_INCLUDE}"
  LogExecute cp -R "${SRC_DIR}/include/rapidjson" "${DESTDIR_INCLUDE}/"
}
