#!/usr/bin/env bash

set -euo pipefail

mkdir -p rpmbuild/SOURCES
cp /work_dir/*.tar.gz ./rpmbuild/SOURCES/

sources=$(ls ./rpmbuild/SOURCES/wavacity-sources-*)
tar_dirname=$(basename ${sources} .tar.gz)
version=$(echo ${tar_dirname} | sed -e 's/wavacity-sources-//g' -e 's/.tar.gz//g' -e 's/-/./g' -e 's/\.[0-9]\++/.r/g')

echo "Wavacity version: ${version}"

buildLevel=2

if [[ "${tar_dirname}" == *alpha* ]]; then
    buildLevel=0
elif [[ "${tar_dirname}" == *beta* ]]; then
    buildLevel=1
fi

echo "Wavacity build level: ${buildLevel}"

#deps=$(ls ./rpmbuild/SOURCES/audacity-dependencies-*)

sed -i -e "s|TMPL_WAVACITY_VERSION|${version}|g" wavacity.spec
sed -i -e "s|TMPL_WAVACITY_SOURCES|${sources}|g" wavacity.spec
sed -i -e "s|TMPL_WAVACITY_TAR_DIRNAME|${tar_dirname}|g" wavacity.spec
#sed -i -e "s|TMPL_WAVACITY_DEPENDENCIES|${deps}|g" wavacity.spec

rpmbuild -ba --rpmfcdebug wavacity.spec

cp -rv ./rpmbuild/RPMS /work_dir
cp -rv ./rpmbuild/SRPMS /work_dir
