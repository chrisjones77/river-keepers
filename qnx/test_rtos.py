#!/usr/bin/env python3
from cli_tools import find_tool
"""Inject ordered input while the UI task deliberately spends 3 s redrawing."""
import pathlib,subprocess,re,argparse
root=pathlib.Path(__file__).resolve().parents[1];p=argparse.ArgumentParser();p.add_argument('--socket',default='/tmp/river-keepers.sock');p.add_argument('--output',default='build/qnx-rtos/evidence');a=p.parse_args()
out=root/a.output;out.mkdir(parents=True,exist_ok=True)
ci=[find_tool('icon-ci'),'--socket',a.socket]
def run(*args):return subprocess.check_output(ci+list(args),text=True)
subprocess.run(['python3',str(root/'qnx/build_helper.py'),str(root/'qnx/rtos_test.c'),'--socket',a.socket],check=True)
run('run','--slot','1','stty -edit -echo')
run('type','1','/tmp/rtest\\r');run('wait-text','1','RTOS READY','15');run('idle','0.3')
for i in range(12):
 run('mouse','1',str(12 if i%2==0 else -12),'0');run('idle','0.1')
 if i in (3,8):run('click','1')
run('idle','5')
s=run('screen','1');s='TASKS '+s.rsplit('TASKS ',1)[-1];(out/'redraw-stress.txt').write_text(s);print(s)
run('type','1','stty +edit +echo\\r');run('idle','1')
assert 'TASKS started=2 joined=2 faults=0' in s
assert 'overflow=0' in s
assert re.search(r'INPUT samples=14 highwater=14 overflow=0 maxgap=[12] ',s)
assert re.search(r'AUDIO cycles=\d+ maxgap=[12]\b',s)
m=re.search(r'REDRAW frames=(\d+) audio.cycles=(\d+) notes=(\d+)',s);assert m and int(m[1])>=2 and int(m[2])>=30 and int(m[3])>=8
m=re.search(r'REPLAY events=(\d+) moves=(\d+) keys=(\d+) dx=(-?\d+) dy=(-?\d+)',s);assert m and int(m[2])==12 and int(m[3])==2 and int(m[4])==0 and int(m[5])==0
assert 'MUTED sounding=0' in s
print('PASS independent native input and music through redraw load')
