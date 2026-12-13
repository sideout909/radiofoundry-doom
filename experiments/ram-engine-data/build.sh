#!/usr/bin/env bash
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
workspace=$(cd "$root/../.." && pwd)
ref="$workspace/references/radiofoundry"
cross=${CSKY_PREFIX:-"$workspace/tools/csky-toolchain/bin/csky-elf"}
dir="$root/experiments/ram-engine-data"
test "$(git -C "$ref" rev-parse HEAD)" = 7298682bc471ae1582daf6973905c7c2a47eb118
engine="$root/third_party/dmc100-doom"
gen=${DMC_GEN:-/tmp/dp10-dmc-doom/build/dp10/gen}
test -f "$gen/dmcdat.h"
mkdir -p "$dir/build"
"$cross-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -Wall -Wextra -Werror -DHRC_XIP_DIVIDER=4 -I"$root/drivers/display/st7735" -I"$engine/engine/stub/include" -I"$engine/engine" -I"$engine/port/data" -I"$gen" -I"$ref/hal" -I"$ref/platform/hrc7000" -I"$engine/platform" -ffreestanding -ffunction-sections -fdata-sections -fno-builtin -fno-stack-protector -fno-pic -nostdlib -nostartfiles -Wl,--gc-sections,--build-id=none,-Map,"$dir/build/diag.map" -T "$dir/layout.ld" "$dir/start.S" "$dir/main.c" "$root/drivers/display/st7735/st7735.c" "$workspace/port/dp10_xip_option/clock.c" "$root/port/dp10/spi_read.c" "$root/port/dp10/nor_dp10.c" "$root/port/dp10/memory_dp10.c" "$engine/port/data/img.c" "$engine/port/data/img_check.c" "$engine/port/data/fat12.c" "$engine/port/data/extents.c" "$engine/port/data/crc32.c" -lgcc -o "$dir/build/diag.elf"
"$cross-objcopy" -O binary "$dir/build/diag.elf" "$dir/build/diag.bin"
"$cross-size" "$dir/build/diag.elf"
sha256sum "$dir/build/diag.bin"
