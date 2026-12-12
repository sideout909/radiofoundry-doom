import importlib.util, pathlib, tempfile
p=pathlib.Path(__file__).with_name('write_title.py')
s=importlib.util.spec_from_file_location('writer',p); m=importlib.util.module_from_spec(s); s.loader.exec_module(m)
image=pathlib.Path('/tmp/dp10-title-flash.bin').read_bytes()
class Fake:
 sector_op=True
 def __init__(self): self.data=bytearray(b'Z'*m.SIZE); self.writes=0
 def check_writable(self): pass
 def jedec(self,mem): return bytes.fromhex('c84018')
 def dump(self,out,mem,start,end): assert (mem,start,end)==('q128',m.START,m.START+m.SIZE); out.write(self.data)
 def write_flash(self,mem,start,data):
  assert mem=='q128' and len(data)==4096 and m.START<=start<m.START+m.SIZE
  i=start-m.START; self.data[i:i+len(data)]=data; self.writes+=1
with tempfile.TemporaryDirectory() as d:
 r=Fake(); path=pathlib.Path(d)/'backup'; m.install(r,image,path)
 assert r.data==image and r.writes==17 and (path/'before.bin').read_bytes()==b'Z'*m.SIZE
 print('simulated write and full readback passed')
