#!/usr/bin/env python3
"""Caption real emulator frames; compress only the boot and its captured audio."""
import pathlib,subprocess,json,bisect
from PIL import Image,ImageDraw,ImageFont
root=pathlib.Path(__file__).resolve().parent.parent
e=root/'evidence/demo';out=root/'outputs';out.mkdir(exist_ok=True)
events=json.loads((e/'events.json').read_text())['events'];times=[v['at'] for v in events]
font=ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial.ttf',28)
small=ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial.ttf',20)
dec=subprocess.Popen(['ffmpeg','-v','error','-i',str(e/'capture-video.mp4'),'-f','rawvideo','-pix_fmt','rgb24','-'],stdout=subprocess.PIPE)
enc=subprocess.Popen(['ffmpeg','-y','-v','error','-f','rawvideo','-pix_fmt','rgb24','-s','1440x1080','-r','15','-i','-','-c:v','libx264','-preset','fast','-crf','20','-pix_fmt','yuv420p',str(e/'captioned.mp4')],stdin=subprocess.PIPE)
i=0;n=0;size=640*480*3
try:
 while True:
  b=dec.stdout.read(size)
  if not b:break
  if len(b)!=size:raise RuntimeError('Partial frame')
  original=i/15;i+=1
  if original<100 and (i-1)%8:continue
  im=Image.new('RGB',(1440,1080),'#080c1b')
  screen=Image.frombytes('RGB',(640,480),b).resize((1280,960),Image.Resampling.NEAREST)
  im.paste(screen,(80,0));d=ImageDraw.Draw(im)
  d.line((80,975,1360,975),fill='#ffdc00',width=2)
  caption=events[max(0,bisect.bisect_right(times,original)-1)]['caption']
  d.text((80,991),caption,font=font,fill='white')
  detail='BOOT 8x  |  Actual emulator capture' if original<100 else 'REAL-TIME PLAY  |  Actual ICON speaker audio  |  Fictional game'
  d.text((80,1036),detail,font=small,fill='#9faed0')
  d.text((1120,1036),'RIVER KEEPERS',font=small,fill='#ffdc00')
  enc.stdin.write(im.tobytes());n+=1
finally:
 enc.stdin.close();dec.stdout.close()
assert dec.wait()==0 and enc.wait()==0
boot_frames=(1500+7)//8;boot=boot_frames/15
f=f'[0:a]asplit=2[b][g];[b]atrim=0:100,asetpts=PTS-STARTPTS,atempo=2,atempo=2,atempo=2,apad=whole_dur={boot},atrim=duration={boot}[bs];[g]atrim=start=100:end=316,asetpts=PTS-STARTPTS[gs];[bs][gs]concat=n=2:v=0:a=1,volume=0.8[a]'
subprocess.run(['ffmpeg','-y','-v','error','-f','f32le','-ar','22050','-ac','1','-i',str(e/'speaker.f32le'),'-i',str(e/'captioned.mp4'),'-filter_complex',f,'-map','1:v','-map','[a]','-c:v','copy','-c:a','aac','-b:a','128k','-movflags','+faststart',str(out/'River-Keepers-demo.mp4')],check=True)
(e/'edit.json').write_text(json.dumps({'frames':n,'fps':15,'seconds':n/15,'boot_speed':8,'gameplay_speed':1,'audio':'emulator speaker capture, gain 0.8; boot time-compressed with video','video':'actual framebuffer, nearest-neighbour 2x scale, captions outside picture'},indent=2))
print('Rendered',out/'River-Keepers-demo.mp4',n/15,'seconds')
