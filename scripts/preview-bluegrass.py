#!/usr/bin/env python3
"""Render the shared score as a mono square-wave preview, not emulator capture."""
import argparse, pathlib, re, wave, array, sys
p=argparse.ArgumentParser();p.add_argument('output',type=pathlib.Path);a=p.parse_args()
s=(pathlib.Path(__file__).resolve().parent.parent/'src/bluegrass.h').read_text()
notes=list(map(int,re.findall(r'\d+',s.split('bluegrass_notes[] = {')[1].split('}')[0])))
step=int(re.search(r'MUSIC_STEP_MS (\d+)',s)[1]);gate=int(re.search(r'MUSIC_GATE_MS (\d+)',s)[1])
rate=22050; samples=array.array('h')
for hz in notes:
 for i in range(rate*step//1000):
  samples.append((4000 if (i*hz*2//rate)%2==0 else -4000) if hz and i<rate*gate//1000 else 0)
if sys.byteorder!='little': samples.byteswap()
a.output.parent.mkdir(parents=True,exist_ok=True)
with wave.open(str(a.output),'wb') as w:
 w.setnchannels(1);w.setsampwidth(2);w.setframerate(rate);w.writeframes(samples.tobytes())
print(f'{len(notes)} notes/rests; {len(samples)/rate:.2f}s; square-wave score preview')
