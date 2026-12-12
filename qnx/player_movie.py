"""Assemble the verified ICON2 performance takes, keeping their own DAC tracks."""
import subprocess

from PIL import Image, ImageDraw, ImageFont


CAPTIONS = [
    ('Ribbit shakes the sample bottles', 'Watch the lift on the backbeat.'),
    ('Off the clean path', 'Ribbit drops his jaw. Pick up a fresh bottle.'),
    ('A clean sample', 'The bottle goes up for a victory shake.'),
    ('Oxy on concertina', 'The bellows open and close with the blower-house tune.'),
    ('Too little air', 'Oxy pulls a face. Compare the load with the setting.'),
    ('Load balanced', 'Oxy opens the bellows wide. Next, test the change.'),
    ('Post-Bot on washboard', 'One stamp, four strokes and an office full of paperwork.'),
    ('A misplaced reading', 'Post-Bot flashes an X. Aim at the measured flow.'),
    ('Evidence verified', 'Three readings support the handoff. Post-Bot approves.'),
]


def ffmpeg(*args):
    subprocess.run(['ffmpeg', '-y', '-loglevel', 'error', *map(str, args)], check=True)


def render_movie(directory, clips):
    metadata = [';FFMETADATA1', 'title=River Keepers | The station band',
                'artist=Wasi River Bluegrass']
    parts = []
    start = 0
    for i, (clip, (title, caption)) in enumerate(zip(clips, CAPTIONS, strict=True)):
        label = directory / f'caption-{i}.png'
        card = Image.new('RGB', (960, 98), '#081a28')
        draw = ImageDraw.Draw(card)
        draw.rectangle((0, 0, 8, 97), fill=('#93e9b9', '#efb66a', '#96dcea')[i//3])
        draw.text((25, 5), title, font=ImageFont.load_default(size=34), fill='#fff0cc')
        draw.text((26, 55), caption, font=ImageFont.load_default(size=23), fill='#d9e5e8')
        card.save(label)
        frames = round(clip['duration'] * 30)
        length = frames / 30
        # Frame capture steps the guest clock. Restore measured guest time for playback.
        scale_time = length * 15 / clip['frames']
        filters = (f'[0:v]setpts={scale_time}*(PTS-STARTPTS),fps=30,'
                   'scale=960:720:flags=neighbor,tpad=stop_mode=clone:stop_duration=0.1[v];'
                   '[v][2:v]vstack=inputs=2,setsar=1[combined]')
        audio = ('loudnorm=I=-16:TP=-1.5:LRA=8,afade=t=in:d=0.015,'
                 f'afade=t=out:st={length-.025}:d=0.025,aresample=48000')
        src = directory / clip['name']
        part = directory / f'cut-{i}.mp4'
        ffmpeg('-i', src.with_suffix('.mkv'), '-i', src.with_suffix('.wav'),
               '-loop', 1, '-framerate', 30, '-i', label, '-filter_complex', filters,
               '-map', '[combined]', '-map', '1:a:0', '-t', length, '-af', audio,
               '-c:v', 'libx264', '-crf', 16, '-preset', 'veryfast', '-pix_fmt', 'yuv420p',
               '-c:a', 'aac', '-ac', 2, '-b:a', '192k', part)
        parts.append(part.name)
        metadata.extend(('[CHAPTER]', 'TIMEBASE=1/30', f'START={start}',
                         f'END={start+frames}', f'title={title}'))
        start += frames
    cuts = directory / 'cuts.txt'
    cuts.write_text(''.join(f"file '{name}'\n" for name in parts))
    chapters = directory / 'chapters.txt'
    chapters.write_text('\n'.join(metadata)+'\n')
    target = directory / 'River-Keepers-Station-Band.mp4'
    ffmpeg('-f', 'concat', '-safe', 0, '-i', cuts, '-i', chapters,
           '-map', '0:v', '-map', '0:a', '-map_chapters', '1', '-map_metadata', '1',
           '-c:v', 'copy', '-c:a', 'aac', '-b:a', '192k', '-disposition:a:0', 'default',
           '-movflags', '+faststart', target)
    return target
