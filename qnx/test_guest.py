#!/usr/bin/env python3
from cli_tools import find_tool
"""Play real QNX guest challenges with trackball movement and ACTION clicks.
No in-game state injection. Requires a logged-in workstation, slot 1.
"""
import subprocess,pathlib,argparse,json,re,wave,secrets
from contextlib import ExitStack
root=pathlib.Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('--socket');p.add_argument('--grade',type=int,default=0);p.add_argument('--scenario',type=int,default=0);p.add_argument('--rapid',action='store_true');p.add_argument('--music-off',action='store_true',help='check ICON2 action cues with the tune muted');p.add_argument('--output',default='build/qnx-rtos/evidence');p.add_argument('--target',choices=('icon1','icon2'),default='icon1');p.add_argument('--gallery',action='store_true',help='visit and verify illustrated ICON2 views');a=p.parse_args()
if a.gallery and a.target!='icon2':p.error('--gallery requires --target icon2')
if a.music_off and a.target!='icon2':p.error('--music-off requires --target icon2')
a.socket=a.socket or ('/tmp/river-keepers.sock' if a.target=='icon1' else '/tmp/river-keepers-icon2.sock')
out=root/a.output;out.mkdir(exist_ok=True,parents=True)
ci=[find_tool('icon-ci'),'--socket',a.socket]
def cmd(*s):
 if a.target=='icon2' and s[0] in ('type','mouse','click','screenshot'):
  if s[0]=='click':s=('icon2-key','0','49')
  else:s=('icon2-'+s[0],'0',*s[2:])
 return subprocess.check_output(ci+list(s),text=True)
# The emulator buffers a bounded number of DAC transitions, not a whole
# mission. Drain between input events while preserving the exact input timing.
audio_file=None
audio_elapsed=0
def drain_audio():
 chunk=out/'pump-chunk.wav'
 cmd('icon2-audio','0','save',str(chunk))
 with wave.open(str(chunk),'rb') as part:
  if audio_file.tell()==0:audio_file.setparams(part.getparams())
  audio_file.writeframes(part.readframes(part.getnframes()))
 chunk.unlink()
def idle(t=1):
 global audio_elapsed
 cmd('idle',str(t))
 if audio_file:
  audio_elapsed+=t
  if audio_elapsed>=6:
   drain_audio();audio_elapsed=0
def key(s):cmd('type','1',s);idle(2.5)
x,y=160,120
log=[]
def move(nx,ny,delay=2.5):
 global x,y
 cmd('mouse','1',str(nx-x),str(ny-y));x,y=nx,ny;idle(delay)
