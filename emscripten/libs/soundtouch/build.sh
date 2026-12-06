ConfigureStep() {
  Chmod +x ${SRC_DIR}/configure
  Chmod +x ${SRC_DIR}/config/install-sh
   
  DefaultConfigureStep
}
