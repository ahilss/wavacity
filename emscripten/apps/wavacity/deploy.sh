#!/bin/bash

set -e

VERSION=${1?missing version}
CHANNEL=${2:-beta}
BASE_NAME=wavacity
CONFIG=Release
ARCH=wasm32

REMOTE_HOST=dj-app-deploy

if [ ${CHANNEL} == "release" ]; then
  REMOTE_ROOT_DIR="wavacity.com"
else
  REMOTE_ROOT_DIR="${CHANNEL}.wavacity.com"
fi

readonly ROOT_DIR=$(cd "$(dirname "$BASH_SOURCE")" ; pwd)

SDK_VERSION=$(cat "${ROOT_DIR}/../../tools/emscripten-version.txt")
OUT_DIR="${WAVACITY_OUT:-$(cd "${ROOT_DIR}/../../.." && pwd)/build/emscripten/out/$SDK_VERSION}"
BUILD_DIR="${OUT_DIR}/browser/${ARCH}/${CONFIG}"
DIST_DIR="${OUT_DIR}/${VERSION}"
WEB_DIST_DIR="${DIST_DIR}/web"

HTML_FILENAME=${BASE_NAME}.html
HTML_SRC_PATH="${BUILD_DIR}/${HTML_FILENAME}"
HTML_DST_PATH="${WEB_DIST_DIR}/${HTML_FILENAME}"

JS_SRC_FILENAME=${BASE_NAME}.js
JS_DST_FILENAME="${BASE_NAME}_${VERSION}_${ARCH}.js"
JS_SRC_PATH="${BUILD_DIR}/${JS_SRC_FILENAME}"
JS_DST_PATH="${WEB_DIST_DIR}/${JS_DST_FILENAME}"

CRASH_JS_SRC_FILENAME=crash.js
CRASH_JS_DST_FILENAME="crash_${VERSION}.js"
CRASH_JS_SRC_PATH="${BUILD_DIR}/js/${CRASH_JS_SRC_FILENAME}"
CRASH_JS_DST_PATH="${WEB_DIST_DIR}/js/${CRASH_JS_DST_FILENAME}"

AUDIO_JS_SRC_FILENAME=audioprocessor.js
AUDIO_JS_DST_FILENAME="audioprocessor_${VERSION}.js"
AUDIO_JS_SRC_PATH="${BUILD_DIR}/${AUDIO_JS_SRC_FILENAME}"
AUDIO_JS_DST_PATH="${WEB_DIST_DIR}/${AUDIO_JS_DST_FILENAME}"

CSS_SRC_FILENAME=${BASE_NAME}.css
CSS_DST_FILENAME="${BASE_NAME}_${VERSION}.css"
CSS_SRC_PATH="${BUILD_DIR}/css/${CSS_SRC_FILENAME}"
CSS_DST_PATH="${WEB_DIST_DIR}/css/${CSS_DST_FILENAME}"

DATA_SRC_FILENAME=${BASE_NAME}.data
DATA_DST_FILENAME=${BASE_NAME}_${VERSION}.data
DATA_SRC_PATH="${BUILD_DIR}/${DATA_SRC_FILENAME}"
DATA_DST_PATH="${WEB_DIST_DIR}/${DATA_DST_FILENAME}"
DATA_FILE_SIZE=$(($(wc -c <"${DATA_SRC_PATH}")))

WASM_SRC_FILENAME=${BASE_NAME}.wasm
WASM_SRC_PATH="${BUILD_DIR}/${WASM_SRC_FILENAME}"
WASM_FILE_SIZE=$(($(wc -c <"${WASM_SRC_PATH}")))
TOTAL_FILE_SIZE=$(($WASM_FILE_SIZE + $DATA_FILE_SIZE))
WASM_DST_FILENAME="${BASE_NAME}_${VERSION}_${ARCH}.${TOTAL_FILE_SIZE}.wasm"
WASM_DST_PATH="${WEB_DIST_DIR}/${WASM_DST_FILENAME}"

STATIC_PAGES="
privacy.html \
support.html"

STATIC_FILES="
favicon.ico \
fonts/OpenSans-Light.ttf \
fonts/OpenSans-Regular.ttf \
fonts/OpenSans-SemiBold.ttf \
fonts/OpenSans-Bold.ttf \
images/screenshot.png \
images/loading-screenshot.jpg \
js/gtag.js \
js/amplitude-8.1.0-min.js"

LogExecute() {
  echo $*
  $*
}

CreateDistDir() {
  echo "Creating Build directory"

  mkdir -p ${DIST_DIR}
  mkdir -p ${WEB_DIST_DIR}
}

CreateHtml() {
  echo "Creating ${HTML_FILENAME}"

  sed "s/${JS_SRC_FILENAME}/${JS_DST_FILENAME}/g" ${HTML_SRC_PATH} > "${HTML_DST_PATH}"
  sed -i '' "s/${CSS_SRC_FILENAME}/${CSS_DST_FILENAME}/g" "${HTML_DST_PATH}"
  sed -i '' "s/${CRASH_JS_SRC_FILENAME}/${CRASH_JS_DST_FILENAME}/g" \
    "${HTML_DST_PATH}"
}

