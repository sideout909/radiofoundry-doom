#!/usr/bin/env python3
"""Install the save-enabled DP10 program over the verified E1 episode build."""
import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('e1_install',ROOT/'experiments/e1-experiment/install.py')
e1=importlib.util.module_from_spec(spec);spec.loader.exec_module(e1)
xip=e1.xip
stub=e1.stub
START=xip.APP_START
SIZE=129200
SHA='87bb385ad15420dc39a1cd74b07e081b387e235149782887f2153e6345bee479'
BASE_SHA='44df21437d3ea9d033d790bf0c7239e532beac4a2c74db11b19d54b60fa2373f'
END=START+((SIZE+stub.SECTOR-1)//stub.SECTOR)*stub.SECTOR

def sha(data):return hashlib.sha256(data).hexdigest()
def image():
    b=(ROOT/'experiments/save-experiment/build/hybrid.bin').read_bytes()
    if len(b)!=SIZE or sha(b)!=SHA:raise ValueError('save build does not match reviewed image')
    return b

def target(before,app):
    if len(before)!=xip.PROGRAM_SIZE or sha(before)!=BASE_SHA:raise ValueError('unexpected E1 program')
    if sha(before[:START])!=xip.BOOT_SHA256 or len(app)!=SIZE or sha(app)!=SHA or END>xip.CODEC_START:
        raise ValueError('bootloader, application or codec boundary mismatch')
    result=bytearray(before);result[START:END]=app+b'\xff'*(END-START-len(app));return bytes(result)

def prepare(source,directory,app):
    _,before,_,data=e1.load_pair(source,e1.image())
    after=target(before,app)
    if sha(data)!=e1.DATA_AFTER_SHA:raise ValueError('unexpected episode data image')
    os.umask(0o077);directory.mkdir(mode=0o700,parents=False,exist_ok=False)
    files={'before.bin':before,'after.bin':after}
    for name,content in files.items():xip.private_file(directory/name,content)
    meta={name:sha(content) for name,content in files.items()};meta['app_sha256']=SHA
    xip.private_file(directory/'metadata.json',(json.dumps(meta,indent=2)+'\n').encode())
    fd=os.open(directory,os.O_RDONLY|os.O_DIRECTORY)
    try:os.fsync(fd)
    finally:os.close(fd)
    print('Prepared private program backup and target:',directory)

def load_pair(directory,app):
    before=(directory/'before.bin').read_bytes();after=(directory/'after.bin').read_bytes()
    expected={'before.bin':sha(before),'after.bin':sha(after),'app_sha256':SHA}
    if json.loads((directory/'metadata.json').read_text())!=expected:raise ValueError('backup metadata mismatch')
    if target(before,app)!=after:raise ValueError('program pair does not match reviewed application')
    return before,after

def apply(radio,action,directory,source,app):
    before,after=load_pair(directory,app);_,_,_,data=e1.load_pair(source,e1.image())
    old,new=(before,after) if action=='install' else (after,before)
    xip.check_radio(radio)
    if radio.jedec('q128')!=bytes.fromhex('c84018'):raise ValueError('unexpected Q128 JEDEC ID')
    print('Checking complete program and episode data.',flush=True)
    if radio.verify('progmem',old,0):raise ValueError('program preflight mismatch; no write performed')
    # Install requires the exact verified E1 image. Rollback does not compare the save
    # sectors, because the game is expected to have modified them; data is never written here.
    if action=='install' and radio.verify('q128',data,e1.DATA_START):
        raise ValueError('episode data preflight mismatch; no write performed')
    print(f'Writing changed program sectors in {START:#x}..{END:#x}.',flush=True)
    radio.write_image(new[START:END],replace_stage=False,
                      progress=lambda n,total:print(f'Program sector {n+1}/{total}',flush=True))
    if radio.verify('progmem',new,0):raise ValueError('complete program CRC verification failed')
    print('Program verified by sector CRC. Data flash was not written.',flush=True)

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('action',choices=('prepare','install','rollback'))
    p.add_argument('--port',default='/dev/ttyUSB2');p.add_argument('--directory',type=Path,required=True)
    p.add_argument('--source',type=Path,required=True,help='private E1 program/data backup directory')
    a=p.parse_args();app=image()
    if a.action=='prepare':prepare(a.source,a.directory,app);return
    load_pair(a.directory,app);e1.load_pair(a.source,e1.image());stub.LED_RED=stub.LED_GREEN=255
    with stub.open_port(xip.serial,a.port) as port:
        radio=stub.Radio(port);print('Radio OFF; turn it on now for the RAM stub.',flush=True)
        radio.start(wait=120);radio.configure();apply(radio,a.action,a.directory,a.source,app)
    print('Power-cycle when finished.')
if __name__=='__main__':
    try:main()
    except (OSError,ValueError,stub.DumpError) as exc:raise SystemExit(f'Stopped: {exc}. If a write began, keep the radio powered and retain the backup.')
