#!/usr/bin/env python3
"""Make a private, 8 kHz sound-effects pack from the Doom shareware IWAD."""
import argparse
import hashlib
from pathlib import Path
import re
import struct

SIZE = 0x80000
WAD_HASH = '1d7d43be501e67d927e415e0b8f3e29c3bf33075e859721816f652a526cac771'

def build(wad, info):
    if hashlib.sha256(wad).hexdigest() != WAD_HASH:
        raise ValueError('expected the verified Doom shareware IWAD')
    magic, count, directory = struct.unpack_from('<4sII', wad)
    if magic != b'IWAD' or directory + count * 16 > len(wad):
        raise ValueError('invalid WAD directory')
    lumps = {}
    for i in range(count):
        offset, length, name = struct.unpack_from('<II8s', wad, directory + i * 16)
        if offset + length > len(wad): raise ValueError('invalid lump bounds')
        lumps[name.rstrip(b'\0').decode('ascii').upper()] = wad[offset:offset + length]
    match = re.search(r'dmc_sfxnames\[DMC_NUMSFX\]\[7\]\s*=\s*\{(.*?)\};', info, re.S)
    if not match: raise ValueError('missing engine sound names')
    names = re.findall(r'"([a-z0-9]+)"', match.group(1))
    if len(names) != 109 or names[:3] != ['none', 'pistol', 'shotgn']:
        raise ValueError('unexpected engine sound table')
    data = bytearray(struct.pack('<8sII', b'DP10SFX1', len(names), SIZE))
    data.extend(bytes(len(names) * 8))
    seen = {}
    for i, name in enumerate(names):
        name = 'pistol' if name == 'chgun' else name
        lump = lumps.get('DS' + name.upper())
        if lump is None: continue
        if name not in seen:
            if len(lump) < 8: raise ValueError('short sound lump')
            fmt, rate, samples = struct.unpack_from('<HHI', lump)
            if fmt != 3 or rate not in (11025, 22050) or samples > len(lump) - 8:
                raise ValueError('invalid sound lump: ' + name)
            source = lump[8:8+samples]
            # Nearest-neighbor resampling; silence padding in the source is retained.
            converted = bytes(source[j * rate // 8000] for j in range(samples * 8000 // rate))
            seen[name] = (len(data), len(converted))
            data.extend(converted)
        struct.pack_into('<II', data, 16 + i * 8, *seen[name])
    if len(data) > SIZE: raise ValueError('sound pack exceeds reserved region')
    data.extend(b'\xff' * (SIZE - len(data)))
    return bytes(data), len(seen)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--wad', type=Path, required=True)
    p.add_argument('--engine-info', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    a = p.parse_args()
    data, count = build(a.wad.read_bytes(), a.engine_info.read_text())
    a.output.write_bytes(data)
    print(f'{count} sampled effects, {len(data)} bytes, SHA-256 {hashlib.sha256(data).hexdigest()}')

if __name__ == '__main__': main()
