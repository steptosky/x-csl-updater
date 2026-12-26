#!/bin/bash
set -e

source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/setup-qt-env.sh"
echo "QT_PATH=$QT_PATH"

# configure
cmake -S . -B build -G "Unix Makefiles" \
        -DQT_PATH="$QT_PATH" \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=Package \
        -DCLEANUP_INSTALL_FIRST=ON

# build
cmake --build build --clean-first --config Release --parallel "$(nproc)"

# install
cmake --install build --config Release
