#!/usr/bin/env python3
import pathlib,json,subprocess,argparse
root=pathlib.Path(__file__).resolve().parents[1]; build=root/'build/qnx'
p=argparse.ArgumentParser();p.add_argument('--socket',default='/tmp/wrbg-qnx2.sock');p.add_argument('--skip',type=int,default=0);a=p.parse_args()
ci=[str(root.parents[1]/'target/release/icon-ci'),'--socket',a.socket]
def run(*args):
 s=subprocess.check_output(ci+list(args),text=True);print(s,flush=True);return s
units=json.loads((build/'units.json').read_text())
run('floppy-new')
for n in ['shared.h','hw.a','voices']+units:
 run('put','fd',str(build/n),'/'+n,*(['--text'] if n!='voices' else []))
 run('run','--timeout','20','copy 2:/'+n+' /tmp/'+n)
logs=[]
for n in units[a.skip:]:
 s=run('run','--timeout','180','cc /tmp/'+n+' -core');logs.append(s)
 if any(x in s for x in ['error','Error','Fatal','unknown','changed','not supported']):raise SystemExit('Compile failed: '+n)
run('run','--timeout','30','cc /tmp/hw.a -core')
# cc accepts object files and drives the normal native linker.
link='cc '+' '.join('/tmp/'+n.replace('.c','.o') for n in units)+' /tmp/hw.o c=/tmp/plant'
(build/'link').write_text(link+'\n')
run('put','fd',str(build/'link'),'/link','--text')
run('run','--timeout','20','copy 2:/link /tmp/link')
s=run('run','--timeout','120','sh /tmp/link')
logs.append(s);(build/'build.txt').write_text('\n'.join(logs))
if 'Total size is' not in s or 'undefined' in s or 'multiply defined' in s:raise SystemExit('Link failed')
