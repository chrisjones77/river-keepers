#!/usr/bin/env python3
"""Measure guest movement-to-visible-cursor time on an idle, logged-in ICON2."""
import argparse
import json
import pathlib
import statistics
import subprocess
from cli_tools import find_tool


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--socket', default='/tmp/river-keepers-icon2.sock')
    parser.add_argument('--output', type=pathlib.Path, default=pathlib.Path('build/cursor-latency'))
    scene = parser.add_mutually_exclusive_group()
    scene.add_argument('--map', action='store_true')
    scene.add_argument('--title', action='store_true')
    scene.add_argument('--inspect', action='store_true', help='measure the pump inspection challenge')
    scene.add_argument('--room', choices=['lab','air','office','sample'], help='measure an illustrated crew station or sample route')
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    screen = (args.output / 'cursor.ppm').resolve()
    cli = [find_tool('icon-ci'), '--socket', args.socket]

    def command(*words):
        return subprocess.check_output(cli + list(words), text=True)

    def advance(seconds):
        return json.loads(command('idle', str(seconds)))['seconds']

    def move(dx, dy):
        command('icon2-mouse', '0', str(dx), str(dy))

    def cursor_visible(x, y):
        command('icon2-screenshot', '0', str(screen))
        header, size, maximum, pixels = screen.read_bytes().split(b'\n', 3)
        assert (header, size, maximum) == (b'P6', b'640 480', b'255')
        def white(px, py):
            offset = (2*py*640 + 2*px)*3
            return min(pixels[offset:offset+3]) > 145
        # Match the white stem, diagonal and dark outline at the new location.
        return (all(white(x, y+i) for i in range(1, 10))
                and all(white(x+i, y+i) for i in range(1, 7))
                and not white(x-1, y+4))

    command('icon2-type', '0', 'sh /plant/run\\r')
    try:
        advance(20)
        if not args.title:
            command('icon2-key', '0', '38')
            advance(4)
        if args.map or args.title:
            move(-110,-67)
        else:
            sx,sy={'lab':(62,142),'sample':(62,142),'air':(223,64),
                   'office':(243,142)}.get(args.room,(45,90))
            move(sx-160,sy-120)
            advance(3)
            command('icon2-key', '0', '49')
            advance(6)
            if args.inspect or args.room=='sample':
                move(44-sx,185-sy)
                advance(2)
                command('icon2-key', '0', '49')
                advance(6)
                sx,sy=44,185
            move(50-sx,53-sy)
        x, y = 50, 53
        advance(3)
        for _ in range(15):
            if cursor_visible(x, y):
                break
            advance(.02)
        else:
            raise AssertionError('cursor missing at the starting position')
        delays = []
        for i, target in enumerate([80,115,150,185,220,255,225,190,155,120,85,50]*2):
            advance(.08+(i%5)*.07)
            started = advance(.02)
            move(target-x, 0)
            for _ in range(80):
                now = advance(.02)
                if cursor_visible(target, y):
                    break
            else:
                raise RuntimeError(f'cursor did not reach {target},{y}')
            delays.append(round((now-started)*1000, 1))
            x = target
        (args.output/'latency.json').write_text(json.dumps(delays)+'\n')
        print(f'{len(delays)} moves: median {statistics.median(delays)} ms, max {max(delays)} ms')
    finally:
        command('icon2-type', '0', 'q')
        advance(3)


if __name__ == '__main__':
    main()
