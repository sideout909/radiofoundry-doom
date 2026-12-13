"""Exercise backup, bounds, preflight and rollback without radio hardware."""
import contextlib
import io
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import zlib
import install

class FakeRadio:
    sector_op=True
    profile={}
    def __init__(self, data): self.data=bytearray(data); self.writes=0; self.bad_verify=False
    def check_writable(self): pass
    def jedec(self, mem): assert mem=='progmem'; return bytes.fromhex('c84014')
    def read_flash(self, mem, pos, n): assert mem=='progmem'; return self.data[pos:pos+n]
    def sums(self, mem, pos, n):
        assert mem=='progmem' and n==1
        return [(zlib.crc32(self.data[pos:pos+install.stub.SECTOR]),False)]
    def verify(self, mem, image, start):
        assert mem=='progmem'
        return [start] if self.bad_verify or self.data[start:start+len(image)] != image else []
    def write_image(self, payload, replace_stage=False, progress=None):
        assert len(payload)==install.APP_END-install.APP_START
        self.writes+=1
        self.data[install.APP_START:install.APP_END]=payload

class InstallerTest(unittest.TestCase):
    def test_install_backup_then_rollback(self):
        image=install.reviewed_image()
        before=bytes([0x76])*install.PROGRAM_SIZE
        radio=FakeRadio(before)
        with tempfile.TemporaryDirectory() as d, patch.object(install,'BOOT_SHA256',install.sha(before[:install.APP_START])), contextlib.redirect_stdout(io.StringIO()):
            directory=Path(d)/'private'
            install.apply(radio,'install',directory,image)
            after=bytes(radio.data)
            self.assertEqual((directory/'before.bin').read_bytes(),before)
            self.assertEqual(after[:install.APP_START],before[:install.APP_START])
            self.assertEqual(after[install.APP_END:],before[install.APP_END:])
            self.assertEqual(after[install.APP_START:install.APP_START+len(image)],image)
            self.assertEqual(radio.writes,1)
            install.apply(radio,'rollback',directory,image)
            self.assertEqual(bytes(radio.data),before)
            self.assertEqual(radio.writes,2)
    def test_preflight_mismatch_never_writes(self):
        image=install.reviewed_image(); before=bytes([0x76])*install.PROGRAM_SIZE
        radio=FakeRadio(before);radio.bad_verify=True
        with tempfile.TemporaryDirectory() as d, patch.object(install,'BOOT_SHA256',install.sha(before[:install.APP_START])), contextlib.redirect_stdout(io.StringIO()):
            with self.assertRaisesRegex(ValueError,'preflight'):
                install.apply(radio,'install',Path(d)/'private',image)
        self.assertEqual(radio.writes,0)
    def test_unknown_boot_or_changed_image_rejected(self):
        image=install.reviewed_image(); before=bytes([0x76])*install.PROGRAM_SIZE
        with self.assertRaisesRegex(ValueError,'bootloader'): install.target_image(before,image)
        with patch.object(install,'BOOT_SHA256',install.sha(before[:install.APP_START])):
            with self.assertRaisesRegex(ValueError,'application'): install.target_image(before,image[:-1])
    def test_resume_partial_application_and_refuse_outside_changes(self):
        image=install.reviewed_image(); before=bytes([0x76])*install.PROGRAM_SIZE
        radio=FakeRadio(before)
        with tempfile.TemporaryDirectory() as d, patch.object(install,'BOOT_SHA256',install.sha(before[:install.APP_START])), contextlib.redirect_stdout(io.StringIO()):
            directory=Path(d)/'private'
            after=install.target_image(before,image)
            install.save_pair(directory,before,after)
            radio.data[install.APP_START+123]=0x42
            install.apply(radio,'resume',directory,image)
            self.assertEqual(bytes(radio.data),after)
            self.assertEqual(radio.writes,1)
            radio.data[0]=0x42
            with self.assertRaisesRegex(ValueError,'outside'):
                install.apply(radio,'resume',directory,image)
            self.assertEqual(radio.writes,1)

if __name__=='__main__': unittest.main()
