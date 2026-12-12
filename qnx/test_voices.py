#!/usr/bin/env python3
from cli_tools import find_tool
"""Sequential native speech stress; run after build/install, with slot 1 at shell."""
import argparse,json,pathlib,subprocess
root=pathlib.Path(__file__).resolve().parents[1];build=root/'build/qnx'
p=argparse.ArgumentParser();p.add_argument('--socket',default='/tmp/river-keepers.sock');p.add_argument('--output',default='build/qnx-rtos/evidence');a=p.parse_args()
ci=[find_tool('icon-ci'),'--socket',a.socket]
def run(*args):return subprocess.check_output(ci+list(args),text=True)
run('put','fd',str(root/'qnx/voice_test.c'),'/vtest.c','--text','--replace')
run('run','copy 2:/vtest.c /tmp/vtest.c')
print(run('run','--timeout','120','cc /tmp/vtest.c -core'))
units=json.loads((build/'units.json').read_text())
# The last generated unit contains main. The helper supplies its own main.
assert 'main(' in (build/units[-1]).read_text() or 'main (' in (build/units[-1]).read_text()
link='cc '+' '.join('/tmp/'+n.replace('.c','.o') for n in units[:-1])+' /tmp/hw.o /tmp/vtest.o s=4096 c=/tmp/vtest\n'
(build/'vlink').write_text(link)
run('put','fd',str(build/'vlink'),'/vlink','--text','--replace')
run('run','copy 2:/vlink /tmp/vlink')
print(run('run','--timeout','120','sh /tmp/vlink'))
s=run('run','--slot','1','--timeout','240','/tmp/vtest');print(s)
out=root/a.output;out.mkdir(exist_ok=True,parents=True)
(out/'all-voices.txt').write_text(s)
assert 'QNX VOICES played=27 faults=0' in s

assert 'TASKS started=2 joined=2 faults=0' in s
