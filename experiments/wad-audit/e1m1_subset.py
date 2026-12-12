#!/usr/bin/env python3
"""Build a conservative E1M1-only IWAD for private feasibility testing."""
import argparse
import hashlib
import re
import struct
from pathlib import Path

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('input', type=Path)
p.add_argument('output', type=Path)
a = p.parse_args()
if a.input.resolve() == a.output.resolve():
    p.error('input and output must differ')
b = a.input.read_bytes()
if hashlib.md5(b).hexdigest() != 'f0cefca49926d00903cf57551d901abe':
    p.error('expected original Doom shareware 1.9 IWAD')
magic, count, directory = struct.unpack_from('<4sII', b)
if magic != b'IWAD' or directory + count * 16 > len(b):
    p.error('invalid IWAD directory')
entries = [struct.unpack_from('<II8s', b, directory + i * 16) for i in range(count)]
expected = [b'THINGS', b'LINEDEFS', b'SIDEDEFS', b'VERTEXES', b'SEGS', b'SSECTORS', b'NODES', b'SECTORS', b'REJECT', b'BLOCKMAP']
remove = set()
for i, (_, _, raw) in enumerate(entries):
    name = raw.rstrip(b'\0')
    if re.fullmatch(rb'E[1-9]M[1-9]', name) and name != b'E1M1':
        if [x[2].rstrip(b'\0') for x in entries[i+1:i+11]] != expected:
            p.error(f'unexpected map layout for {name!r}')
        remove.update(range(i, i + 11))
output = bytearray(b'\0' * 12)
index = []
for i, (pos, size, name) in enumerate(entries):
    if pos + size > len(b):
        p.error('lump exceeds input')
    if i not in remove:
        index.append((len(output), size, name))
        output.extend(b[pos:pos+size])
offset = len(output)
for entry in index:
    output.extend(struct.pack('<II8s', *entry))
struct.pack_into('<4sII', output, 0, b'IWAD', len(index), offset)
a.output.write_bytes(output)
print(f'original: {len(b)} bytes; E1M1-only: {len(output)} bytes; removed {len(remove)} map lumps')
