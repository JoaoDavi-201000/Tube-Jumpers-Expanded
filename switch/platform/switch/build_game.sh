#!/bin/sh
set -eu
: "${DEVKITPRO:?Set DEVKITPRO to the official SDK root}"
: "${TJ_SWITCH_ICU:?Set TJ_SWITCH_ICU to the prepared ICU76.1 install prefix}"
SRC=$(CDPATH='' cd -- "$(dirname -- "$0")/../.." && pwd)
BUILD=${1:-"$SRC/build-switch"}
export PATH="$DEVKITPRO/devkitA64/bin:$DEVKITPRO/tools/bin:$PATH"
cmake -S "$SRC" -B "$BUILD" -DCMAKE_TOOLCHAIN_FILE="$SRC/cmake/devkitpro-switch.cmake" -DCMAKE_BUILD_TYPE=Release \
 -DICU_INCLUDE_DIR="$TJ_SWITCH_ICU/include" -DICU_UC_LIBRARY_RELEASE="$TJ_SWITCH_ICU/lib/libicuuc.a" -DICU_DATA_LIBRARY_RELEASE="$TJ_SWITCH_ICU/lib/libicudata.a"
cmake --build "$BUILD" --target tubejumpers_nro -j3
python3 "$SRC/tools/verify_switch_metadata.py" --nro "$BUILD/TubeJumpers.nro"
