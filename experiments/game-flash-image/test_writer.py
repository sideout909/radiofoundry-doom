#!/usr/bin/env python3
"""Simulate the bounded game image writer without a radio."""
import contextlib
import io
import tempfile
from pathlib import Path
import write_game as w

image=Path('/tmp/dp10-dmc-nor.img').read_bytes()
class Fake:
    sector_op=True
    def __init__(self,data): self.data=bytearray(data);self.writes=[];self.mismatch=False;self.dumps=0
    def check_writable(self): pass
    def jedec(self,mem): return bytes.fromhex('c84018')
    def dump(self,out,mem,start,end):
        assert (mem,start,end)==('q128',w.START,w.START+w.SIZE)
        self.dumps+=1;out.write(self.data if not self.mismatch or self.dumps!=2 else bytes(w.SIZE))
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
