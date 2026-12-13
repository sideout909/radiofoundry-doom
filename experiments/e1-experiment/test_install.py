"""Exercise the multi-image preflight, scoped writes and rollback without hardware."""
import contextlib
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import install
class FakeRadio:
    sector_op=True
    profile={}
    def __init__(self,p,d):self.prog=bytearray(p);self.data=bytearray(d);self.writes=[]
    def check_writable(self):pass
    def jedec(self,mem):return bytes.fromhex('c84014' if mem=='progmem' else 'c84018')
    def verify(self,mem,data,start=0):
        actual=self.prog if mem=='progmem' else self.data
        offset=start if mem=='progmem' else start-install.DATA_START
        return [] if actual[offset:offset+len(data)]==data else [start]
    def write_flash(self,mem,start,data):
        assert mem=='q128' and len(data)==install.stub.SECTOR
        off=start-install.DATA_START;assert 0<=off<install.DATA_SIZE
        self.data[off:off+len(data)]=data;self.writes.append((mem,start))
    def write_image(self,payload,replace_stage=False,progress=None):
        assert not replace_stage and len(payload)==install.APP_END-install.START
        self.prog[install.START:install.APP_END]=payload;self.writes.append(('progmem',install.START))
class TestEpisodeInstall(unittest.TestCase):
    def test_upgrade_rollback_and_refuse_mismatch(self):
        app=install.image();pb=b'\x76'*install.xip.PROGRAM_SIZE
        db=b'\xff'*install.DATA_SIZE;da=bytearray(db);da[0]=1;da[-1]=2;da=bytes(da)
        with patch.object(install,'PROG_BEFORE_SHA',install.sha(pb)),patch.object(install.xip,'BOOT_SHA256',install.sha(pb[:install.START])),patch.object(install,'DATA_BEFORE_SHA',install.sha(db)),patch.object(install,'DATA_AFTER_SHA',install.sha(da)):
            pa=install.target(pb,app)
            self.assertEqual(pb[:install.START],pa[:install.START]);self.assertEqual(pb[install.APP_END:],pa[install.APP_END:])
            with tempfile.TemporaryDirectory() as d,contextlib.redirect_stdout(io.StringIO()):
                p=Path(d);items={'program-before.bin':pb,'program-after.bin':pa,'data-before.bin':db,'data-after.bin':da}
                for name,value in items.items():(p/name).write_bytes(value)
                meta={name:install.sha(value) for name,value in items.items()};meta['app_sha256']=install.APP_SHA
                (p/'metadata.json').write_text(json.dumps(meta));r=FakeRadio(pb,db)
                install.apply(r,'install',p,app);self.assertEqual(bytes(r.prog),pa);self.assertEqual(bytes(r.data),da)
                install.apply(r,'rollback',p,app);self.assertEqual(bytes(r.prog),pb);self.assertEqual(bytes(r.data),db)
                n=len(r.writes);r.data[1]=0
                with self.assertRaisesRegex(ValueError,'preflight'):install.apply(r,'install',p,app)
                self.assertEqual(len(r.writes),n)
    def test_real_range_guard(self):
        r=object.__new__(install.EpisodeRadio);r.profile=[]
        for a in (install.DATA_START,install.DATA_START+install.DATA_SIZE-install.stub.SECTOR):
            r.check_write_range('q128',a,a+install.stub.SECTOR)
        for a in (install.DATA_START-install.stub.SECTOR,install.DATA_START+install.DATA_SIZE):
            with self.assertRaises(install.stub.DumpError):r.check_write_range('q128',a,a+install.stub.SECTOR)
        with self.assertRaises(install.stub.DumpError):r.check_write_range('progmem',0,install.stub.SECTOR,app=True)
if __name__=='__main__':unittest.main()
