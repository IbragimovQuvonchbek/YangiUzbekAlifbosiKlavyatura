#!/bin/sh
# 64 va 32 bitli Windows fayllarini MinGW bilan yig'adi, testlarni Wine'da ishga tushiradi.
set -eu
cd "$(dirname "$0")/.."
PATH="$PWD/.venv/bin:$PATH"
export WINEPREFIX="$PWD/build/wine" WINEDEBUG=-all
mkdir -p build
for arch in x64 x86; do
    dir=build/win-$arch
    cmake -S . -B $dir -G Ninja -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/mingw-$arch.cmake" >/dev/null
    cmake --build $dir
    for t in $(find $dir -name 'test_*.exe'); do
        wine "$t" || { echo "XATO: $t"; exit 1; }
        echo "o'tdi: $t"
    done
done

makensis -V2 -INPUTCHARSET UTF8 -DOUT="$PWD/build/uzbek-new-setup-0.2.0.exe" \
    -DDLL64="$PWD/build/win-x64/windows/uzbek-new.dll" \
    -DDLL86="$PWD/build/win-x86/windows/uzbek-new.dll" windows/installer.nsi
echo "tayyor: build/uzbek-new-setup-0.2.0.exe"
