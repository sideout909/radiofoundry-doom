#!/usr/bin/env bash
set -eu
: "${DMC_SOURCE:?Set DMC_SOURCE to the pinned DMC100-Doom checkout}"
: "${DMC_GEN:?Set DMC_GEN to generated headers}"
: "${CSKY_PREFIX:?Set CSKY_PREFIX to the C-SKY toolchain prefix}"
here=$(cd "$(dirname "$0")" && pwd)
project=$(cd "$here/../.." && pwd)
DP10_LINK_MODE=hybrid bash "$project/experiments/dmc-engine/build-ram-engine.sh"
tmp=$(mktemp -d)
trap 'rm -r "$tmp"' EXIT
cp "$project/experiments/dmc-engine/build-hybrid-ram/engine.bin" "$tmp/payload.bin"
cat > "$tmp/payload.S" <<'PAYLOAD'
.section .payload,"a",@progbits
.global _binary_payload_bin_start
.global _binary_payload_bin_end
_binary_payload_bin_start:
.incbin "payload.bin"
_binary_payload_bin_end:
PAYLOAD
(cd "$tmp" && "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -c payload.S -o payload.o)
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -ffreestanding -fno-builtin -ffunction-sections -c "$here/start.S" -o "$tmp/start.o"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -ffreestanding -fno-builtin -ffunction-sections -c "$here/boot.c" -o "$tmp/boot.o"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -nostdlib -nostartfiles -Wl,--gc-sections,-Map,"$tmp/hybrid.map" -T "$here/flash.ld" "$tmp/start.o" "$tmp/boot.o" "$tmp/payload.o" -o "$tmp/hybrid.elf"
dest=${HYBRID_OUTPUT:-"$here/build"}
mkdir -p "$dest"
cp "$tmp/hybrid.elf" "$dest/hybrid.elf"
cp "$tmp/hybrid.map" "$dest/hybrid.map"
"$CSKY_PREFIX-objcopy" -O binary "$tmp/hybrid.elf" "$dest/hybrid.bin"
"$CSKY_PREFIX-size" "$dest/hybrid.elf"
sha256sum "$dest/hybrid.bin"
