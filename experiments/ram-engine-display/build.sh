#!/usr/bin/env bash
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
workspace=$(cd "$root/../.." && pwd)
ref="$workspace/references/radiofoundry"
cross=${CSKY_PREFIX:-"$workspace/tools/csky-toolchain/bin/csky-elf"}
dir="$root/experiments/ram-engine-display"
test "$(git -C "$ref" rev-parse HEAD)" = 7298682bc471ae1582daf6973905c7c2a47eb118
mkdir -p "$dir/build"
"$cross-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -Wall -Wextra -Werror -DHRC_XIP_DIVIDER=4 -I"$root/drivers/display/st7735" -I"$ref/hal" -I"$ref/platform/hrc7000" -I"$root/third_party/dmc100-doom/platform" -ffreestanding -ffunction-sections -fdata-sections -fno-builtin -fno-stack-protector -fno-pic -nostdlib -nostartfiles -Wl,--gc-sections,--build-id=none,-Map,"$dir/build/diag.map" -T "$dir/layout.ld" "$dir/start.S" "$dir/main.c" "$root/drivers/display/st7735/st7735.c" "$workspace/port/dp10_xip_option/clock.c" "$root/port/dp10/display_pump.c" "$root/port/dp10/display_st7735.c" -lgcc -o "$dir/build/diag.elf"
"$cross-objcopy" -O binary "$dir/build/diag.elf" "$dir/build/diag.bin"
"$cross-size" "$dir/build/diag.elf"
sha256sum "$dir/build/diag.bin"
