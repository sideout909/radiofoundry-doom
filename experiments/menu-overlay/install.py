#!/usr/bin/env python3
"""Install the title-menu overlay experiment over the verified hybrid build."""
import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('hybrid_install',ROOT/'experiments/hybrid-engine/install.py')
hybrid=importlib.util.module_from_spec(spec);spec.loader.exec_module(hybrid)
xip=hybrid.xip
stub=xip.stub
SIZE=125804
SHA='8653ef243015354719685b6eb4b41a10fbde709650634e7f45a70d31904346d8'
BASE_SHA='1608cb674809627e4db1c967ec0080939d88a04f8637a705baebcfc38d4877e6'
START=xip.APP_START
END=START+((SIZE+stub.SECTOR-1)//stub.SECTOR)*stub.SECTOR

def sha(data):return hashlib.sha256(data).hexdigest()
def image():
    data=(ROOT/'experiments/menu-overlay/build/hybrid.bin').read_bytes()
    if len(data)!=SIZE or sha(data)!=SHA:raise ValueError('menu build does not match reviewed image')
    return data

def construct(before,app):
    if len(before)!=xip.PROGRAM_SIZE or sha(before)!=BASE_SHA:raise ValueError('baseline is not the verified hybrid program')
    if sha(before[:START])!=xip.BOOT_SHA256:raise ValueError('unexpected bootloader')
    if len(app)!=SIZE or sha(app)!=SHA or END>xip.CODEC_START:raise ValueError('invalid menu image or bounds')
    after=bytearray(before);after[START:END]=app+b'\xff'*(END-START-len(app))
    return bytes(after)

def prepare(source,directory,app):
    _,before=hybrid.load_pair(source,hybrid.image())
    after=construct(before,app)
    os.umask(0o077);directory.mkdir(mode=0o700,parents=False,exist_ok=False)
    xip.private_file(directory/'before.bin',before);xip.private_file(directory/'after.bin',after)
    meta={'before_sha256':sha(before),'after_sha256':sha(after),'app_sha256':SHA}
    xip.private_file(directory/'metadata.json',(json.dumps(meta,indent=2)+'\n').encode())
    fd=os.open(directory,os.O_RDONLY|os.O_DIRECTORY)
    try:os.fsync(fd)
    finally:os.close(fd)
    print('Prepared private hybrid-to-menu program pair:',directory)

def load_pair(directory,app):
    before=(directory/'before.bin').read_bytes();after=(directory/'after.bin').read_bytes()
    meta=json.loads((directory/'metadata.json').read_text())
    if meta!={'before_sha256':sha(before),'after_sha256':sha(after),'app_sha256':SHA}:raise ValueError('backup metadata mismatch')
    if construct(before,app)!=after:raise ValueError('program pair does not match reviewed application')
    return before,after

def apply(radio,action,directory,app):
    before,after=load_pair(directory,app);xip.check_radio(radio)
    old,new=(before,after) if action=='install' else (after,before)
    if radio.verify('progmem',old,0):raise ValueError('complete program preflight mismatch; no write performed')
    print(f'Writing changed application sectors in {START:#x}..{END:#x}.',flush=True)
    radio.write_image(new[START:END],replace_stage=False,progress=lambda n,total:print(f'Writing sector {n+1}/{total}',flush=True))
    if radio.verify('progmem',new,0):raise ValueError('complete program CRC verification failed')
    print('Complete program verified by sector CRC. Data flash was not written.',flush=True)

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('action',choices=('prepare','install','rollback'))
    p.add_argument('--port',default='/dev/ttyUSB2');p.add_argument('--directory',type=Path,required=True)
    p.add_argument('--source',type=Path,help='existing hybrid backup directory, for prepare')
    a=p.parse_args();app=image()
    if a.action=='prepare':
        if not a.source:p.error('prepare requires --source')
        prepare(a.source,a.directory,app);return
    load_pair(a.directory,app);stub.LED_RED=stub.LED_GREEN=255
    with stub.open_port(xip.serial,a.port) as port:
        radio=stub.Radio(port);print('Radio OFF; turn it on now for the RAM stub.',flush=True)
        radio.start(wait=120);radio.configure();apply(radio,a.action,a.directory,app)
    print('Power-cycle when finished.')
if __name__=='__main__':
    try:main()
    except (OSError,ValueError,stub.DumpError) as exc:raise SystemExit(f'Stopped: {exc}. If a write began, keep the radio powered and retain the backup.')
