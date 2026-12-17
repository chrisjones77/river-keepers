#!/usr/bin/env python3
"""Cut matching video/actual-speaker intervals from the reproducible recording."""
import argparse,json,pathlib,subprocess
p=argparse.ArgumentParser();p.add_argument('capture',type=pathlib.Path);p.add_argument('events',type=pathlib.Path);p.add_argument('output',type=pathlib.Path);a=p.parse_args()
clips=json.loads(a.events.read_text())['highlights'];n=len(clips)
f=['[0:v]split='+str(n)+''.join(f'[vs{i}]' for i in range(n)), '[1:a]asplit='+str(n)+''.join(f'[as{i}]' for i in range(n))]
for i,(start,end) in enumerate(clips):
 assert 0<=start<end
 f.extend([f'[vs{i}]trim=start={start}:end={end},setpts=PTS-STARTPTS[v{i}]',f'[as{i}]atrim=start={start}:end={end},asetpts=PTS-STARTPTS[a{i}]'])
f.extend([''.join(f'[v{i}][a{i}]' for i in range(n))+f'concat=n={n}:v=1:a=1[rv][ra]','[rv]scale=1280:960:flags=neighbor[v]','[ra]volume=0.8[a]'])
subprocess.run(['ffmpeg','-y','-v','error','-i',str(a.capture/'capture-video.mp4'),'-f','f32le','-ar','22050','-ac','1','-i',str(a.capture/'speaker.f32le'),'-filter_complex',';'.join(f),'-map','[v]','-map','[a]','-c:v','libx264','-preset','fast','-crf','18','-pix_fmt','yuv420p','-c:a','aac','-b:a','128k','-movflags','+faststart',str(a.output)],check=True)
print('Matched audio/video highlights:',sum(end-start for start,end in clips),'seconds')
