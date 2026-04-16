#!/usr/bin/env bash
set -e

BUILD_TYPE="${1:-Debug}"

echo "[1/3] Installing dependencies via Conan..."
conan install . --output-folder=build --build=missing -s build_type="$BUILD_TYPE"

echo "[2/3] Configuring CMake..."
cmake -S . -B build \
    -DCMAKE_TOOLCHAIN_FILE="build/conan_toolchain.cmake" \
    -DCMAKE_PREFIX_PATH="build"

echo "[3/3] Building..."
cmake --build build --config "$BUILD_TYPE"

echo "Done. Binary: bin/ac8e"
