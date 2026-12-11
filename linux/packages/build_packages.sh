#!/usr/bin/env bash

set -euxo pipefail

scriptLocation=$(dirname "$(readlink -f "$0")")
wavacityLocation=$(readlink -f "$scriptLocation/../..")
workDir="$scriptLocation/work_dir"

mkdir -p "$workDir"

pushd "$workDir"

../prepare_offline_dependencies.sh

tar --exclude '.git' \
    --exclude "wavacity-sources-3.2.0.tar.gz" \
    -C "$wavacityLocation/.." \
    -czf wavacity-sources-3.2.0.tar.gz wavacity

for distro in "$@"
do
    echo "Building $distro"

    imageName="wavacity-packaging-$distro"

    docker build -t $imageName "$scriptLocation/$distro"
    docker run -ti --volume=$workDir:/work_dir --rm --network none $imageName
done

rm wavacity-sources-3.2.0.tar.gz

popd

cp -r $workDir/* ./
rm -R "$workDir"
