#!/usr/bin/env bash
set -eu
: "${DOOM_SOURCE:?Set DOOM_SOURCE to the rp2040-doom checkout}"
: "${CSKY_PREFIX:?Set CSKY_PREFIX to the C-SKY toolchain prefix}"
dir=$(cd "$(dirname "$0")" && pwd)
out=$(mktemp -d)
trap 'rm -r "$out"' EXIT
for file in "$DOOM_SOURCE"/src/doom/*.c; do
    name=$(basename "$file" .c)
    "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os \
        -ffunction-sections -fdata-sections -include string.h -I"$dir/compat" \
        -I"$DOOM_SOURCE/src" -I"$DOOM_SOURCE/src/doom" -c "$file" -o "$out/$name.o"
done
"$CSKY_PREFIX-size" -t "$out"/*.o | tail -1
