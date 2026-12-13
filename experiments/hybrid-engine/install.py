#!/usr/bin/env python3
"""Install the reviewed flash-to-RAM Doom build over the verified XIP build."""
import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('xip_install',ROOT/'experiments/xip-engine/install.py')
xip=importlib.util.module_from_spec(spec);spec.loader.exec_module(xip)
stub=xip.stub
SIZE=125320
SHA='b6e40a8e87ce07a46a7bdf219fa60e0d9cf2ec6d44d5e928c9d7c5659a080ddb'
BASE_SHA='335f80f78bdcb1b175e82985e6fa1b44f5df496f08f5b3866c92afeaa673776d'
START=xip.APP_START
END=START+((SIZE+stub.SECTOR-1)//stub.SECTOR)*stub.SECTOR

def sha(data): return hashlib.sha256(data).hexdigest()

def image():
    data=(ROOT/'experiments/hybrid-engine/build/hybrid.bin').read_bytes()
    if len(data)!=SIZE or sha(data)!=SHA: raise ValueError('hybrid application does not match reviewed build')
    return data

def construct(before,app):
    if len(before)!=xip.PROGRAM_SIZE or sha(before)!=BASE_SHA: raise ValueError('baseline is not the verified XIP program')
    if sha(before[:START])!=xip.BOOT_SHA256: raise ValueError('unexpected bootloader')
    if len(app)!=SIZE or sha(app)!=SHA or END>xip.CODEC_START: raise ValueError('invalid hybrid image or bounds')
    after=bytearray(before)
    after[START:END]=app+b'\xff'*(END-START-len(app))
    return bytes(after)

def prepare(source,directory,app):
    # Verify the original RadioFoundry backup and first XIP program as a pair.
    _,before=xip.load_pair(source,xip.reviewed_image())
    after=construct(before,app)
    os.umask(0o077);directory.mkdir(mode=0o700,parents=False,exist_ok=False)
    xip.private_file(directory/'before.bin',before)
    xip.private_file(directory/'after.bin',after)
    meta={'before_sha256':sha(before),'after_sha256':sha(after),'app_sha256':SHA}
    xip.private_file(directory/'metadata.json',(json.dumps(meta,indent=2)+'\n').encode())
    fd=os.open(directory,os.O_RDONLY|os.O_DIRECTORY)
    try: os.fsync(fd)
    finally: os.close(fd)
    print('Prepared private XIP-to-hybrid program pair:',directory)

def load_pair(directory,app):
    before=(directory/'before.bin').read_bytes();after=(directory/'after.bin').read_bytes()
    meta=json.loads((directory/'metadata.json').read_text())
    if meta!={'before_sha256':sha(before),'after_sha256':sha(after),'app_sha256':SHA}:
        raise ValueError('backup metadata mismatch')
    if construct(before,app)!=after: raise ValueError('program pair does not match reviewed application')
    return before,after

def apply(radio,action,directory,app):
    before,after=load_pair(directory,app)
    xip.check_radio(radio)
    old,new=(before,after) if action=='install' else (after,before)
    if radio.verify('progmem',old,0): raise ValueError('complete program preflight mismatch; no write performed')
    print(f'Writing changed application sectors in {START:#x}..{END:#x}.',flush=True)
    radio.write_image(new[START:END],replace_stage=False,
                      progress=lambda n,total: print(f'Writing sector {n+1}/{total}',flush=True))
    if radio.verify('progmem',new,0): raise ValueError('complete program CRC verification failed')
    print('Complete program verified by sector CRC. Data flash was not written.',flush=True)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('action',choices=('prepare','install','rollback'))
    p.add_argument('--port',default='/dev/ttyUSB2')
    p.add_argument('--directory',type=Path,required=True)
    p.add_argument('--source',type=Path,help='existing private first-XIP backup directory, for prepare')
    a=p.parse_args();app=image()
    if a.action=='prepare':
        if not a.source: p.error('prepare requires --source')
        prepare(a.source,a.directory,app);return
    load_pair(a.directory,app)
    stub.LED_RED=stub.LED_GREEN=255
    with stub.open_port(xip.serial,a.port) as port:
        radio=stub.Radio(port)
        print('Radio OFF; turn it on now for the RAM stub.',flush=True)
        radio.start(wait=120);radio.configure();apply(radio,a.action,a.directory,app)
    print('Power-cycle when finished.')

if __name__=='__main__':
    try: main()
    except (OSError,ValueError,stub.DumpError) as exc:
        raise SystemExit(f'Stopped: {exc}. If a write began, keep the radio powered and retain the backup.')
