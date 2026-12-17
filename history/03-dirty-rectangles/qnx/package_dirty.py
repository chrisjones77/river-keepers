#!/usr/bin/env python3
"""Package the verified dirty-renderer build without replacing earlier editions."""
import pathlib, json, hashlib, zipfile, subprocess, struct, re
r=pathlib.Path(__file__).resolve().parents[1]; b=r/'build/qnx'; w=r/'build/qnx-dirty'; e=w/'evidence'; d=r/'dist'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
original=pathlib.Path(__import__('os').environ['ICON_BASE_IMAGE'])
assert sha(original)=='3096757d833d5da9b8d56f5227c1fb0676c9f1867c75fdcf1765a967edd3cb9c'
image=d/'WRBG-River-Keepers-QNX-Dirty.img'
cli=str(r.parents[1]/'target/release/icon-cli')
subprocess.run([cli,'disk',str(image),'get','/plant/plant',str(e/'native-plant')],check=True)
assert sha(b/'plant')==sha(e/'native-plant')
units=json.loads((b/'units.json').read_text()); compiled=json.loads((b/'compiled.json').read_text())
assert all(compiled[n]==sha(b/n) for n in units) and compiled['header']==sha(b/'shared.h')
receipts={p.name:p.read_text() for p in e.glob('*receipt.txt')}
assert len(receipts)==7
assert (e/'tasks-active.txt').read_text().count('/plant/plant')==3
assert '/plant/plant' not in (e/'tasks-stopped.txt').read_text()
for s in receipts.values():
 assert 'TASKS started=2 joined=2 faults=0' in s and 'overflow=0' in s
 assert 'ended=1 verified=1 handoff=1' in s and 'TIMING skipped=0' in s
for name,marker in [('blit.txt','BLITTER checks=345600 failures=0'),('voices-animated.txt','QNX VOICES played=27 faults=0'),('controls.txt','failures=0'),('redraw-stress.txt','REPLAY events=14 moves=12 keys=2 dx=0 dy=0')]:
 s=(e/name).read_text();assert marker in s and 'TASKS started=2 joined=2 faults=0' in s
 if name=='voices-animated.txt':assert 'skipped=0' in s
bench=(e/'benchmark.txt').read_text();assert 'skipped=0 voices=0 faults=0' in bench
measure=lambda s:[dict(station=int(a),phase=int(b),frames=int(c),total_ms=int(d),max_ms=int(f)) for a,b,c,d,f in re.findall(r'BENCH station=(\d+) phase=(\d+) frames=(\d+) total=(\d+) max=(\d+)',s)]
report={
 'target':'Original ICON workstation, 1 MiB, QNX 2.05b / SSW 4.10.05, Quantum C',
 'original_unchanged':True,'original_sha256':sha(original),
 'load_header_u16':list(struct.unpack('<7H',(b/'plant').read_bytes()[:14])),
 'renderer':{'damage_limit':16,'cache_bytes':65536,'sprite_slots':15,'sprite_slot_bytes':2880,'game_snapshot_offset':62400,'cursor_max_bytes':512,'animation_target_ms':150,'native_masked_blitter':True},
 'fresh_boot_demo':json.loads((w/'demo/capture.json').read_text()),
 'demo_console':(w/'demo/console.txt').read_text(),
 'visual_review':'Contact sheet inspected: title, map, inspection, learning card, all four stations, water tour; console restoration verified.',
 'baseline':measure((w/'baseline-bench.txt').read_text()),'optimized':measure(bench),
 'tests':{'host_pixels':(w/'host-pixels.txt').read_text(),'core':(w/'core-check.txt').read_text(),'shared_frontend':(w/'elks-regression.txt').read_text(),'missions':receipts,**{name:(e/name).read_text() for name in ['blit.txt','voices-animated.txt','controls.txt','redraw-stress.txt','benchmark.txt','filesystem.txt','tasks-active.txt','tasks-stopped.txt']}},
 'artifacts':{str(p.relative_to(r)):{'sha256':sha(p),'bytes':p.stat().st_size} for p in [image,b/'plant',b/'voices',d/'WRBG-River-Keepers-QNX-Dirty-Demo.mp4']},
 'limits':['Guest timer resolution is 50 ms: zero ticks is below resolution, not zero execution time.','Speech start/service calls produced audio-task gaps up to 800 ms in the all-voices stress; no skipped notes or speech faults were recorded.','Cold sprite poses and complete scene/state changes still use software primitives; 150 ms is a target, not guaranteed FPS.','Input sampling is 50 ms; no reconstruction between samples.','Tested in the emulator, not physical hardware.','Speech completion and music timing tested; no separate human listening acceptance.','Normal exit restores console and frees cache; forced termination is not guaranteed to restore hardware state.']}
(e/'verification.json').write_text(json.dumps(report,indent=2)+'\n')
archive=d/'WRBG-River-Keepers-QNX-Dirty-Source.zip'
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
 for folder in ['qnx','src','assets','tests']:
  for p in (r/folder).rglob('*'):
   if p.is_file() and '__pycache__' not in p.parts:z.write(p,p.relative_to(r))
 for p in [r/'Makefile',r/'README.md',b/'plant',b/'voices',b/'plant.c',b/'shared.h',b/'hw.a',b/'units.json',b/'build.txt',b/'compiled.json']+[b/n for n in units]+list(e.glob('*.txt'))+[e/'verification.json',e/'demo-contact.png',w/'demo/capture.json',w/'demo/console.txt']+list(w.glob('*.txt')):
  z.write(p,p.relative_to(r))
print(archive)
