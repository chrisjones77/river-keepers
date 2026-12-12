#!/usr/bin/env python3
from cli_tools import find_tool
import pathlib,json,subprocess,argparse,hashlib
root=pathlib.Path(__file__).resolve().parents[1]; build=root/'build/qnx'
p=argparse.ArgumentParser();p.add_argument('--socket');p.add_argument('--skip',type=int,default=0);p.add_argument('--incremental',action='store_true');p.add_argument('--target',choices=('icon1','icon2'),default='icon1');a=p.parse_args()
a.socket=a.socket or ('/tmp/river-keepers.sock' if a.target=='icon1' else '/tmp/river-keepers-icon2.sock')
if a.target=='icon2':build=root/'build/qnx-icon2'
ci=[find_tool('icon-ci'),'--socket',a.socket]
def run(*args):
 s=subprocess.check_output(ci+list(args),text=True);print(s,flush=True);return s
run('run','cd /tmp')
units=json.loads((build/'units.json').read_text())
run('floppy-new')
for n in ['shared.h','hw.a','voices']+units:
 run('put','fd',str(build/n),'/'+n,*(['--text'] if n!='voices' else []))
 run('run','--timeout','20','copy 2:/'+n+' /tmp/'+n)
logs=[]
state_path=build/'compiled.json'
previous=json.loads(state_path.read_text()) if state_path.exists() else {}
hashof=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
header_hash=hashof(build/'shared.h')
for n in units[a.skip:]:
 if a.incremental and previous.get('header')==header_hash and previous.get(n)==hashof(build/n):continue
 s=run('run','--timeout','180','cc /tmp/'+n+' -core');logs.append(s)
 if any(x in s for x in ['error','Error','Fatal','unknown','changed','not supported','This should not happen','Out of tree space','unable','Unable','No memory','not found']):raise SystemExit('Compile failed: '+n)
run('run','--timeout','30','cc /tmp/hw.a -core')
# cc accepts object files and drives the normal native linker.
link='cc '+' '.join('/tmp/'+n.replace('.c','.o') for n in units)+' /tmp/hw.o s=4096 c=/tmp/plant'
(build/'link').write_text(link+'\n')
run('put','fd',str(build/'link'),'/link','--text')
run('run','--timeout','20','copy 2:/link /tmp/link')
s=run('run','--timeout','120','sh /tmp/link')
logs.append(s);(build/'build.txt').write_text('\n'.join(logs))
if 'Total size is' not in s or 'undefined' in s or 'multiply defined' in s or 'unresolved' in s or 'Unable to open' in s:raise SystemExit('Link failed')

state_path.write_text(json.dumps(dict({'header':header_hash},**{n:hashof(build/n) for n in units}),indent=2)+'\n')
