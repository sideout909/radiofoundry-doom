#!/usr/bin/env python3
"""Simulate the bounded game image writer without a radio."""
import contextlib
import io
import tempfile
import zlib
from pathlib import Path
import write_game as w

image=Path('/tmp/dp10-dmc-nor.img').read_bytes()
class Fake:
    sector_op=True
    def __init__(self,data): self.data=bytearray(data);self.writes=[];self.mismatch=False;self.dumps=0;self.passno=0
    def check_writable(self): pass
    def jedec(self,mem): return bytes.fromhex('c84018')
    def check_id(self,mem,end=None): assert mem=='q128' and end==w.START+w.SIZE
    def read_flash(self,mem,start,n):
        assert mem=='q128' and w.START<=start and start+n<=w.START+w.SIZE
        offset=start-w.START
        if offset==0:self.passno+=1
        block=bytearray(self.data[offset:offset+n])
        if self.mismatch and self.passno==2 and offset==0:block[0]^=1
        return bytes(block)
    def sums(self,mem,start,count):
        assert mem=='q128' and count==1
        offset=start-w.START
        self.dumps+=1
        block=bytearray(self.data[offset:offset+4096])
        if self.mismatch and self.passno==2 and offset==0:block[0]^=1
        return [(zlib.crc32(block),False)]
    def write_flash(self,mem,start,data):
        assert mem=='q128' and w.START<=start<w.START+w.SIZE and len(data)==4096
        offset=start-w.START;self.data[offset:offset+len(data)]=data;self.writes.append(start)
with tempfile.TemporaryDirectory() as temp, contextlib.redirect_stdout(io.StringIO()):
    initial=bytearray(image);initial[0]^=1;initial[-1]^=1
    r=Fake(initial);dest=Path(temp)/'backup';w.install(r,image,dest)
    assert r.data==image and r.writes==[w.START,w.START+w.SIZE-4096]
    assert (dest/'before.bin').read_bytes()==initial
    other=Fake(initial);other.mismatch=True
    try:w.install(other,image,Path(temp)/'bad')
    except ValueError:pass
    else:raise AssertionError('different reads accepted')
    assert not other.writes and not (Path(temp)/'bad').exists()
    try:w.install(Fake(initial),image[:-1],Path(temp)/'bad2')
    except ValueError:pass
    else:raise AssertionError('bad image accepted')
print('Writer simulation: backup, selective writes, full readback and refusal passed.')