CreateJs() {
  echo "Creating ${JS_DST_FILENAME}"
  echo "wasm: ${WASM_DST_FILENAME}"

  cp "${JS_SRC_PATH}" "${JS_DST_PATH}"
  sed -i '' "s/${WASM_SRC_FILENAME}/${WASM_DST_FILENAME}/g" "${JS_DST_PATH}"
  sed -i '' "s/${AUDIO_JS_SRC_FILENAME}/${AUDIO_JS_DST_FILENAME}/g" "${JS_DST_PATH}"
  sed -i '' "s/${BASE_NAME}[.]data/${DATA_DST_FILENAME}/g" "${JS_DST_PATH}"
  sed -i '' "s/fetch(binaryFile,/fetchWithProgress(binaryFile,/g" "${JS_DST_PATH}"
  sed -i '' 's/readAsync(binaryFile)/fetchWasmFallback(binaryFile)/g' "${JS_DST_PATH}"
  sed -i '' 's/fetchRemotePackage(REMOTE_PACKAGE_NAME,/fetchDataPackage(REMOTE_PACKAGE_NAME,/g' "${JS_DST_PATH}"

  for hook in 'fetchWithProgress(binaryFile,' 'fetchWasmFallback(binaryFile)' \
              'fetchDataPackage(REMOTE_PACKAGE_NAME,'; do
    if ! grep -Fq "$hook" "${JS_DST_PATH}"; then
      echo "Missing Emscripten download hook $hook" >&2
      exit 1
    fi
  done
}

CreateCrashJs() {
  echo "Creating ${CRASH_JS_DST_FILENAME}"
  mkdir -p "${WEB_DIST_DIR}/js"
  sed "s/APP_VERSION_STRING/${VERSION}/g" "${CRASH_JS_SRC_PATH}" \
    > "${CRASH_JS_DST_PATH}"
}

CreateAudioJs() {
  echo "Creating ${AUDIO_JS_DST_FILENAME}"
  cp ${AUDIO_JS_SRC_PATH} ${AUDIO_JS_DST_PATH}
}

CreateCss() {
  echo "Creating ${CSS_DST_FILENAME}"
  mkdir -p "${WEB_DIST_DIR}/css"
  cp ${CSS_SRC_PATH} ${CSS_DST_PATH}
}

CreateData() {
  echo "Creating ${DATA_DST_FILENAME}"
  cp ${DATA_SRC_PATH} ${DATA_DST_PATH}
}

CreateWasm() {
  echo "Creating ${WASM_DST_FILENAME}"
  cp ${WASM_SRC_PATH} ${WASM_DST_PATH}
}

CreateStaticPages() {
  echo "Creating static pages"
  for file in ${STATIC_PAGES}; do
    SRC_PATH="${ROOT_DIR}/${file}"
    DST_PATH="${WEB_DIST_DIR}/${file}"
    sed "s/${CSS_SRC_FILENAME}/${CSS_DST_FILENAME}/g" "${SRC_PATH}" > "${DST_PATH}"
  done
}

CreateStaticFiles() {
  echo "Creating static files"

  for file in ${STATIC_FILES}; do
    SUBDIR=$(dirname $file)
    if [ ${SUBDIR} != "." ]; then
      mkdir -p "${WEB_DIST_DIR}/${SUBDIR}"
      cp "${ROOT_DIR}/${file}" "${WEB_DIST_DIR}/${SUBDIR}"
    else
      cp "${ROOT_DIR}/${file}" "${WEB_DIST_DIR}"
    fi
  done
}

DeployFile() {
  SUBDIR=$(dirname $FILENAME)

  if [ ${SUBDIR} != "." ]; then
    LogExecute ssh "${REMOTE_HOST}" "mkdir -p ${REMOTE_ROOT_DIR}/${SUBDIR}"
  fi
  LogExecute scp -C "$1" "${REMOTE_HOST}:${REMOTE_ROOT_DIR}/$2"
}

DeployAndZipFile() {
  LOCAL_PATH=$1
  FILENAME=${LOCAL_PATH#*${WEB_DIST_DIR}/}
  REMOTE_PATH="${REMOTE_ROOT_DIR}/${FILENAME}"

  DeployFile "${LOCAL_PATH}" "${FILENAME}"
  LogExecute ssh "${REMOTE_HOST}" "gzip -fc \"${REMOTE_PATH}\" > \"${REMOTE_PATH}.gz\""
  LogExecute ssh "${REMOTE_HOST}" "brotli --quality 9 --input \"${REMOTE_PATH}\" > \"${REMOTE_PATH}.br\""
}

Deploy() {
  DeployAndZipFile "${JS_DST_PATH}"
  DeployAndZipFile "${CRASH_JS_DST_PATH}"
  DeployAndZipFile "${AUDIO_JS_DST_PATH}"
  DeployAndZipFile "${CSS_DST_PATH}"
  DeployAndZipFile "${DATA_DST_PATH}"
  DeployAndZipFile "${WASM_DST_PATH}"

  for FILE in ${STATIC_PAGES}; do
    FILE_LOCAL_PATH="${WEB_DIST_DIR}/${FILE}"
    DeployAndZipFile "${FILE_LOCAL_PATH}"
  done

  for FILE in ${STATIC_FILES}; do
    FILE_LOCAL_PATH="${WEB_DIST_DIR}/${FILE}"
    DeployAndZipFile "${FILE_LOCAL_PATH}"
  done

  DeployAndZipFile "${HTML_DST_PATH}"
}

CreateDistDir
CreateHtml
CreateJs
CreateCrashJs
CreateAudioJs
CreateCss
CreateData
CreateWasm
CreateStaticPages
CreateStaticFiles

if [[ ${2:-} != --package-only ]]; then
  Deploy
fi
