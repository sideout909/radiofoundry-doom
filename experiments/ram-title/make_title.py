#!/usr/bin/env python3
"""Extract a downsampled title image from a local Doom shareware IWAD."""
import argparse, hashlib, struct
from pathlib import Path
p=argparse.ArgumentParser(); p.add_argument('wad', type=Path); p.add_argument('output', type=Path); a=p.parse_args()
b=a.wad.read_bytes()
if hashlib.md5(b).hexdigest() != 'f0cefca49926d00903cf57551d901abe': p.error('expected Doom shareware 1.9 IWAD')
_,count,d=struct.unpack_from('<4sII',b)
lumps={name.rstrip(b'\0'):b[pos:pos+size] for pos,size,name in (struct.unpack_from('<II8s',b,d+i*16) for i in range(count))}
patch=lumps[b'TITLEPIC']; pal=lumps[b'PLAYPAL']; width,height=struct.unpack_from('<HH',patch)
if (width,height)!=(320,200): p.error('unexpected title dimensions')
pixels=bytearray(width*height)
for x in range(width):
 pos=struct.unpack_from('<I',patch,8+x*4)[0]
 while patch[pos]!=255:
  top,n=patch[pos],patch[pos+1]; pos+=3
  for y in range(n):
   if top+y<height: pixels[(top+y)*width+x]=patch[pos+y]
  pos+=n+1
small=bytes(pixels[(y*height//64)*width+(x*width//80)] for y in range(64) for x in range(80))
colors=[((pal[i*3]>>3)<<11)|((pal[i*3+1]>>2)<<5)|(pal[i*3+2]>>3) for i in range(256)]
def arr(name,typ,values):
 return 'static const '+typ+' '+name+'[] = {\n'+''.join(' '+','.join(str(x) for x in values[i:i+24])+',\n' for i in range(0,len(values),24))+'};\n'
a.output.write_text(arr('title_palette','uint16_t',colors)+arr('title_pixels','uint8_t',small))
