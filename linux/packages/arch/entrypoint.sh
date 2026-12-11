#!/usr/bin/env bash

set -euo pipefail

cp -v /work_dir/*.tar.gz ./

ls -la .

sources=$(ls wavacity-sources-*)
version=$(echo ${sources} | sed -e 's/wavacity-sources-//g' -e 's/.tar.gz//g' -e 's/-/./g' -e 's/\.[0-9]\++/.r/g')

echo "Wavacity version: ${version}"

buildLevel=2

if [[ "${sources}" == *alpha* ]]; then
    buildLevel=0
elif [[ "${sources}" == *beta* ]]; then
    buildLevel=1
fi

echo "Wavacity build level: ${buildLevel}"

sed -i -e "s|TMPL_WAVACITY_VERSION|${version}|g" PKGBUILD
sed -i -e "s|TMPL_WAVACITY_SOURCES|${sources}|g" PKGBUILD

cat PKGBUILD

makepkg --syncdeps --noconfirm --needed

ls -la /work_dir
id

cp *.zst /work_dir
