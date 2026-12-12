#!/usr/bin/env bash
set -eu
: "${DOOM_SOURCE:?Set DOOM_SOURCE to the rp2040-doom checkout}"
: "${CSKY_PREFIX:?Set CSKY_PREFIX to the C-SKY toolchain prefix}"
out=$(mktemp -d)
trap 'rm -r "$out"' EXIT
: > "$out/config.h"
for name in m_fixed doom/p_map doom/r_main doom/p_tick; do
    "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os \
        -I"$out" -I"$DOOM_SOURCE/src" -I"$DOOM_SOURCE/src/doom" \
        -c "$DOOM_SOURCE/src/$name.c" -o "$out/$(basename "$name").o"
done
"$CSKY_PREFIX-size" "$out"/*.o
