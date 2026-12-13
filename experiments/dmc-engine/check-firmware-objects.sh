#!/usr/bin/env bash
# Compile the compact engine's DMC_FW code paths for C-SKY; no firmware link.
set -eu
: "${DMC_SOURCE:?Set DMC_SOURCE to pinned DMC100-Doom checkout}"
: "${DMC_GEN:?Set DMC_GEN to the converter output directory}"
: "${CSKY_PREFIX:?Set CSKY_PREFIX to the C-SKY toolchain prefix}"
out=$(mktemp -d)
trap 'rm -r "$out"' EXIT
incs=(-I"$DMC_SOURCE/engine/stub/include" -I"$DMC_SOURCE/engine" -I"$DMC_SOURCE/port/data" -I"$DMC_SOURCE/port/render" -I"$DMC_SOURCE/port/obj" -I"$DMC_SOURCE/port/math" -I"$DMC_SOURCE/platform" -I"$DMC_SOURCE/port/game" -I"$DMC_SOURCE/port/ovl" -I"$DMC_GEN")
files=("$DMC_SOURCE"/engine/*.c "$DMC_SOURCE"/port/data/*.c "$DMC_SOURCE"/port/render/*.c "$DMC_SOURCE"/port/obj/*.c "$DMC_SOURCE/port/math/trig.c" "$DMC_GEN/info.c" "$DMC_GEN/colormap.c" "$DMC_GEN/trig_tables.c" "$DMC_GEN/view.c")
i=0
for file in "${files[@]}"; do
 case "${file##*/}" in w_wad.c|w_file.c) continue;; esac
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW -ffunction-sections -fdata-sections -ffreestanding -fno-common "${incs[@]}" -c "$file" -o "$out/$i.o"
 i=$((i+1))
done
"$CSKY_PREFIX-ld" -r "$out"/*.o -o "$out/firmware-parts.o"
printf 'DMC_FW: %s C-SKY source files; unlinked combined sections:\n' "$i"
"$CSKY_PREFIX-size" "$out/firmware-parts.o"
printf 'Unresolved hooks (not runnable):\n'
"$CSKY_PREFIX-nm" -u "$out/firmware-parts.o"
