#!/usr/bin/env python3
import json,pathlib,math,re
r=pathlib.Path(__file__).resolve().parents[1]
a=json.loads((r/'assets/voices/singing.json').read_text());b=(r/'assets/voices/songs').read_bytes()
assert len(a)==5 and len(b)==4860
for i,s in enumerate(a):
 assert s['offset']==i*972 and s['frames']==81 and s['duration_ms']==2025
 f=[b[s['offset']+12*j:s['offset']+12*(j+1)] for j in range(81)]
 assert f[-1]==bytes([15]+[0]*11) and all(x[0]<15 for x in f[:-1])
 for j,x in enumerate(f[:-1]):
  assert x[0]<=7 and x[1]<64
  assert all(v<2**w for v,w in zip(x[2:],[5,5,4,4,4,4,4,3,3,3]))
  if x[1]:assert x[1]==s['pitch_indices'][0][j//20]
 for j in range(4):assert any(x[1] for x in f[j*20:(j+1)*20])
 assert all(abs(1200*math.log2(actual/target))<50 for actual,target in zip(s['actual_hz'],s['target_hz']))
print('PASS five 4-note phrases, 25 ms framing, stop boundaries, coefficient ranges and G-key tuning within 50 cents')
