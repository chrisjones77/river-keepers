#!/usr/bin/env python3
from cli_tools import find_tool
"""Install the native payload into the running TASK COPY of the QNX disk.
Uses a fresh scratch floppy. Does not touch the original host disk image.
"""
import argparse,pathlib,subprocess
root=pathlib.Path(__file__).resolve().parents[1];build=root/'build/qnx'
p=argparse.ArgumentParser();p.add_argument('--socket');p.add_argument('--target',choices=('icon1','icon2'),default='icon1');a=p.parse_args()
a.socket=a.socket or ('/tmp/river-keepers.sock' if a.target=='icon1' else '/tmp/river-keepers-icon2.sock')
if a.target=='icon2':build=root/'build/qnx-icon2'
ci=[find_tool('icon-ci'),'--socket',a.socket]
def run(*args):
 s=subprocess.check_output(ci+list(args),text=True);print(s,end='');return s
run('run','--timeout','20','mkdir /plant')
if a.target=='icon2':
 run('floppy-new')
 for name in (build/'gallery_files').read_text().splitlines():
  run('put','fd',str(build/name),'/'+name)
  run('run','--timeout','30','copy 2:/'+name+' /plant/'+name)
run('floppy-new')
run('put','fd',str(root/'qnx/run'),'/run','--text')
run('put','fd',str(build/'voices'),'/voices')
run('put','fd',str(build/'songs'),'/songs')
if a.target=='icon2':
 for name in ('pumpart','titleart','mapart','bandlab','bandair','bandoffice'):
  run('put','fd',str(build/name),'/'+name)
  run('run','--timeout','30','copy 2:/'+name+' /plant/'+name)
 run('put','fd',str(build/'pumpband'),'/pumpband')
 run('run','--timeout','30','copy 2:/pumpband /plant/pumpband')
run('run','--timeout','20','copy /tmp/plant /plant/plant')
run('run','--timeout','20','copy 2:/voices /plant/voices')
run('run','--timeout','20','copy 2:/songs /plant/songs')
run('run','--timeout','20','copy 2:/run /plant/run')
run('run','--timeout','20','copy /plant/plant 2:/plant')
run('get','fd','/plant',str(build/'plant'))
print('On a logged-in workstation: sh /plant/run')
