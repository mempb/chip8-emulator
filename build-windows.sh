#!/bin/bash
set -e

rm -rf build
cmake -G "MinGW Makefiles" -B build -S .
cmake --build build

# bundle Qt (plugins + DLLs), then the MinGW/UCRT64 DLLs the exe needs
windeployqt6 build/CHIP-8.exe
ldd build/CHIP-8.exe | grep -i ucrt64 | awk '{print $3}' | xargs -I{} cp -u {} build/

echo "Build complete. Run with: ./build/CHIP-8.exe"