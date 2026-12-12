"""Compile a native low-nibble-first backdrop and small opaque animation cels."""
from PIL import Image, ImageDraw


def indexed(source):
    rgb = Image.open(source).convert("RGB")
    # The 16 hardware registers in video2.h are encoded as BGR0.
    words = [0x3100,0xefa0,0x4cf0,0x9d30,0x4210,0xffd0,0x5af0,0x6c30,
             0x5320,0xfed0,0x38e0,0x7e50,0x2100,0xcfe0,0x6df0,0xac30]
    colors = {tuple(17*((w >> shift)&15) for shift in (4,8,12)): i
              for i,w in enumerate(words)}
    image = Image.new("L", rgb.size)
    image.putdata([colors[p] for p in rgb.getdata()])
    return image


def packed(frame):
    p = frame.tobytes()
    return bytes(a | b<<4 for a,b in zip(p[::2],p[1::2]))


def compile_art(source, output):
    image = indexed(source)
    # Replace the illustration's cursor and offset washer with a clean mount.
    image.paste(image.crop((91,182,151,217)), (167,182))
    def project(frame):
        return frame.crop((0,46,320,214)).resize((320,144),Image.Resampling.NEAREST)
    base = project(image)
    data = bytearray(packed(base))
    definitions = []
    def sequence(name, box, edits):
        x,y,w,h = box
        assert x%2 == w%2 == 0
        definitions.append(f'#define ART_{name} {len(data)}\n')
        for frame in edits:
            data.extend(packed(project(frame).crop((x,y,x+w,y+h))))
    wheel = image.crop((125,95,181,151))
    mask = Image.new("L",wheel.size)
    ImageDraw.Draw(mask).ellipse((2,2,53,53),fill=255)
    frames = []
    for angle in (0,15,30,45):
        f = image.copy()
        f.paste(wheel.rotate(angle,resample=Image.Resampling.NEAREST),(125,95),mask)
        frames.append(f)
    sequence('WHEEL',(124,40,60,52),frames)
    frames = []
    for shift in (0,1,2,1):
        f = image.copy()
        f.paste(image.crop((52,89,77,100)),(52,89-shift))
        frames.append(f)
    sequence('BROW',(50,33,30,17),frames)
    frames = []
    for shift in (0,-2,0,2):
        f = image.copy()
        f.paste(image.crop((180,191,217,209)),(180+shift,191))
        # Visible even when animation is turned off.
        draw = ImageDraw.Draw(f)
        draw.line([(179,193),(176,196),(178,200)],fill=6)
        draw.line([(218,193),(221,196),(219,200)],fill=6)
        frames.append(f)
    sequence('BOLT',(174,121,50,20),frames)
    assert len(data)<65536
    (output/'pumpart').write_bytes(data)
    (output/'pump_layout.h').write_text(''.join(definitions)+f'#define ART_BYTES {len(data)}\n')

    # Title keeps the original control strip. Cache four picking-hand poses.
    title = indexed(source.with_name('title.png')).crop((0,0,320,206)).resize((320,192),Image.Resampling.NEAREST)
    data = bytearray(packed(title))
    definitions = [f'#define TITLE_PICK {len(data)}']
    for shift in (0,1,3,1):
        hand = title.crop((164,114,198,138))
        hand.paste(hand.crop((4,3,28,17)),(4,3+shift))
        data.extend(packed(hand))
    definitions.append(f'#define TITLE_BYTES {len(data)}')
    assert len(data)<=32767
    (output/'titleart').write_bytes(data)

    # Lift the painted cursor from the path. The live pointer belongs to QNX.
    site = indexed(source.with_name('map.png'))
    site.paste(site.crop((86,97,100,110)),(104,96))
    site = site.resize((320,182),Image.Resampling.NEAREST)
    data = bytearray(packed(site))
    definitions.append(f'#define MAP_FOAM {len(data)}')
    for phase in range(4):
        foam = site.crop((170,45,212,61))
        draw = ImageDraw.Draw(foam)
        for x,y in ((8,9),(19,12),(33,6)):
            top = (y-phase*2)%13
            draw.ellipse((x,top,x+3,top+2),outline=13)
        data.extend(packed(foam))
    definitions.append(f'#define MAP_BYTES {len(data)}')
    (output/'mapart').write_bytes(data)
    with (output/'pump_layout.h').open('a') as layout:
        layout.write('\n'.join(definitions)+'\n')

    # Precompute cursor ink and transparency for both nibble alignments and
    # the clipped left edge. The guest blends six packed bytes per scanline.
    masks, inks = [], []
    for origin in range(3):
        for y in range(-1,13):
            row = []
            for x in range(-origin,12-origin):
                ink = -1
                if -1<=x<=8 and -1<=y<=11:
                    if x==-1 or (x>=0 and abs(y-x)==1):
                        ink=0
                    if y>=0 and ((x==0 and y<=10) or (x==y and x<=7) or
                                 (y==7 and 3<=x<=7) or (y==10-x and 0<=x<=3)):
                        ink=1
                row.append(ink)
            for lo,hi in zip(row[::2],row[1::2]):
                masks.append((15 if lo<0 else 0)|(240 if hi<0 else 0))
                inks.append(max(0,lo)|(max(0,hi)<<4))
    with (output/'pump_layout.h').open('a') as layout:
        for label, values in [('mask',masks),('ink',inks)]:
            layout.write('static unsigned char pointer_'+label+'[]={' +
                         ','.join(map(str,values))+'};\n')
