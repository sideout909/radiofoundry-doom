#!/usr/bin/env bash
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
cross=${CSKY_PREFIX:-"$root/../../tools/csky-toolchain/bin/csky-elf"}
out="$root/experiments/ram-cache-test/build"
mkdir -p "$out"
"$cross-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -ffreestanding -ffunction-sections -fdata-sections -fno-builtin -fno-stack-protector -fno-pic -nostdlib -nostartfiles -Wl,--gc-sections,--build-id=none,-Map,"$out/diag.map" -T "$root/experiments/ram-cache-test/layout.ld" "$root/experiments/ram-cache-test/start.S" "$root/experiments/ram-cache-test/main.c" "$root/experiments/flash-cache/flash_cache.c" -o "$out/diag.elf"
"$cross-objcopy" -O binary "$out/diag.elf" "$out/diag.bin"
"$cross-size" "$out/diag.elf"
sha256sum "$out/diag.bin"
