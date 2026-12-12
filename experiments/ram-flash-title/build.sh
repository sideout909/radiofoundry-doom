#!/usr/bin/env bash
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
dir="$root/experiments/ram-flash-title"
cross=${CSKY_PREFIX:-"$root/../../tools/csky-toolchain/bin/csky-elf"}
mkdir -p "$dir/build"
"$cross-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -Wall -Wextra -Werror -I"$root/drivers/display/st7735" -ffreestanding -ffunction-sections -fdata-sections -fno-builtin -fno-stack-protector -fno-pic -nostdlib -nostartfiles -Wl,--gc-sections,--build-id=none,-Map,"$dir/build/diag.map" -T "$dir/layout.ld" "$dir/start.S" "$dir/main.c" "$root/drivers/display/st7735/st7735.c" "$root/experiments/flash-cache/flash_cache.c" "$root/experiments/title-stream/title_stream.c" -o "$dir/build/diag.elf"
"$cross-objcopy" -O binary "$dir/build/diag.elf" "$dir/build/diag.bin"
"$cross-size" "$dir/build/diag.elf"
sha256sum "$dir/build/diag.bin"
