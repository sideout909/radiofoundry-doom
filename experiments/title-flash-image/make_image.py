#!/usr/bin/env python3
"""Create an uncompressed, sector-padded title-only DP10 test image."""
import argparse
import hashlib
import struct
from pathlib import Path

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('wad', type=Path)
p.add_argument('output', type=Path)
a = p.parse_args()
if a.wad.resolve() == a.output.resolve(): p.error('input and output must differ')
b = a.wad.read_bytes()
if hashlib.md5(b).hexdigest() != 'f0cefca49926d00903cf57551d901abe': p.error('expected Doom shareware 1.9 IWAD')
magic, count, directory = struct.unpack_from('<4sII', b)
if magic != b'IWAD' or directory + count * 16 > len(b): p.error('invalid WAD directory')
lumps = {}
for i in range(count):
    pos, length, raw = struct.unpack_from('<II8s', b, directory + i * 16)
    if pos + length > len(b): p.error('invalid lump extent')
    lumps[raw.rstrip(b'\0')] = b[pos:pos+length]
patch = lumps[b'TITLEPIC']
palette = lumps[b'PLAYPAL'][:768]
if len(palette) != 768 or len(patch) != 68168: p.error('unexpected title assets')
# Header: magic, version, palette offset/length, patch offset/length.
header = struct.pack('<8sIIIII', b'DP10TITL', 1, 28, len(palette), 28 + len(palette), len(patch))
image = bytearray(header + palette + patch)
image.extend(b'\xff' * (-len(image) % 4096))
a.output.write_bytes(image)
print(f'image bytes: {len(image)}; SHA-256: {hashlib.sha256(image).hexdigest()}')
print(f'palette: offset 28, length {len(palette)}; patch: offset {28+len(palette)}, length {len(patch)}')
