"""Verify bounded upgrade and rollback without accessing the radio."""
import contextlib
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import install
class Radio:
    sector_op=True
    profile={}
    def __init__(self,before):self.data=bytearray(before);self.writes=0
    def check_writable(self):pass
    def jedec(self,mem):assert mem=='progmem';return bytes.fromhex('c84014')
    def verify(self,mem,data,start=0):
        assert mem=='progmem'
        return [] if self.data[start:start+len(data)]==data else [start]
    def write_image(self,data,replace_stage=False,progress=None):
        assert not replace_stage and len(data)==install.END-install.START
        self.data[install.START:install.END]=data;self.writes+=1
class MenuInstallTest(unittest.TestCase):
    def test_install_rollback_and_preflight(self):
        before=b'\x76'*install.xip.PROGRAM_SIZE;app=install.image()
        with patch.object(install,'BASE_SHA',install.sha(before)),patch.object(install.xip,'BOOT_SHA256',install.sha(before[:install.START])):
            after=install.construct(before,app)
            self.assertEqual(before[:install.START],after[:install.START]);self.assertEqual(before[install.END:],after[install.END:])
            with tempfile.TemporaryDirectory() as d,contextlib.redirect_stdout(io.StringIO()):
                p=Path(d);(p/'before.bin').write_bytes(before);(p/'after.bin').write_bytes(after)
                (p/'metadata.json').write_text(json.dumps({'before_sha256':install.sha(before),'after_sha256':install.sha(after),'app_sha256':install.SHA}))
                r=Radio(before);install.apply(r,'install',p,app);self.assertEqual(bytes(r.data),after)
                install.apply(r,'rollback',p,app);self.assertEqual(bytes(r.data),before)
                r.data[0]=0
                with self.assertRaisesRegex(ValueError,'preflight'):install.apply(r,'install',p,app)
                self.assertEqual(r.writes,2)
if __name__=='__main__':unittest.main()
