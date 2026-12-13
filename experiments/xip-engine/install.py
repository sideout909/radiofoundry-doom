#!/usr/bin/env python3
"""Install or restore the reviewed DP10 Doom XIP application via the ROM stub."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import sys
import zlib
import serial

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'stub'))
import stubtool as stub

PROGRAM_SIZE = 0x100000
APP_START = 0xc000
CODEC_START = 0xe8000
IMAGE_SIZE = 125208
IMAGE_SHA256 = '196090d74a4c70eea7a2c00ddd62567bd86193ff20e74e248be0cd5d0c00ac6c'
BOOT_SHA256 = '99591133ebb7857620097288837789e0a1358e25093c0ff9b8b8f8a17b2bb0ca'
APP_END = APP_START + ((IMAGE_SIZE + stub.SECTOR - 1) // stub.SECTOR * stub.SECTOR)

def sha(data): return hashlib.sha256(data).hexdigest()

def reviewed_image():
    image = (ROOT / 'experiments/dmc-engine/build-xip/engine.bin').read_bytes()
    if len(image) != IMAGE_SIZE or sha(image) != IMAGE_SHA256:
        raise ValueError('XIP application does not match the reviewed build')
    return image

def target_image(before, image):
    if len(before) != PROGRAM_SIZE or sha(before[:APP_START]) != BOOT_SHA256:
        raise ValueError('program image is not the expected DP10 bootloader')
    if len(image) != IMAGE_SIZE or sha(image) != IMAGE_SHA256 or APP_END > CODEC_START:
        raise ValueError('invalid reviewed application or codec boundary')
    if before[APP_START:APP_START+4] == stub.STAGE_MAGIC:
        raise ValueError('unexpected first-stage loader at application entry')
    target = bytearray(before)
    target[APP_START:APP_END] = image + b'\xff' * (APP_END - APP_START - len(image))
    return bytes(target)

def read_program(radio):
    data = bytearray()
    for sector in range(0, PROGRAM_SIZE, stub.SECTOR):
        block = bytearray()
        for pos in range(sector, sector + stub.SECTOR, 256):
            part = bytes(radio.read_flash('progmem', pos, 256))
            if len(part) != 256: raise ValueError(f'short program read at {pos:#x}')
            block.extend(part)
        sums = radio.sums('progmem', sector, 1)
        if len(sums) != 1 or sums[0][0] != zlib.crc32(block):
            raise ValueError(f'program read CRC mismatch at {sector:#x}')
        data.extend(block)
        if (sector + stub.SECTOR) % 0x20000 == 0:
            print(f'Read {sector + stub.SECTOR:#x}/{PROGRAM_SIZE:#x}', flush=True)
    return bytes(data)

def private_file(path, data):
    fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
    with os.fdopen(fd, 'wb') as f:
        f.write(data); f.flush(); os.fsync(f.fileno())

def save_pair(directory, before, after):
    os.umask(0o077)
    directory.mkdir(mode=0o700, parents=False, exist_ok=False)
    private_file(directory / 'before.bin', before)
    private_file(directory / 'after.bin', after)
    meta = {'before_sha256': sha(before), 'after_sha256': sha(after), 'app_sha256': IMAGE_SHA256}
    private_file(directory / 'metadata.json', (json.dumps(meta, indent=2)+'\n').encode())
    fd = os.open(directory, os.O_RDONLY | os.O_DIRECTORY)
    try: os.fsync(fd)
    finally: os.close(fd)

def load_pair(directory, image):
    before = (directory / 'before.bin').read_bytes()
    after = (directory / 'after.bin').read_bytes()
    metadata = json.loads((directory / 'metadata.json').read_text())
    if metadata != {'before_sha256': sha(before), 'after_sha256': sha(after), 'app_sha256': IMAGE_SHA256}:
        raise ValueError('backup metadata does not match the saved images')
    if target_image(before, image) != after:
        raise ValueError('saved images do not match the reviewed application and preserved program')
    return before, after

def check_radio(radio):
    if not radio.sector_op: raise ValueError('protocol 7 sector operations required')
    radio.check_writable()
    if radio.jedec('progmem') != bytes.fromhex('c84014'):
        raise ValueError('unexpected program flash JEDEC ID')
    if radio.profile.get('rom_entry') is not None:
        raise ValueError('unexpected ROM flag profile')

def apply(radio, action, directory, image):
    check_radio(radio)
    if action == 'resume':
        before,after=load_pair(directory,image)
        if (radio.verify('progmem',before[:APP_START],0) or
                radio.verify('progmem',before[APP_END:],APP_END)):
            raise ValueError('program outside the Doom application differs; no write performed')
        print(f'Resuming Doom install in program sectors {APP_START:#x}..{APP_END:#x}.',flush=True)
        radio.write_image(after[APP_START:APP_END],replace_stage=True,
                          progress=lambda n,total: print(f'Writing sector {n+1}/{total}',flush=True))
        if radio.verify('progmem',after,0):
            raise ValueError('full-program CRC verification failed')
        print('Full program flash verified by sector CRC. Data flash was not written.',flush=True)
        return
    if action == 'install':
        print('Backing up 1 MiB program flash, two independent reads.', flush=True)
        before=read_program(radio); second=read_program(radio)
        if before != second: raise ValueError('program reads differ; no write performed')
        after=target_image(before,image)
        save_pair(directory,before,after)
        print('Private full program backup and target saved in',directory,flush=True)
        old,new=before,after
    else:
        before,after=load_pair(directory,image)
        old,new=after,before
    if radio.verify('progmem',old,0):
        raise ValueError('full-program preflight mismatch; no write performed')
    payload=new[APP_START:APP_END]
    print(f'Writing program application sectors {APP_START:#x}..{APP_END:#x}.',flush=True)
    radio.write_image(payload,replace_stage=False,
                      progress=lambda n,total: print(f'Writing sector {n+1}/{total}',flush=True))
    if radio.verify('progmem',new,0):
        raise ValueError('full-program CRC verification failed')
    if read_program(radio) != new:
        raise ValueError('full-program byte readback differs')
    print('Full program flash verified by byte readback. Data flash was not written.',flush=True)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('action',choices=('install','rollback','resume'))
    p.add_argument('--port',default='/dev/ttyUSB2')
    p.add_argument('--directory',type=Path,required=True,help='private new backup directory (existing for rollback)')
    p.add_argument('--fresh',action='store_true',help='for resume: load a new stub from the boot ROM')
    args=p.parse_args()
    if args.fresh and args.action!='resume': p.error('--fresh is only used with resume')
    image=reviewed_image()
    if args.action=='install' and args.directory.exists(): p.error('backup directory already exists')
    if args.action in ('rollback','resume'): load_pair(args.directory,image)
    stub.LED_RED=stub.LED_GREEN=255
    with stub.open_port(serial,args.port) as port:
        radio=stub.Radio(port)
        if args.action=='resume' and not args.fresh:
            print('Attaching to the running stub; keep the radio powered on.',flush=True)
            radio.attach()
        else:
            print('Radio OFF; turn it on now for the RAM stub.',flush=True)
            radio.start(wait=120)
        radio.configure()
        apply(radio,args.action,args.directory,image)
    print('Power-cycle when finished.')

if __name__ == '__main__':
    try: main()
    except (OSError,ValueError,stub.DumpError) as exc:
        raise SystemExit(f'Stopped: {exc}. If a write began, keep the radio powered and retain the backup.')
