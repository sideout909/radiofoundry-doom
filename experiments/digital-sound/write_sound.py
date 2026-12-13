#!/usr/bin/env python3
"""Install the exact prepared digitized sound pack in a bounded DP10 Q128 region."""
import argparse
import hashlib
import os
from pathlib import Path
import sys
import zlib
import serial

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'stub'))
import stubtool as stub

START = 0xc00000
SIZE = 0x80000
EXPECTED = '2415bf7bf8a89096e8e561e41ba4d56a68d5287e1d6073c528fc422bb4d34693'

class GameRadio(stub.Radio):
    def check_write_range(self, mem, start, end, app=False, rom_flag=False):
        if (mem != 'q128' or app or rom_flag or start % stub.SECTOR or
                end != start + stub.SECTOR or not START <= start < START + SIZE):
            raise stub.DumpError('write outside the 512 KiB sound region')
        try:
            stub.protect.check(self.profile, stub.PROTECT_MEM[mem], start, end)
        except stub.protect.ProtectedError as exc:
            raise stub.DumpError(str(exc)) from exc

def read_range(radio):
    # Use small independent requests instead of the large compressed stream:
    # the latter lost framing during the first hardware backup attempt.
    result = bytearray()
    radio.check_id('q128', START + SIZE)
    for sector in range(START, START + SIZE, stub.SECTOR):
        block = bytearray()
        for pos in range(sector, sector + stub.SECTOR, 256):
            chunk = bytes(radio.read_flash('q128', pos, 256))
            if len(chunk) != 256: raise ValueError(f'short read at {pos:#x}')
            block.extend(chunk)
        checks = radio.sums('q128', sector, 1)
        if len(checks) != 1 or checks[0][0] != zlib.crc32(block):
            raise ValueError(f'sector CRC mismatch at {sector:#x}')
        result.extend(block)
        if (sector - START + stub.SECTOR) % 0x20000 == 0:
            print(f'Read {sector - START + stub.SECTOR:#x}/{SIZE:#x}', flush=True)
    return bytes(result)

def install(radio, image, backup_dir):
    if len(image) != SIZE or hashlib.sha256(image).hexdigest() != EXPECTED:
        raise ValueError('sound pack does not match reviewed image')
    if not radio.sector_op: raise ValueError('protocol 7 sector operations required')
    radio.check_writable()
    if radio.jedec('q128') != bytes.fromhex('c84018'): raise ValueError('unexpected Q128 JEDEC ID')
    first = read_range(radio); second = read_range(radio)
    if first != second: raise ValueError('two destination reads differ; no write performed')
    # Exclusive creation prevents accidental replacement of an earlier backup.
    os.umask(0o077)
    backup_dir.mkdir(mode=0o700, parents=False, exist_ok=False)
    backup = backup_dir / 'before.bin'
    with backup.open('xb') as f:
        f.write(first); f.flush(); os.fsync(f.fileno())
    print('Destination backup saved:', backup, flush=True)
    for offset in range(0, SIZE, stub.SECTOR):
        if first[offset:offset + stub.SECTOR] == image[offset:offset + stub.SECTOR]:
            continue
        print(f'Writing and verifying {START + offset:#08x}', flush=True)
        radio.write_flash('q128', START + offset, image[offset:offset + stub.SECTOR])
    if read_range(radio) != image: raise ValueError('full readback mismatch')
    print('Sound pack verified by full readback.', flush=True)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--port', default='/dev/ttyUSB2')
    p.add_argument('--image', type=Path, required=True)
    p.add_argument('--backup-dir', type=Path, required=True)
    a = p.parse_args()
    image = a.image.read_bytes()
    if len(image) != SIZE or hashlib.sha256(image).hexdigest() != EXPECTED:
        p.error('image does not match the reviewed sound pack')
    if a.backup_dir.exists(): p.error('backup directory already exists')
    stub.LED_RED = stub.LED_GREEN = 255
    with stub.open_port(serial, a.port) as port:
        radio = GameRadio(port)
        print('Radio OFF; turn it on now for the RAM stub.', flush=True)
        radio.start(wait=120)
        radio.configure()
        install(radio, image, a.backup_dir)
    print('Power-cycle when finished. Program flash was not written.')

if __name__ == '__main__':
    try: main()
    except (OSError, ValueError, stub.DumpError) as exc:
        raise SystemExit(f'Stopped: {exc}. Keep the radio powered and retain the backup.')