def click(nx,ny):move(nx,ny);cmd('click','1');idle(2.5)
def shot(name):cmd('screenshot','1',str(out/(f'g{a.grade}-s{a.scenario}-{name}.ppm')))
def check_view(name):
 if not a.gallery:return
 from PIL import Image
 build=root/'build/qnx-icon2'
 file,x,y,w,h=json.loads((build/'gallery.json').read_text())[name]
 data=(build/file).read_bytes()
 words=(0x3100,0xefa0,0x4cf0,0x9d30,0x4210,0xffd0,0x5af0,0x6c30,
        0x5320,0xfed0,0x38e0,0x7e50,0x2100,0xcfe0,0x6df0,0xac30)
 inks=[tuple(17*((v>>s)&15) for s in (4,8,12)) for v in words]
 samples=[]
 for dy in range(2,h-1,3):
  for dx in range(2,w-1,3):
   idx=(data[(dy*w+dx)//2]>>(4*(dx%2)))&15
   # Active musicians cover these backing rectangles with independent cels.
   if name in ('LAB','AIR','OFFICE') and 48<=dx<232:continue
   if name.startswith('LESSON_') and name not in ('LESSON_INSPECT','LESSON_REPAIR') and dx<184:continue
   if name in ('ADJUST','CALIBRATE') and dx<151:continue
   if idx not in (0,4,8,12) and (name not in ('HELP','AUDIT','INCIDENT','TREND','COSTS') or dy>18):
    samples.append(((2*(x+dx),2*(y+dy)),inks[idx]))
 assert len(samples)>12,name
 frame=out/'view.ppm'
 for _ in range(18):
  cmd('screenshot','1',str(frame))
  with Image.open(frame) as im:
   pix=im.load()
   ratio=sum(pix[xy]==rgb for xy,rgb in samples)/len(samples)
   if ratio>.85:
    # A cold page transfer can expose the picture ahead of its live lettering.
    idle(1.5);cmd('screenshot','1',str(frame))
    with Image.open(frame) as settled:settled.save(out/(name.lower()+'.png'))
    return
  idle(.5)
 raise AssertionError(f'{name}: only {ratio:.0%} of illustrated pixels matched')
def station(n,tool):
 key('2')
 location=((64,70),(62,142),(223,64),(243,142))[n] if a.target=='icon2' else (45+n*76,90)
 click(*location)
 if n:check_view(('','LAB','AIR','OFFICE')[n])
 shot('station'+str(n));click(44+tool*77,185)
def lesson(name):check_view("LESSON_"+name);click(160,195)
def stop_game():
 # Cleanup must also work when the capture or audio drain itself failed.
 cmd('type','1','q')
 cmd('idle','4.5')

def restore_console():
 cmd('type','1','stty +edit +echo\\r')
 cmd('idle','1')

def collect_receipt():
 global receipt
 receipt=cmd('run','cat '+receipt_file)
 cmd('run','rm '+receipt_file)

def check_navigation():
 from PIL import Image
 def strip(name,top,bottom):
  path=out/(name+'.ppm')
  cmd('screenshot','1',str(path))
  with Image.open(path) as image:
   return image.crop((0,top*2,640,bottom*2)).tobytes()
 move(62,142)
 lab=strip('hover-lab',205,216)
 move(64,70)
 assert strip('hover-pump',205,216)!=lab,'station hover did not change'
 key(']')
 assert strip('keyboard-lab',205,216)==lab,'pointer overrode keyboard selection'
 key(' ')
 check_view('LAB')
 key('2')
 click(64,70)
 # Returning from a musician also reloads the pump backdrop from disk.
 idle(6)
 normal=strip('pump-prompt',205,216)
 key('p')
 assert strip('pump-rejected',205,216)!=normal,'missing repair explanation'
 key(']')
 assert strip('pump-cleared',205,216)==normal,'stale repair explanation'
 key('2')

with ExitStack() as cleanup:
 if a.target=='icon2':
  receipt_file='/tmp/rk'+secrets.token_hex(4)
  cleanup.callback(restore_console)
  cmd('type','1','stty -edit -echo\\r');idle(1)
  audio_file=cleanup.enter_context(wave.open(str(out/'pump.wav'),'wb'))
  cmd('icon2-audio','0','start')
  cmd('type','1',f'/plant/plant >{receipt_file}\\r')
  cleanup.callback(collect_receipt)
  cleanup.callback(stop_game)
  idle(8);idle(7);idle(5)
 else:
  cmd('type','1','sh /plant/run\\r')
  cleanup.callback(stop_game)
  idle(7)
 if a.music_off:key('t')
 if a.grade:click(270,215)
 click(160,215)
 if a.gallery and a.scenario==0:
  for shortcut,name in [('1','HELP'),('l','WATER'),('3','INCIDENT'),('4','TREND'),('5','AUDIT'),('a','COSTS'),('h','REVIEW')]:
   key(shortcut);check_view(name)
  key('r')
  check_navigation()
 for i in range(a.scenario):key('n')
 print('Testing grade',a.grade,'scenario',a.scenario,flush=True)
 station(0,0)
 # Deliberate early guess must fail without granting an inspection.
 bolts,ybolt=((124,196,268),152) if a.target=="icon2" else ((80,160,240),103)
 click(bolts[1],ybolt)
 for xx in bolts:move(xx,ybolt,0.15 if a.rapid else 2.5)
 shot('inspect')
 click(bolts[1] if a.scenario==0 else 160,ybolt if a.scenario==0 else 172);lesson("INSPECT")
 print('inspection completed',flush=True)
 station(1,0);check_view('SAMPLE_HARD' if a.grade else 'SAMPLE')
 # A direct crossing must reject the contaminated sample, then retry cleanly.
 click(38,120);move(279,120)
 click(38,120)
 for pt in [(110,120),(110,80),(215,80),(215,120),(279,120)]:move(*pt,delay=0.15 if a.rapid else 2.5)
 shot('sample');click(279,120);lesson("SAMPLE")
 print('sample completed',flush=True)
 if a.scenario==0:
  station(0,1);check_view("REPAIR");click(40,143)
  for pt in [(90,111),(160,83),(230,111)]:click(*pt)
  lesson("REPAIR")
 else:
  station(2,0);check_view("ADJUST");click(60,125);click(160,172) # deliberately insufficient capacity
  click(260,125);shot('capacity');click(160,172);lesson('ADJUST')
 if a.scenario==2:
  station(1,1);check_view("CALIBRATE");click(206,125);shot('calibration');click(160,172);lesson('CALIBRATE')
 print('repair/adjust completed',flush=True)
 station(1,2);check_view("VERIFY")
 flow=[49,85,73][a.scenario]
 for xx in (80,160,240):click(xx,172-flow)
 shot('verify');click(85,190);lesson('VERIFY')
 station(3,2) # document
 click(275,185) # finish
 check_view('REWARD');shot('reward')
 if audio_file:drain_audio()
if a.target=='icon1':receipt=cmd('screen','1')
if a.gallery:
 players=re.search(r'PLAYERS lab=(\d+) air=(\d+) office=(\d+)',receipt)
 assert players, 'missing crew animation receipt'
 lab,air,office=map(int,players.groups())
 assert lab & 16 and office & 16 and (a.scenario==0 or air & 16), 'missing crew reaction'
if a.target=='icon2':
 band=re.search(r'PUMP cells=(\d+) reactions=(\d+)',receipt)
 assert band and min(map(int,band.groups()))>0,'pump phrases or Quack reactions missing'
else:receipt='TASKS '+receipt.rsplit('TASKS ',1)[-1]
(out/f'g{a.grade}-s{a.scenario}{"-rapid" if a.rapid else ""}-receipt.txt').write_text(receipt)
print(receipt,flush=True)
assert 'TASKS started=2 joined=2 faults=0' in receipt,'task lifecycle failed'
assert 'overflow=0' in receipt,'input overflow'
assert 'ended=1 verified=1 handoff=1' in receipt,'mission did not finish verified'
assert 'faults=0' in receipt,'speech fault'
assert f'grade={"6-8" if a.grade else "4-5"}' in receipt
assert 'pending=-1' in receipt
assert re.search(r'retries=[1-9]',receipt),'negative cases were not exercised'
if a.target=='icon2':
 import array,wave
 screenshot=out/f'g{a.grade}-s{a.scenario}-station0.ppm'
 header,dimensions,maximum,pixels=screenshot.read_bytes().split(b'\n',3)
 assert header==b'P6' and maximum==b'255' and len(pixels)==640*480*3,'invalid ICON2 capture'
 colours=set(zip(pixels[::3],pixels[1::3],pixels[2::3]))
 assert len(colours)==16,f'pump station rendered {len(colours)} colours'
 # Compare the static scenery in the real framebuffer with the packed guest asset.
 bank=(root/'build/qnx-icon2/pumpart').read_bytes()
 palette=(0x3100,0xefa0,0x4cf0,0x9d30,0x4210,0xffd0,0x5af0,0x6c30,
          0x5320,0xfed0,0x38e0,0x7e50,0x2100,0xcfe0,0x6df0,0xac30)
 rgb=[bytes(17*((word>>s)&15) for s in (4,8,12)) for word in palette]
 hits=total=0
 for y in range(18,162,3):
  for x in range(0,320,3):
   ink=(bank[(y-18)*160+x//2]>>(4*(x%2)))&15
   off=(2*y*640+2*x)*3
   hits+=pixels[off:off+3]==rgb[ink];total+=1
 assert hits/total>.90,f'illustrated pump backdrop mismatch ({hits}/{total})'
 with wave.open(str(out/'pump.wav'),'rb') as sound:
  assert sound.getsampwidth()==2 and sound.getnchannels()==1
  rate=sound.getframerate()
  samples=array.array('h',sound.readframes(sound.getnframes()))
 assert len(set(samples))>100 and min(samples)<0<max(samples),'missing sampled audio'
 # A full emulator transition buffer used to drop the rest of the soundtrack.
 if a.music_off:
  assert 'MUSIC enabled=0' in receipt
  # Skip startup. Actions should make sound, with audible rests between them.
  levels=[max(samples[i:i+rate]) for i in range(20*rate,len(samples)-rate,rate)]
  assert max(levels)>100 and min(levels)<32,'expected isolated action cues'
 else:
  for start in range(10*rate,len(samples)-5*rate,3*rate):
   assert max(samples[start:start+3*rate])>32,f'silent capture near {start//rate}s'
 print(f'ICON2 pump: {len(colours)} colours, audio range {min(samples)} to {max(samples)}')
print('PASS native QNX mission and retry gates',flush=True)
