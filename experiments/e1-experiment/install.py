#!/usr/bin/env python3
"""Install the reviewed E1 episode and matching DP10 application, with rollback."""
import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('menu_install',ROOT/'experiments/menu-overlay/install.py')
menu=importlib.util.module_from_spec(spec);spec.loader.exec_module(menu)
xip=menu.xip
stub=xip.stub
START=xip.APP_START
APP_SIZE=125788
APP_SHA='ae34561a9abfec222ae842c20b4bdd4a9e0bbdb3451216dffdf5d0bbc2786315'
APP_END=START+((APP_SIZE+stub.SECTOR-1)//stub.SECTOR)*stub.SECTOR
PROG_BEFORE_SHA='e481517761184ef198bb379aaa414d75eaf3eb15d5ceeb861a02027c1850134a'
DATA_START=0x800000
DATA_SIZE=0x400000
DATA_BEFORE_SHA='c3800ec8c153a615d2be11f9af90c0f8e88d79d247bc384d7e27c4ffe8bca53b'
DATA_AFTER_SHA='7e5b5e2114e4daf8da28eee2ef295aab5105745311ae71b1021bc473431b1d79'

def sha(b):return hashlib.sha256(b).hexdigest()
def image():
    b=(ROOT/'experiments/e1-experiment/build/hybrid.bin').read_bytes()
    if len(b)!=APP_SIZE or sha(b)!=APP_SHA:raise ValueError('application differs from reviewed E1 build')
    return b

def target(before,app):
    if len(before)!=xip.PROGRAM_SIZE or sha(before)!=PROG_BEFORE_SHA:raise ValueError('unknown installed program image')
    if sha(before[:START])!=xip.BOOT_SHA256 or len(app)!=APP_SIZE or sha(app)!=APP_SHA or APP_END>xip.CODEC_START:
        raise ValueError('bootloader, application or codec boundary mismatch')
    b=bytearray(before);b[START:APP_END]=app+b'\xff'*(APP_END-START-len(app));return bytes(b)

def validate_data(before,after):
    if len(before)!=DATA_SIZE or sha(before)!=DATA_BEFORE_SHA:raise ValueError('old game image mismatch')
    if len(after)!=DATA_SIZE or sha(after)!=DATA_AFTER_SHA:raise ValueError('E1 game image mismatch')

def prepare(source,old_data,new_data,directory,app):
    _,before=menu.load_pair(source,menu.image());after=target(before,app)
    old,new=old_data.read_bytes(),new_data.read_bytes();validate_data(old,new)
    os.umask(0o077);directory.mkdir(mode=0o700,parents=False,exist_ok=False)
    files={'program-before.bin':before,'program-after.bin':after,'data-before.bin':old,'data-after.bin':new}
    for name,data in files.items():xip.private_file(directory/name,data)
    meta={name:sha(data) for name,data in files.items()};meta['app_sha256']=APP_SHA
    xip.private_file(directory/'metadata.json',(json.dumps(meta,indent=2)+'\n').encode())
    fd=os.open(directory,os.O_RDONLY|os.O_DIRECTORY)
    try:os.fsync(fd)
    finally:os.close(fd)
    print('Prepared private program and data backup pair in',directory,flush=True)

def load_pair(directory,app):
    names=('program-before.bin','program-after.bin','data-before.bin','data-after.bin')
    parts={name:(directory/name).read_bytes() for name in names}
    meta={name:sha(data) for name,data in parts.items()};meta['app_sha256']=APP_SHA
    if json.loads((directory/'metadata.json').read_text())!=meta:raise ValueError('backup metadata mismatch')
    if target(parts[names[0]],app)!=parts[names[1]]:raise ValueError('target program mismatch')
    validate_data(parts[names[2]],parts[names[3]])
    return tuple(parts[name] for name in names)

class EpisodeRadio(stub.Radio):
    def check_write_range(self,mem,start,end,app=False,rom_flag=False):
        if mem=='q128':
            if app or rom_flag or start%stub.SECTOR or end!=start+stub.SECTOR or not DATA_START<=start<DATA_START+DATA_SIZE:
                raise stub.DumpError('write outside reserved game-data region')
            try:stub.protect.check(self.profile,stub.PROTECT_MEM[mem],start,end)
            except stub.protect.ProtectedError as e:raise stub.DumpError(str(e)) from e
            return
        if mem!='progmem' or not app or rom_flag or start!=START or end!=APP_END:
            raise stub.DumpError('write outside reviewed application region')
        return super().check_write_range(mem,start,end,app=app,rom_flag=rom_flag)

def apply(radio,action,directory,app):
    pb,pa,db,da=load_pair(directory,app)
    oldp,newp,oldd,newd=(pb,pa,db,da) if action=='install' else (pa,pb,da,db)
    xip.check_radio(radio)
    if radio.jedec('q128')!=bytes.fromhex('c84018'):raise ValueError('unexpected Q128 JEDEC ID')
    print('Preflight: checking complete program and 4 MiB game-data region.',flush=True)
    if radio.verify('progmem',oldp,0) or radio.verify('q128',oldd,DATA_START):
        raise ValueError('program or game-data preflight mismatch; no write performed')
    count=sum(oldd[i:i+stub.SECTOR]!=newd[i:i+stub.SECTOR] for i in range(0,DATA_SIZE,stub.SECTOR))
    print(f'Writing {count} changed game-data sectors; this can take a while.',flush=True)
    n=0
    for off in range(0,DATA_SIZE,stub.SECTOR):
        if oldd[off:off+stub.SECTOR]==newd[off:off+stub.SECTOR]:continue
        n+=1
        if n==1 or n%16==0 or n==count:
            print(f'Game data {n}/{count} at {DATA_START+off:#x}',flush=True)
        radio.write_flash('q128',DATA_START+off,newd[off:off+stub.SECTOR])
    if radio.verify('q128',newd,DATA_START):raise ValueError('game-data CRC verification failed')
    print('Game data verified; writing the matching program.',flush=True)
    radio.write_image(newp[START:APP_END],replace_stage=False,
                      progress=lambda n,total:print(f'Program sector {n+1}/{total}',flush=True))
    if radio.verify('progmem',newp,0) or radio.verify('q128',newd,DATA_START):
        raise ValueError('final program or data CRC verification failed')
    print('Program and game data verified by sector CRC.',flush=True)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('action',choices=('prepare','install','rollback'))
    p.add_argument('--port',default='/dev/ttyUSB2');p.add_argument('--directory',type=Path,required=True)
    p.add_argument('--source',type=Path);p.add_argument('--old-data',type=Path);p.add_argument('--new-data',type=Path)
    a=p.parse_args();app=image()
    if a.action=='prepare':
        if not a.source or not a.old_data or not a.new_data:p.error('prepare needs --source, --old-data and --new-data')
        prepare(a.source,a.old_data,a.new_data,a.directory,app);return
    load_pair(a.directory,app);stub.LED_RED=stub.LED_GREEN=255
    with stub.open_port(xip.serial,a.port) as port:
        radio=EpisodeRadio(port);print('Radio OFF; turn it on now for the RAM stub.',flush=True)
        radio.start(wait=120);radio.configure();apply(radio,a.action,a.directory,app)
    print('Power-cycle when finished.')
if __name__=='__main__':
    try:main()
    except (OSError,ValueError,stub.DumpError) as exc:raise SystemExit(f'Stopped: {exc}. If a write began, keep the radio powered and retain the backup.')
