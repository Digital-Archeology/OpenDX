#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
if [[ -z ${DX_PREPARED:-} ]]; then
  sudo apt-get update
  sudo apt-get install -y build-essential gcc g++ autoconf automake libtool flex bison pkg-config libmotif-dev libx11-dev libxt-dev libxext-dev libxmu-dev libxpm-dev libxinerama-dev libxi-dev libsm-dev libice-dev libgl1-mesa-dev libglu1-mesa-dev libjpeg-dev zlib1g-dev
fi
export CC=${CC:-gcc} CXX=${CXX:-g++}
export CFLAGS="-O1 -g -std=gnu11 -fcommon ${CFLAGS:-}"
export CXXFLAGS="-O1 -g -std=gnu++14 ${CXXFLAGS:-}"
autoreconf -fi
./configure --prefix="$RUNNER_TEMP/odx" --with-x --without-javadx --without-hdf --without-cdf --without-tiff --without-netcdf --without-magick --disable-dependency-tracking "$@"
for feature in XM GL GLU; do grep -q "^#define HAVE_LIB$feature 1" include/dxconfig.h; done
make -j2
make check
make install
bash scripts/ci-smoke-test.sh "$RUNNER_TEMP/odx/dx"
