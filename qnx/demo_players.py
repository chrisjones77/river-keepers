#!/usr/bin/env python3
"""Record and verify three ICON2 musicians with the emulated trackball and DAC."""
import argparse
import array
import json
import pathlib
import re
import secrets
import subprocess
import wave

from cli_tools import find_tool
from icon2.players import BOXES
from player_movie import render_movie

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--socket', default='/tmp/river-keepers-icon2.sock')
parser.add_argument('--output', type=pathlib.Path, required=True)
args = parser.parse_args()
out = args.output.resolve()
out.mkdir(parents=True, exist_ok=True)
build = pathlib.Path(__file__).resolve().parents[1] / 'build/qnx-icon2'
ci = [find_tool('icon-ci'), '--socket', args.socket]
pointer = [160, 120]
clips = []


def command(*words):
    return subprocess.check_output([*ci, *map(str, words)], text=True)


def idle(seconds):
    return json.loads(command('idle', seconds))['seconds']


def move(x, y):
    command('icon2-mouse', 0, x-pointer[0], y-pointer[1])
    pointer[:] = [x,y]


def press():
    command('icon2-key', 0, 49)


def click(x, y):
    move(x,y)
    idle(1)
    press()
    idle(2.5)


def key(k):
    command('icon2-type',0,k)
    idle(3)


def station(n):
    key('2')
    click(*[(64,70),(62,142),(223,64),(243,142)][n])
    idle(4)


def probe(actor, view):
    # Sample discriminating pixels of all six offline cels at their guest positions.
    l,t,r,b = BOXES[actor]
    w,h = r-l,b-t
    offset,stride = 0,w*h//2
    x,y = l,t+37
    if view == 'lesson' or view == 'slider':
        x = ((184 if view=='lesson' else 150)-w)//2 & ~1
        y = 66 if view=='lesson' else 61
        offset = 12*w//2
        h = 75 if view=='lesson' else 50
    elif view != 'room':
        offset = stride*6
        x,y = (276,94) if view=='plot' else (2,167)
        w,h = 44,34
        stride = w*h//2
    words = (0x3100,0xefa0,0x4cf0,0x9d30,0x4210,0xffd0,0x5af0,0x6c30,
             0x5320,0xfed0,0x38e0,0x7e50,0x2100,0xcfe0,0x6df0,0xac30)
    rgb = [bytes(17*((v>>s)&15) for s in (4,8,12)) for v in words]
    data = (build/('band'+actor)).read_bytes()
    points = []
    for yy in range(1,h-1,3):
        for xx in range(1,w-1,3):
            i = offset+(yy*w+xx)//2
            inks = [rgb[(data[i+stride*k]>>(4*(xx%2)))&15] for k in range(6)]
            if len(set(inks))>1:
                points.append((3*(2*(y+yy)*640+2*(x+xx)),inks))
    assert len(points)>20
    def match(pixels):
        hits = [0]*6
        for i,inks in points:
            observed = pixels[i:i+3]
            for k,ink in enumerate(inks):
                hits[k] += observed==ink
        return hits.index(max(hits)) if max(hits)>.90*len(points) else -1
    return match


def clip(actor, view, name, expected, trigger=None, publish=True):
    prefix = out/name
    match = probe(actor,view)
    frame = out/'frame.ppm'
    command('icon2-audio',0,'start')
    clocks,poses = [],[]
    movie = subprocess.Popen(['ffmpeg','-y','-loglevel','error','-f','rawvideo',
        '-pix_fmt','rgb24','-s','640x480','-r','15','-i','-','-c:v','libx264rgb',
        '-preset','ultrafast','-crf','0',str(prefix.with_suffix('.mkv'))],stdin=subprocess.PIPE)
    try:
        for j in range(60):
            if j==6 and trigger:trigger()
            clocks.append(idle(.05))
            command('icon2-screenshot',0,frame)
            pixels = frame.read_bytes().split(b'\n',3)[3]
            movie.stdin.write(pixels)
            poses.append(match(pixels))
    finally:
        movie.stdin.close()
        assert movie.wait()==0
    command('icon2-audio',0,'save',prefix.with_suffix('.wav'))
    with wave.open(str(prefix.with_suffix('.wav')),'rb') as audio:
        length=audio.getnframes()/audio.getframerate()
        signal=audio.readframes(audio.getnframes())
    samples = array.array('h',signal)
    if name!='tune-off':assert max(samples)-min(samples)>100
    assert abs(length - (clocks[-1]-clocks[0])*60/59)<.03
    print(name,sorted(set(poses)),round(length,3),flush=True)
    assert expected.issubset(poses),(name,poses)
    if expected=={0}:assert set(poses)=={0},(name,poses)
    if publish:clips.append(dict(name=name,duration=length,frames=len(poses)))
    (out/'clips.json').write_text(json.dumps(clips,indent=2))


receipt='/tmp/rkp'+secrets.token_hex(4)
command('icon2-type',0,'stty -edit -echo\\r')
idle(1)
command('icon2-type',0,'/plant/plant >'+receipt+'\\r')
try:
    idle(23)
    click(160,215)
    key('n')
    key('n')
    station(0)
    click(44,185)
    for x in (124,196,268):
        move(x,152)
        idle(1)
    click(160,172)
    click(160,195)
    station(1)
    clip('lab','room','01-bottle-shakers',{0,1,2,3})
    key('m')
    clip('lab','room','motion-off',{0},publish=False)
    key('m')
    click(44,185)
    click(38,120)
    clip('lab','bottle','02-off-the-path',{5},lambda:move(279,120))
    click(38,120)
    for xy in [(110,120),(110,80),(215,80),(215,120),(279,120)]:
        move(*xy)
        idle(.8)
    press()
    idle(4)
    clip('lab','lesson','03-clean-sample',{4})
    click(160,195)
    station(2)
    clip('air','room','04-concertina',{0,1,2,3})
    click(44,185)
    click(60,125)
    move(160,172)
    idle(1)
    clip('air','slider','05-too-little-air',{5},press)
    click(260,125)
    click(160,172)
    idle(3)
    clip('air','lesson','06-load-balanced',{4})
    click(160,195)
    station(1)
    click(121,185)
    click(206,125)
    click(160,172)
    click(160,195)
    station(3)
    clip('office','room','07-washboard',{0,1,2,3})
    key('t')
    clip('office','room','tune-off',{0},publish=False)
    key('t')
    station(1)
    click(198,185)
    move(80,145)
    idle(1)
    clip('office','plot','08-wrong-reading',{5},press)
    for x in (80,160,240):click(x,99)
    click(85,190)
    idle(3)
    clip('office','lesson','09-evidence-verified',{4})
    click(160,195)
    station(3)
    click(198,185)
    click(275,185)
    idle(4)
finally:
    key('q')
    command('icon2-type',0,'stty +edit +echo\\r')
    idle(1)
result=command('run','cat '+receipt)
(out/'receipt.txt').write_text(result)
assert 'ended=1 verified=1 handoff=1' in result and 'overflow=0' in result
assert 'TASKS started=2 joined=2 faults=0' in result
assert re.search(r'PLAYERS lab=63 air=63 office=63', result),result
command('run','rm '+receipt)
print(result)
print(render_movie(out,clips))
