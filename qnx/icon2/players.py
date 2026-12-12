"""Draw the crew's indexed stage cels from their illustrated room portraits."""
from PIL import Image, ImageDraw, ImageOps
from .pump_art import packed

# Coordinates in the 320 x 115 station panorama.
BOXES = {'lab': (50, 5, 198, 113), 'air': (112, 4, 230, 102),
         'office': (88, 5, 224, 113)}
FACES = {'lab': (103, 9, 196, 98), 'air': (134, 8, 204, 75),
         'office': (128, 5, 223, 92)}


def lift(frame, box, dx, dy):
    """Move a rounded piece of the actual illustration, leaving its edges anchored."""
    piece = frame.crop(box)
    mask = Image.new('1', piece.size)
    ImageDraw.Draw(mask).ellipse((0, 0, piece.width-1, piece.height-1), fill=1)
    frame.paste(piece, (box[0]+dx, box[1]+dy), mask)


def stroke(draw, points, ink, width=2):
    draw.line(points, fill=0, width=width+2)
    draw.line(points, fill=ink, width=width)


def cel(base, name, pose):
    im = base.copy()
    # Downbeat, lift, backbeat, release, celebration, double take.
    dx = (0, 1, -1, 0, -2, 3)[pose]
    dy = (0, -3, 2, -1, -5, 3)[pose]
    lift(im, FACES[name], dx, dy)
    d = ImageDraw.Draw(im)
    if name == 'lab':
        shake = (0, -5, 2, -3, -9, 4)[pose]
        lift(im, (52, 27, 103, 106), -dx, shake)
        # Glass clinks and airborne droplets follow the lifted bottle.
        if pose in (1, 3, 4):
            for x,y in ((60,24),(71,17),(93,19)):
                stroke(d, [(x,y),(x-3,y-4)],13)
        if pose==5:
            d.ellipse((155,60,178,79),fill=0,outline=6,width=2)
            stroke(d,[(126,32),(144,25)],0,3)
        elif pose==4:
            stroke(d,[(128,37),(136,31),(144,36)],0,3)
    elif name=='air':
        # Pleated bellows between brass endplates. The hands travel with them.
        gap=(7,13,5,11,17,3)[pose]
        left,right=164-gap,180+gap
        y=67+dy
        d.rectangle((left,y,right,y+19),fill=8,outline=0,width=2)
        for x in range(left+3,right-2,4):
            d.line((x,y+2,x+2,y+7,x,y+16),fill=14,width=2)
        for x in (left-7,right-1):
            d.rounded_rectangle((x,y-3,x+8,y+21),2,fill=6,outline=0,width=2)
            for yy in (y+3,y+10):d.ellipse((x+3,yy,x+5,yy+2),fill=1)
            d.ellipse((x-4,y+12,x+3,y+19),fill=13,outline=0)
        if pose in (4,5):
            if pose==5:d.ellipse((158,45,170,59),fill=0,outline=13)
            else:stroke(d,[(155,39),(162,34),(169,38)],0,2)
    else:
        # Ribbed tin and the articulated stamp hammer.
        d.polygon([(147,77),(190,72),(195,102),(152,108)],fill=14,outline=0,width=3)
        for y in range(79,101,4):
            stroke(d,[(153,y+3),(187,y-2)],13,2)
        hammer=(0,-6,2,-3,-13,5)[pose]
        stroke(d,[(113,101),(128,90+hammer),(145,88+hammer)],1,5)
        d.rounded_rectangle((137,83+hammer,150,91+hammer),2,fill=6,outline=0,width=2)
        stroke(d,[(147,87+hammer),(156,93+hammer)],14,4)
        stroke(d,[(151,96+hammer),(161,90+hammer)],1,4)
        if pose in (4,5):
            d.polygon([(154,43),(201,52),(198,64),(151,55)],fill=0)
            for x,y in ((159,47),(182,52)):
                if pose==5:
                    d.line((x,y,x+6,y+6),fill=6,width=2)
                    d.line((x+5,y,x,y+6),fill=6,width=2)
                else:d.line((x,y+5,x+3,y,x+8,y+4),fill=3,width=2)
    return im.crop(BOXES[name])


def compile_players(rooms, dest):
    definitions=[]
    for name in BOXES:
        base=ImageOps.fit(rooms[name],(320,115),Image.Resampling.NEAREST,centering=(.5,.16))
        frames=[cel(base,name,p) for p in range(6)]
        x,y,right,bottom=BOXES[name]
        w,h=right-x,bottom-y
        small=[]
        for p,f in enumerate(frames):
            portrait=ImageOps.fit(f,(44,34),Image.Resampling.NEAREST)
            d=ImageDraw.Draw(portrait)
            d.rectangle((0,0,43,33),outline=(3 if p==4 else 6 if p==5 else 15))
            if p>=4:
                d.rectangle((32,0,43,11),fill=0)
                if p==4:d.line((33,6,36,9,42,2),fill=3,width=2)
                else:d.text((35,-2),'!',fill=6)
            small.append(portrait)
        data=b''.join(packed(f) for f in frames+small)
        assert 3*w*h//2 <= 32300 and len(data)-3*w*h//2 <= 32352
        (dest/('band'+name)).write_bytes(data)
        definitions.append((x,y+37,w,h,6*w*h//2,len(data)))
    header='static unsigned player_layout[][6]={'+','.join('{'+','.join(str(v)+'U' for v in r)+'}' for r in definitions)+'};\n'
    (dest/'player_layout.h').write_text(header)
