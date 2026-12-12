#!/usr/bin/env bash
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
cross=${CSKY_PREFIX:-"$root/../../tools/csky-toolchain/bin/csky-elf"}
out="$root/experiments/ram-flash-speed/build"
mkdir -p "$out"
"$cross-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -ffreestanding -ffunction-sections -fdata-sections -fno-builtin -fno-stack-protector -fno-pic -nostdlib -nostartfiles -Wl,--gc-sections,--build-id=none,-Map,"$out/diag.map" -T "$root/experiments/ram-flash-speed/layout.ld" "$root/experiments/ram-flash-speed/start.S" "$root/experiments/ram-flash-speed/main.c" -o "$out/diag.elf"
"$cross-objcopy" -O binary "$out/diag.elf" "$out/diag.bin"
"$cross-size" "$out/diag.elf"
sha256sum "$out/diag.bin"
