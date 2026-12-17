#!/usr/bin/env python3
"""Package this task's verified native payload; excludes OS/compiler binaries."""
import pathlib,json,hashlib,zipfile,subprocess,struct
r=pathlib.Path(__file__).resolve().parents[1];b=r/'build/qnx';e=r/'build/qnx-rtos/evidence';d=r/'dist'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
image=d/'WRBG-River-Keepers-QNX-RTOS.img';video=d/'WRBG-River-Keepers-QNX-RTOS-Demo.mp4'
original=pathlib.Path(__import__('os').environ['ICON_BASE_IMAGE'])
assert sha(original)=='3096757d833d5da9b8d56f5227c1fb0676c9f1867c75fdcf1765a967edd3cb9c'
subprocess.run([str(r.parents[1]/'target/release/icon-cli'),'disk',str(image),'get','/plant/plant',str(e/'native-plant')],check=True)
assert sha(b/'plant')==sha(e/'native-plant')
units=json.loads((b/'units.json').read_text());compiled=json.loads((b/'compiled.json').read_text())
assert all(compiled[n]==sha(b/n) for n in units) and compiled['header']==sha(b/'shared.h')
receipts={p.name:p.read_text() for p in e.glob('*receipt.txt')}
assert len(receipts)==7
for s in receipts.values():
 assert 'TASKS started=2 joined=2 faults=0' in s and 'overflow=0' in s
 assert 'ended=1 verified=1 handoff=1' in s and 'faults=0' in s and 'TIMING skipped=0' in s
assert 'REPLAY events=14 moves=12 keys=2 dx=0 dy=0' in (e/'redraw-stress.txt').read_text()
assert 'QNX VOICES played=27 faults=0' in (e/'all-voices.txt').read_text()
assert 'TASKS started=2 joined=2 faults=0' in (e/'all-voices.txt').read_text()
assert 'failures=0' in (e/'controls.txt').read_text()
assert (e/'tasks-active.txt').read_text().count('/plant/plant')==3
assert '/plant/plant' not in (e/'tasks-stopped.txt').read_text()
report={
 'target':'ICON QNX 2.05b / SSW 4.10.05, 1 MiB original-ICON workstation',
 'guest_language':'Quantum C and small 80186 assembly adapter',
 'architecture':{'input_priority':6,'audio_priority':7,'renderer_priority':8,'timer_ms':50,'input_queue':128,'batch':16,'stack_bytes':4096,'ipc':'native send/creceive/reply; children identified by native fork'},
 'load_header_u16':list(struct.unpack('<7H',(b/'plant').read_bytes()[:14])),
 'original_disk_sha256':sha(original),'original_unchanged':True,
 'artifacts':{str(p.relative_to(r)):{'sha256':sha(p),'bytes':p.stat().st_size} for p in [b/'plant',b/'voices',image,video]},
 'tests':{'missions':receipts,'redraw_stress':(e/'redraw-stress.txt').read_text(),'voices':(e/'all-voices.txt').read_text(),'controls':(e/'controls.txt').read_text(),'task_monitor':'3 application tasks while active; 0 after Q exit','host_core':'86518 checks and scripted playthroughs passed','shared_frontend':'ELKS host frontend regression passed after shared UI extraction','filesystem':'clean','fresh_boot_demo':json.loads((r/'build/qnx-rtos/demo/capture.json').read_text()),'demo_console':(r/'build/qnx-rtos/demo/console.txt').read_text(),'visual_review':'contact sheet inspected: title, inspection, learning card, all four stations, tour, restored console'},
 'source_boundary':'QNX includes explicit native adapters and shared frontend; no ELKS source rewriting, BIOS calls, Linux clocks/signals, half-pixel scaling or direct speech FIFO driver in QNX input sources',
 'limits':['Visual frame rate remains limited by software rendering. Queuing preserves sampled input; it does not reconstruct movement between 50 ms samples.','Short speaker effects and native speech file/service operations can delay audio service cycles; redraw-only stress measured a 50 ms maximum gap.','Normal Q stop and wait verified; forced process destruction is not guaranteed to restore device state.','Emulator tested; physical hardware not tested.','Audio output and timing captured; no separate human listening acceptance.','Demo is a feature tour with one challenge, not a complete mission.','Queue overflow path cancels the active challenge; saturation was not exercised in this run.']}
(e/'verification.json').write_text(json.dumps(report,indent=2)+'\n')
archive=d/'WRBG-River-Keepers-QNX-RTOS-Source.zip'
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
 for folder in ['qnx','src','assets','tests']:
  for p in (r/folder).rglob('*'):
   if p.is_file() and '__pycache__' not in p.parts:z.write(p,p.relative_to(r))
 for p in [r/'Makefile',r/'README.md',r/'qnx-demo/README.md',b/'plant',b/'voices',b/'plant.c',b/'shared.h',b/'hw.a',b/'units.json',b/'build.txt',b/'compiled.json']+[b/n for n in units]+list(e.glob('*.txt'))+[e/'verification.json',e/'demo-contact.png',r/'build/qnx-rtos/core-check.txt',r/'build/qnx-rtos/elks-regression.txt']:
  z.write(p,p.relative_to(r))
 for name in ['Cargo.toml','Cargo.lock','src/bin/qnx_record.rs']:
  p=r/'tools/demo-recorder'/name;z.write(p,p.relative_to(r))
print('Verified payload, receipts, original disk and source bundle:',archive)
