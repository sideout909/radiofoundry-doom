"""Check program-only upgrade, preflight and save-preserving rollback."""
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
    def __init__(self,program,data):self.prog=bytearray(program);self.data=bytearray(data);self.writes=[]
    def check_writable(self):pass
    def jedec(self,mem):return bytes.fromhex('c84014' if mem=='progmem' else 'c84018')
    def verify(self,mem,data,start=0):
        if mem=='progmem':actual=self.prog[start:start+len(data)]
        else:assert mem=='q128' and start==install.e1.DATA_START;actual=self.data
        return [] if actual==data else [start]
    def write_image(self,data,replace_stage=False,progress=None):
        assert not replace_stage and len(data)==install.END-install.START
        self.prog[install.START:install.END]=data;self.writes.append('progmem')
class InstallTest(unittest.TestCase):
    def test_install_rollback_and_data_preflight(self):
        app=install.image();before=b'\x76'*install.xip.PROGRAM_SIZE;data=b'\xff'*install.e1.DATA_SIZE
        with patch.object(install,'BASE_SHA',install.sha(before)),patch.object(install.xip,'BOOT_SHA256',install.sha(before[:install.START])):
            after=install.target(before,app)
            assert before[:install.START]==after[:install.START] and before[install.END:]==after[install.END:]
            with tempfile.TemporaryDirectory() as d,contextlib.redirect_stdout(io.StringIO()):
                p=Path(d);(p/'before.bin').write_bytes(before);(p/'after.bin').write_bytes(after)
                (p/'metadata.json').write_text(json.dumps({'before.bin':install.sha(before),'after.bin':install.sha(after),'app_sha256':install.SHA}))
                with patch.object(install.e1,'image',return_value=b'ignored'),patch.object(install.e1,'load_pair',return_value=(None,None,None,data)):
                    r=Radio(before,data);install.apply(r,'install',p,p,app);self.assertEqual(bytes(r.prog),after);self.assertEqual(bytes(r.data),data)
                    r.data[0]=0  # Saves change data: rollback must preserve them.
                    install.apply(r,'rollback',p,p,app);self.assertEqual(bytes(r.prog),before);self.assertEqual(r.data[0],0)
                    self.assertEqual(r.writes,['progmem','progmem'])
                    with self.assertRaisesRegex(ValueError,'data preflight'):install.apply(r,'install',p,p,app)
                    self.assertEqual(len(r.writes),2)
if __name__=='__main__':unittest.main()
