#!/usr/bin/env python3
from cli_tools import find_tool
"""Play real QNX guest challenges with trackball movement and ACTION clicks.
No in-game state injection. Requires a logged-in workstation, slot 1.
"""
import subprocess,pathlib,argparse,json,re
root=pathlib.Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('--socket',default='/tmp/river-keepers.sock');p.add_argument('--grade',type=int,default=0);p.add_argument('--scenario',type=int,default=0);p.add_argument('--rapid',action='store_true');p.add_argument('--output',default='build/qnx-rtos/evidence');a=p.parse_args()
out=root/a.output;out.mkdir(exist_ok=True,parents=True)
ci=[find_tool('icon-ci'),'--socket',a.socket]
def cmd(*s):return subprocess.check_output(ci+list(s),text=True)
def idle(t=1):cmd('idle',str(t))
def key(s):cmd('type','1',s);idle(2.5)
x,y=160,120
log=[]
def move(nx,ny,delay=2.5):
 global x,y
 cmd('mouse','1',str(nx-x),str(ny-y));x,y=nx,ny;idle(delay)
def click(nx,ny):move(nx,ny);cmd('click','1');idle(2.5)
def shot(name):cmd('screenshot','1',str(out/(f'g{a.grade}-s{a.scenario}-{name}.ppm')))
def station(n,tool):
 key('2');click(45+n*76,90);shot('station'+str(n));click(44+tool*77,185)
def lesson():click(160,195)
cmd('type','1','sh /plant/run\\r');idle(7)
if a.grade:click(270,215)
click(160,215)
for i in range(a.scenario):key('n')
print('Testing grade',a.grade,'scenario',a.scenario,flush=True)
station(0,0)
# Deliberate early guess must fail without granting an inspection.
click(160,103)
for xx in (80,160,240):move(xx,103,0.15 if a.rapid else 2.5)
shot('inspect')
click(160,103 if a.scenario==0 else 172);lesson()
print('inspection completed',flush=True)
station(1,0)
# A direct crossing must reject the contaminated sample, then retry cleanly.
click(38,120);move(279,120)
click(38,120)
for pt in [(110,120),(110,80),(215,80),(215,120),(279,120)]:move(*pt,delay=0.15 if a.rapid else 2.5)
shot('sample');click(279,120);lesson()
print('sample completed',flush=True)
if a.scenario==0:
 station(0,1);click(40,143)
 for pt in [(90,111),(160,83),(230,111)]:click(*pt)
 lesson()
else:
 station(2,0);click(60,125);click(160,172) # deliberately insufficient capacity
 click(260,125);shot('capacity');click(160,172);lesson()
if a.scenario==2:
 station(1,1);click(206,125);shot('calibration');click(160,172);lesson()
print('repair/adjust completed',flush=True)
station(1,2)
flow=[49,85,73][a.scenario]
for xx in (80,160,240):click(xx,172-flow)
shot('verify');click(85,190);lesson()
station(3,2) # document
click(275,185) # finish
shot('reward')
key('q');idle(2)
receipt=cmd('screen','1');receipt='TASKS '+receipt.rsplit('TASKS ',1)[-1];(out/f'g{a.grade}-s{a.scenario}{"-rapid" if a.rapid else ""}-receipt.txt').write_text(receipt)
print(receipt,flush=True)
assert 'TASKS started=2 joined=2 faults=0' in receipt,'task lifecycle failed'
assert 'overflow=0' in receipt,'input overflow'
assert 'ended=1 verified=1 handoff=1' in receipt,'mission did not finish verified'
assert 'faults=0' in receipt,'speech fault'
assert f'grade={"6-8" if a.grade else "4-5"}' in receipt
assert 'pending=-1' in receipt
assert re.search(r'retries=[1-9]',receipt),'negative cases were not exercised'
print('PASS native QNX mission and retry gates',flush=True)
