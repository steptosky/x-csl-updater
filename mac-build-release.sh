#!/bin/bash
set -e

source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/setup-qt-env.sh"
echo "QT_PATH=$QT_PATH"

# configure
cmake -S . -B build -G "Unix Makefiles" \
        -DQT_PATH="$QT_PATH" \
        -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64" \
        -DCMAKE_OSX_DEPLOYMENT_TARGET=13.0 \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=Package \
        -DCLEANUP_INSTALL_FIRST=ON

# build
cmake --build build --clean-first --config Release --parallel "$(sysctl -n hw.logicalcpu)"

# install
cmake --install build --config Release
