#!/usr/bin/env bash
# Build helper. Runs cmake only when CMakeLists.txt is newer than the cache.
set -e
export PICO_SDK_PATH="${PICO_SDK_PATH:-../../pico-sdk}"
mkdir -p build
cd build
if [ ! -f CMakeCache.txt ] || [ ../CMakeLists.txt -nt CMakeCache.txt ]; then
    cmake ..
fi
make
