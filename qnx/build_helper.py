#!/usr/bin/env python3
from cli_tools import find_tool
"""Build a native test entry point against the current generated game objects."""
import argparse,pathlib,json,subprocess
root=pathlib.Path(__file__).resolve().parents[1];b=root/'build/qnx'
p=argparse.ArgumentParser();p.add_argument('source');p.add_argument('--name',default='rtest');p.add_argument('--socket',default='/tmp/river-keepers.sock');a=p.parse_args()
ci=[find_tool('icon-ci'),'--socket',a.socket]
def run(*args):
 s=subprocess.check_output(ci+list(args),text=True);print(s,flush=True)
 if any(x in s for x in ['Error','error','unresolved','multiply defined','Fatal','unknown','Unable to open','This should not happen','unable','No memory','not found']):raise SystemExit('Native helper build failed')
 return s
run('run','cd /tmp')
units=json.loads((b/'units.json').read_text());assert 'main(' in (b/units[-1]).read_text() or 'main (' in (b/units[-1]).read_text()
run('put','fd',str(pathlib.Path(a.source).resolve()),'/'+a.name+'.c','--text','--replace')
run('run','copy 2:/'+a.name+'.c /tmp/'+a.name+'.c')
run('run','--timeout','120','cc /tmp/'+a.name+'.c -core')
script='cc '+' '.join('/tmp/'+n.replace('.c','.o') for n in units[:-1])+' /tmp/hw.o /tmp/'+a.name+'.o s=4096 c=/tmp/'+a.name+'\n'
(b/'hlink').write_text(script);run('put','fd',str(b/'hlink'),'/hlink','--text','--replace')
run('run','copy 2:/hlink /tmp/hlink');s=run('run','--timeout','120','sh /tmp/hlink');assert 'Total size is' in s
