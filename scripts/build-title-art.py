#!/usr/bin/env python3
"""Author original four-colour ICON title art; emit reproducible packed RLE C.
Shapes are original game artwork based on the approved composition, not a
resized screenshot. Pillow is a build-only dependency, never on the ICON.
"""
from pathlib import Path
from PIL import Image,ImageDraw
im=Image.new('P',(320,240));im.putpalette([0,0,170,255,255,255,255,255,0,0,255,0]+[0]*756)
d=ImageDraw.Draw(im)
mascot=False
def yy(y):return 108+(y-96)*88//100 if mascot else y
def poly(p,c):d.polygon([(x,yy(y)) for x,y in p],fill=c)
def box(b):return (b[0],yy(b[1]),b[2],yy(b[3]))
def rect(b,c):d.rectangle(box(b),fill=c)
def ell(b,c):d.ellipse(box(b),fill=c)
def line(p,c=1,w=1):d.line([(x,yy(y)) for x,y in p],fill=c,width=w)
# Repeating Print Shop diamond border, kept outside controls.
for x in range(8,317,12):
 for y in (4,237):poly([(x,y-2),(x+2,y),(x,y+2),(x-2,y)],2)
for y in range(16,206,12):
 for x in (4,315):poly([(x,y-2),(x+2,y),(x,y+2),(x-2,y)],2)
# Full banks, trees and a single-span truss bridge.
poly([(16,193),(27,184),(40,181),(55,183),(70,190),(122,195),(145,202),(16,202)],3)
poly([(228,184),(244,177),(261,177),(277,184),(302,190),(302,202),(212,202)],3)
def tree(x,y,h):
 rect((x-2,y-h,x+2,y),3)
 for b in range(3):
  top=y-h+b*h//5;bottom=top+h//2
  spread=7+b*4
  poly([(x,top),(x-spread,bottom),(x+spread,bottom)],3)
tree(27,179,55);tree(290,181,62)
rect((159,151,166,177),1);rect((253,151,260,177),1)
line([(159,151),(176,133),(241,133),(260,151)],2,2)
line([(159,154),(260,154)],2,3)
for x in range(176,241,16):line([(x,133),(x+8,151),(x+16,133)],2,2)
for x in range(164,258,8):line([(x,152),(x,159)],2)
line([(159,160),(260,160)],1,2)
# Treatment tank and elbow pipe.
rect((262,175,289,200),1);rect((265,179,286,197),0)
line([(280,174),(280,166),(295,166),(295,196),(300,196)],1,3)
line([(266,184),(272,186),(278,184),(285,186)],1)
mascot=True
# Beaver silhouette: crosshatched paddle, stout body, big friendly muzzle.
ell((34,147,63,194),1);ell((38,150,60,191),0)
for y in range(151,191,7):
 line([(40,y),(57,min(190,y+18))],1)
 line([(57,y),(40,min(190,y+18))],1)
ell((53,143,104,197),1);ell((57,146,100,194),0)
# Vest lapels and white belly.
poly([(61,148),(72,153),(73,183),(61,190),(57,175)],2)
poly([(87,149),(96,155),(99,181),(88,189),(81,181)],2)
ell((68,158,90,194),1)
# Shoes and toes.
ell((53,190,77,201),1);ell((83,190,108,201),1)
for x in (58,64,89,95):line([(x,197),(x,200)],0)
# Cheeks, ears, head.
ell((49,113,61,128),1);ell((91,112,104,127),1)
ell((53,109,101,149),1);ell((47,128,106,150),1)
# Eyes, pupils, raised brows.
rect((64,118,70,129),0);rect((84,117,90,128),0)
rect((65,119,66,121),1);rect((85,118,86,120),1)
line([(62,115),(70,113)],0,2);line([(83,112),(92,114)],0,2)
ell((73,130,83,136),0)
line([(78,136),(78,141),(70,144),(65,142)],0)
line([(78,141),(85,144),(91,139)],0)
rect((74,143,82,151),0);rect((75,143,77,149),1);rect((79,143,81,149),1)
for y in (133,138):line([(49,y),(60,y+1)],0);line([(94,y+1),(106,y-1)],0)
# Hardhat with blue rib stripes and bright brim.
poly([(52,116),(56,102),(67,96),(87,97),(98,105),(101,115)],2)
poly([(66,98),(70,98),(76,111),(72,112)],0)
poly([(82,98),(86,99),(91,111),(87,111)],0)
rect((49,113,103,117),2);line([(52,118),(99,118)],0)
# Banjo: five-string neck, pegs, circular pot and skin.
line([(91,166),(124,130)],2,7);line([(93,166),(126,130)],0,3)
for i in range(5):
 x=102+i*4;y=154-i*4;line([(x-2,y-2),(x+3,y+3)],1)
