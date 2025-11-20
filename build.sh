#!/usr/bin/env bash
set -e

PROJECT="stackle"

if [ ! -d "build" ]; then
    echo -e "Setting up CMake build directory..."
    cmake -S . -B build -DCMAKE_BUILD_TYPE=RELEASE -DCMAKE_POLICY_VERSION_MINIMUM='3.5'
fi

echo -e "Building project ${PROJECT}..."
cmake --build build

if [[ "$OSTYPE" == "darwin"* ]]; then
    EXECUTABLE="./build/stackle/stackle"
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    EXECUTABLE="./build/stackle/stackle"
elif [[ "$OSTYPE" == "msys" ]] || [[ "$OSTYPE" == "cygwin" ]]; then
    EXECUTABLE="./build/stackle/stackle.exe"
else
    EXECUTABLE="./build/stackle/stackle"
fi

if [ -f "$EXECUTABLE" ]; then
    echo -e "Running ${PROJECT}..."
    "$EXECUTABLE"
else
    echo -e "Error: Executable not found at $EXECUTABLE"
    echo "Contents of ./build:"
    ls -la ./build
    exit 1
fi