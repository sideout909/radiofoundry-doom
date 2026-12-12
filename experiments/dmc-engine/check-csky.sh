#!/usr/bin/env bash
# Compile the compact engine components; this is not a final firmware link.
set -eu
: "${DMC_SOURCE:?Set DMC_SOURCE to the pinned DMC100-Doom checkout}"
: "${DMC_GEN:?Set DMC_GEN to converter-generated headers and tables}"
: "${CSKY_PREFIX:?Set CSKY_PREFIX to the C-SKY toolchain prefix}"
out=$(mktemp -d)
trap 'rm -r "$out"' EXIT
includes=(-I"$DMC_SOURCE/engine/stub/include" -I"$DMC_SOURCE/engine" -I"$DMC_SOURCE/port/data" -I"$DMC_SOURCE/port/render" -I"$DMC_SOURCE/port/obj" -I"$DMC_SOURCE/port/math" -I"$DMC_SOURCE/platform" -I"$DMC_SOURCE/port/game" -I"$DMC_SOURCE/port/ovl" -I"$DMC_GEN")
files=("$DMC_SOURCE"/engine/*.c "$DMC_SOURCE"/port/data/*.c "$DMC_SOURCE"/port/render/*.c "$DMC_SOURCE"/port/obj/*.c "$DMC_SOURCE/port/math/trig.c" "$DMC_GEN/info.c" "$DMC_GEN/colormap.c" "$DMC_GEN/trig_tables.c" "$DMC_GEN/view.c")
i=0
for src in "${files[@]}"; do
 case "${src##*/}" in w_wad.c|w_file.c) continue;; esac
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -ffunction-sections -fdata-sections -ffreestanding -fno-common "${includes[@]}" -c "$src" -o "$out/$i.o"
 i=$((i+1))
done
"$CSKY_PREFIX-ld" -r "$out"/*.o -o "$out/combined.o"
printf 'Compiled %s translation units; relocatable object sections:\n' "$i"
"$CSKY_PREFIX-size" "$out/combined.o"
printf 'Unresolved references (platform, frontend and runtime still needed):\n'
"$CSKY_PREFIX-nm" -u "$out/combined.o"

# Link the upstream size-only stubs; this is not executable firmware.
for part in stub_libc stub_platform stub_pump; do
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -ffunction-sections -fdata-sections -ffreestanding -fno-common "${includes[@]}" -c "$DMC_SOURCE/engine/stub/$part.c" -o "$out/$part.o"
done
script_dir=$(cd "$(dirname "$0")" && pwd)
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -nostdlib -nostartfiles -Wl,--gc-sections,-Map,"$out/size.map" -T "$script_dir/size-only.ld" "$out/combined.o" "$out/stub_libc.o" "$out/stub_platform.o" "$out/stub_pump.o" -lgcc -o "$out/size.elf"
printf 'SIZE-ONLY stubbed link (not runnable):\n'
"$CSKY_PREFIX-size" "$out/size.elf"
