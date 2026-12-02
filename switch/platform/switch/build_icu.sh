#!/bin/sh
# Execute from any cwd; pass source archive and a fresh work directory.
set -eu
: "${DEVKITPRO:?Official devkitPro SDK root required}"
ICU_ARCHIVE=${1:?Path to original icu4c-76_1-src.tgz}
ICU_WORK=${2:?Writable absolute work directory}
mkdir -p "$ICU_WORK"
tar -xzf "$ICU_ARCHIVE" -C "$ICU_WORK"
mkdir -p "$ICU_WORK/host" "$ICU_WORK/cross/lib" "$ICU_WORK/cross/bin" "$ICU_WORK/install/lib"
(cd "$ICU_WORK/host"; ../icu/source/configure --disable-shared --enable-static --disable-tests --disable-samples --disable-extras --disable-icuio; make -j4)
# ICU has no dedicated newlib platform make rules. Static archive rules are GCC.
cp "$ICU_WORK/icu/source/config/mh-linux" "$ICU_WORK/icu/source/config/mh-unknown"
export PATH="$DEVKITPRO/devkitA64/bin:$DEVKITPRO/tools/bin:$PATH"
(cd "$ICU_WORK/cross"
 CC=aarch64-none-elf-gcc CXX=aarch64-none-elf-g++ AR=aarch64-none-elf-ar RANLIB=aarch64-none-elf-ranlib \
 CFLAGS="-O2 -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE -D__SWITCH__ -DU_CHARSET_IS_UTF8=1 -DUCONFIG_NO_FILE_IO=1 -I$DEVKITPRO/libnx/include" \
 CXXFLAGS="-O2 -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE -D__SWITCH__ -DU_CHARSET_IS_UTF8=1 -DUCONFIG_NO_FILE_IO=1 -I$DEVKITPRO/libnx/include -std=gnu++17" \
 LDFLAGS="-specs=$DEVKITPRO/libnx/switch.specs -L$DEVKITPRO/libnx/lib" LIBS=-lnx \
 ../icu/source/configure --host=aarch64-none-elf --build=x86_64-pc-linux-gnu --with-cross-build="$ICU_WORK/host" --disable-shared --enable-static --disable-tools --disable-tests --disable-samples --disable-extras --disable-icuio --with-data-packaging=static
 make -C stubdata -j4
 make -C common -j4
 mkdir -p data-static
 "$ICU_WORK/host/bin/genccode" -a gcc -e icudt76 -d data-static "$ICU_WORK/icu/source/data/in/icudt76l.dat"
 aarch64-none-elf-gcc -march=armv8-a+crc+crypto -fPIE -c data-static/icudt76l_dat.S -o data-static/icudt76_dat.o
 aarch64-none-elf-ar rcs lib/libicudata.a data-static/icudt76_dat.o)
cp "$ICU_WORK/cross/lib/libicuuc.a" "$ICU_WORK/cross/lib/libicudata.a" "$ICU_WORK/install/lib/"
mkdir -p "$ICU_WORK/install/include"
cp -R "$ICU_WORK/icu/source/common/unicode" "$ICU_WORK/install/include/"