poly([(120,133),(119,126),(126,119),(134,124),(130,132)],2)
for x,y in ((120,123),(127,118),(134,123),(132,130)):ell((x-2,y-2,x+2,y+2),1)
ell((71,153,110,194),2);ell((75,157,106,190),1);ell((79,161,102,186),0)
for x in (87,90,93):line([(x,161),(x,185)],1)
rect((85,179,96,181),2);poly([(85,187),(97,187),(94,191),(88,191)],2)
# Fretting paw wraps neck, separate from animated picking arm.
line([(98,151),(110,145),(119,136)],1,7)
line([(112,143),(117,143)],0);line([(115,139),(120,139)],0)
mascot=False
# River wavelets are animated at runtime. Small bank grass stamps.
for x,y in ((20,195),(130,198),(238,197),(296,196)):
 line([(x-3,y-5),(x,y),(x,y-7),(x,y),(x+4,y-5)],0,2)
# Reuse the game's original pixel alphabet; bake large type once at build time.
import re
src=(Path(__file__).resolve().parents[1]/'src/icon_graphics.c').read_text()
keys=re.search(r'glyph_keys\[\]="([^"]+)"',src).group(1)
rows=re.search(r'glyphs\[\]\[7\]=\{(.*?)\n\};',src,re.S).group(1)
font=[list(map(int,re.findall(r'\d+',r))) for r in re.findall(r'\{([^}]+)\}',rows)]
def text(x,y,t,scale,c):
 for ch in t:
  if ch in keys:
   for row,bits in enumerate(font[keys.index(ch)]):
    for col in range(5):
     if bits & (1<<(4-col)):rect((x+col*scale,y+row*scale,x+(col+1)*scale-1,y+(row+1)*scale-1),c)
  x+=6*scale
text(103,12,'WASI RIVER BLUEGRASS',1,1)
text(101,26,'RIVER',4,2)
text(59,59,'KEEPERS',5,2)
text(85,98,'A BLUEGRASS WATER ADVENTURE',1,1)
# Pack 4 pixels per byte, least significant pair first; RLE bytes.
pix=list(im.getdata());packed=bytes(sum(pix[y*320+x+k]<<(2*k) for k in range(4)) for y in range(240) for x in range(0,320,4))
# LZ packets: literal count (1..127), or 3..130-byte backward copy.
# A 16-bit offset reuses repeated scan lines, glyphs and blank regions.
rle=[];i=0;literal=[]
def flush():
 if literal:rle.append(len(literal));rle.extend(literal);literal.clear()
while i<len(packed):
 best=0;distance=0
 # Row repeats are common; a 4 KB window keeps the build search bounded.
 for j in range(max(0,i-4096),i):
  if packed[j]!=packed[i]:continue
  n=1
  while n<130 and i+n<len(packed) and packed[j+n]==packed[i+n]:n+=1
  if n>best:best=n;distance=i-j
  if best==130:break
 if best>=4:
  flush();rle.extend([128+best-3,distance&255,distance>>8]);i+=best
 else:
  literal.append(packed[i]);i+=1
  if len(literal)==127:flush()
flush()
# Independently round-trip the stream before producing a target header.
decoded=bytearray();k=0
while k<len(rle):
 control=rle[k];k+=1
 if control&128:
  n=(control&127)+3;distance=rle[k]+256*rle[k+1];k+=2
  for _ in range(n):decoded.append(decoded[-distance])
 else:decoded.extend(rle[k:k+control]);k+=control
assert bytes(decoded)==packed
root=Path(__file__).resolve().parents[1]
(root/'src/title_art.h').write_text('/* Generated by scripts/build-title-art.py; original 320x240 four-colour art. */\nstatic const unsigned char title_art_rle[]={\n'+''.join(','.join(map(str,rle[i:i+32]))+',\n' for i in range(0,len(rle),32))+'};\n')
im.save(root/'assets/title-art.png')
print(f'Title background: {len(packed)} bytes, {len(rle)} RLE bytes')
