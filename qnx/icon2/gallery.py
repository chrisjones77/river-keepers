"""Build small scene banks. Greetings, readings and decisions stay live in C."""
import json
from PIL import Image, ImageDraw, ImageFont, ImageOps
from .pump_art import indexed, packed
from .players import cel, compile_players

FONT = ImageFont.load_default(size=11)
SMALL = ImageFont.load_default(size=9)


def lettering(im, xy, text, ink=1, font=FONT):
    mask = Image.new("1", im.size)
    ImageDraw.Draw(mask).text(xy, text, fill=1, font=font, stroke_width=0)
    im.paste(ink, mask=mask)


def compile_gallery(source, dest):
    rooms = {name:indexed(source/(name+'.png')) for name in
             ('lab','air','office','bench','waterworks','bandstand')}
    compile_players(rooms, dest)
    def resting_panel(panel, name, width, height, top):
        base=ImageOps.fit(rooms[name],(320,115),Image.Resampling.NEAREST,centering=(.5,.16))
        performer=cel(base,name,0)
        panel.paste(performer.crop((0,12,performer.width,12+height)),
                    (((width-performer.width)//2 & ~1),top))
    scenes = []
    records = []
    constants = []
    def begin(name):
        constants.append(f'#define G_{name} {len(scenes)}')
        scenes.append([bytearray(),len(records)])
    def tile(x,y,images,gate=0):
        if isinstance(images,Image.Image): images=[images]
        w,h=images[0].size
        assert x%2==w%2==0 and x+w<=320 and y+h<=240
        data=scenes[-1][0]
        records.append((x,y,w,h,len(data),len(images),gate))
        for im in images:
            assert im.size==(w,h)
            data.extend(packed(im))
    def crop(name,w,h,center=(.5,.5)):
        return ImageOps.fit(rooms[name],(w,h),Image.Resampling.NEAREST,centering=center)
    def border(im):
        d=ImageDraw.Draw(im);w,h=im.size
        d.rectangle((0,0,w-1,h-1),outline=4)
        d.line((0,0,w-1,0),fill=15);d.line((0,h-1,w-1,h-1),fill=6)
        return im
    def banner(name,text,y=27):
        im=crop(name,320,17)
        d=ImageDraw.Draw(im);width=min(293,int(FONT.getlength(text))+18)
        d.polygon([(0,0),(width+10,0),(width,16),(0,16)],fill=0)
        lettering(im,(7,1),text,6)
        tile(0,y,border(im))
    def portrait(name,x,y,w,h,center=(.5,.5)):
        tile(x,y,border(crop(name,w,h,center)))
    def ripple(im,x,y):
        frames=[]
        for phase in range(4):
            p=im.crop((x,y,x+24,y+14));d=ImageDraw.Draw(p)
            for j in range(3):
                k=(j*5+phase*2)%10
                d.ellipse((2+7*j,k,5+7*j,k+3),outline=13)
            frames.append(p)
        return frames
    def room(name):
        begin(name.upper())
        im=border(crop(name,320,115,(.5,.16)));tile(0,37,im)
        # Small, local motions keep the cursor and QNX music task independent.
        if name=='air':
            tile(120,125,ripple(im,120,88))
        elif name=='lab':
            tile(60,90,ripple(im,60,53))
        else:
            frames=[]
            for phase in (0,1,2,1):
                p=im.crop((138,81,168,103))
                p.paste(p.crop((3,1,27,17)),(3,1+phase));frames.append(p)
            tile(138,118,frames)
    for name in ('lab','air','office'):room(name)
    def data(name,art,title,box):
        begin(name)
        # Instrument face. Linework sits under the guest's live text and traces.
        board=Image.new("L",(320,177),0);d=ImageDraw.Draw(board)
        d.rectangle((2,0,317,176),outline=4,width=2)
        if name=='TREND':
            for x in range(24,303,22):d.line((x,42,x,161),fill=4)
            for y in range(51,162,20):d.line((20,y,302,y),fill=4)
            for y in range(163,168,3):d.line((20,y,302,y),fill=8)
        else:
            rows={'HELP':[49,97,140,171,189],'INCIDENT':[49,70,125,165],
                  'AUDIT':[49,81,100,182],'COSTS':[48]+list(range(62,194,12))}
            for j,sy in enumerate(rows[name]):
                y=sy-29
                d.line((5,y,314,y),fill=4)
                d.line((4,y+2,4,y+7),fill=6 if j==0 else 15)
        x,y,w,h=box;board.paste(border(crop(art,w,h)),(x,y-27))
        for x in (3,311):
            d.rectangle((x,172,x+4,174),fill=15)
        tile(0,27,board,20)
        banner(art,title)
    data('HELP','lab','FIELD GUIDE  /  TRACKBALL SCHOOL',(244,46,76,92))
    data('INCIDENT','bench','FIELD FILE  /  INCIDENT INVESTIGATION',(242,66,78,55))
    data('TREND','waterworks','INSTRUMENT DESK  /  LIVE TREND RECORDER',(244,45,76,22))
    data('AUDIT','office','SHIFT REGISTER  /  EVIDENCE & HANDOFF',(250,98,70,79))
    data('COSTS','office','DISPATCH  /  ACTION COSTS',(258,60,62,128))
    begin('WATER');banner('waterworks','RIVER TOUR  /  FROM SCREEN TO OUTFALL')
    portrait('waterworks',0,45,320,94)
    for name,roomname in [('SAMPLE','lab'),('REPAIR','bench'),('ADJUST','air'),
                          ('CALIBRATE','lab'),('VERIFY','lab'),('INSPECT','bench')]:
        begin('LESSON_'+name)
        im=Image.new('L',(320,82),4)
        if roomname=='bench': im.paste(crop(roomname,181,78),(2,2))
        else:resting_panel(im,'office' if name=='VERIFY' else roomname,184,75,3)
        d=ImageDraw.Draw(im)
        d.rectangle((186,3,317,78),fill=0,outline=15)
        if name in ('INSPECT','REPAIR'):
            for j in range(3):
                x=210+41*j
                d.regular_polygon((x,31,12),6,rotation=30,fill=6,outline=1)
                lettering(im,(x-3,25),str(j+1),0)
            label='THREE MOUNTS' if name=='INSPECT' else 'TIGHTEN IN ORDER'
        elif name=='SAMPLE':
            d.polygon([(234,16),(247,16),(247,28),(264,47),(260,51),(222,51),(219,47),(234,28)],fill=13,outline=1)
            d.rectangle((232,12,249,17),fill=6)
            d.rectangle((230,39,251,45),fill=3)
            label='KEEP THE SAMPLE CLEAN'
        elif name=='ADJUST':
            for x in (222,277):
                d.ellipse((x-14,16,x+14,46),fill=8,outline=6,width=2)
                lettering(im,(x-6,23),'50',1)
            lettering(im,(247,23),'+',3)
            label='ADD THE TWO PUMPS'
        elif name=='CALIBRATE':
            d.arc((209,13,290,75),190,350,fill=6,width=3)
            d.line((250,46,272,22),fill=13,width=3);d.ellipse((247,43,253,49),fill=1)
            label='CHECK THE REFERENCE'
        else:
            d.line((205,39,301,39),fill=6,width=2)
            for j in range(3):
                x=219+j*32;d.ellipse((x-4,24,x+4,32),fill=13,outline=1)
            label='COMPARE TO THE LIMIT'
        lettering(im,(194,58),label,1,SMALL)
        tile(0,63,border(im))

    for name,roomname in [('REWARD','bandstand'),('REVIEW','office')]:
        begin(name)
        im=crop(roomname,320,93,(.5,.05))
        im.paste(border(crop(roomname,192,93)),(64,0))
        tile(0,42,border(im))
    for hard in (False,True):
        begin('SAMPLE_HARD' if hard else 'SAMPLE')
        # Tray, inset glassware and leaf crumbs surround a recessed clean lane.
        # Keep the frog's large portrait out of the draggable route.
        im=Image.new('L',(320,108),4);d=ImageDraw.Draw(im)
        for yy in range(2,106,8):
            d.line((1,yy,318,yy),fill=8)
            for xx in range(5+yy%7,317,17):d.point((xx,yy+2),fill=12)
        im.paste(border(rooms['lab'].crop((0,82,84,143)).resize((78,34),Image.Resampling.NEAREST)),(4,3))
        im.paste(border(rooms['lab'].crop((237,23,318,149)).resize((40,43),Image.Resampling.NEAREST)),(275,3))
        for xx,yy in ((23,93),(70,83),(147,76),(181,95),(246,87)):
            d.polygon([(xx,yy),(xx+4,yy-3),(xx+9,yy),(xx+6,yy+4),(xx+1,yy+3)],fill=14,outline=0)
            d.line((xx+2,yy,xx+5,yy-1),fill=6)
        border(im)
        # The walkable rectangles match sample_lane() in src/challenges.h.
        r=9 if hard else 15
        coords=[(38,120,110,120),(110,80,110,120),(110,80,215,80),
                (215,80,215,120),(215,120,279,120)]
        for width,col in ((r+3,0),(r+2,15),(r+1,13),(r,0)):
            for x,y,xx,yy in coords:d.rectangle((x-width,y-width-58,xx+width,yy+width-58),fill=col)
        for x in (126,159,192):d.line((x-2,19,x+2,22,x-2,25),fill=13,width=2)
        jar=(271,52,287,75);d.rounded_rectangle(jar,radius=3,fill=4,outline=1,width=2)
        d.rectangle((274,48,284,53),fill=6,outline=0);d.line((274,69,284,69),fill=3,width=2)
        tile(0,58,im)
        p=im.crop((26,50,50,74));d=ImageDraw.Draw(p)
        d.rounded_rectangle((6,6,18,20),radius=2,fill=13,outline=0,width=2)
        d.rectangle((8,2,15,7),fill=6,outline=0);d.line((9,15,15,15),fill=7,width=2)
        tile(26,108,p,1)
        face=rooms['lab'].crop((102,17,195,97)).resize((52,35),Image.Resampling.NEAREST)
        tile(2,167,border(face))
    begin('REPAIR')
    im=border(crop('bench',320,129));d=ImageDraw.Draw(im)
    im.paste(border(crop('bench',56,64,(.18,.22))),(3,2))
    d.polygon([(63,76),(74,38),(148,10),(174,10),(248,39),(252,76)],fill=4,outline=15,width=2)
    d.line((76,71,86,45,151,20,171,20,232,46,239,70,76,71),fill=8,width=2)
    d.line((105,55,146,38,175,38,217,55),fill=15,width=2)
    for x in (78,238):d.ellipse((x-2,65,x+2,69),fill=6)
    def bolt(d,x,y,ink):
        pts=[(x-10,y),(x-5,y-9),(x+5,y-9),(x+10,y),(x+5,y+9),(x-5,y+9)]
        d.polygon(pts,fill=ink,outline=0,width=2)
        d.line((x-7,y-3,x-4,y-7,x+4,y-7),fill=1)
    bolts=((90,111),(160,83),(230,111))
    for i,(x,y) in enumerate(bolts,1):
        bolt(d,x,y-57,6);lettering(im,(x-3,y-63),str(i),0,SMALL)
    tile(0,57,im)
    for i,(x,y) in enumerate(bolts):
        p=im.crop((x-12,y-57-12,x+12,y-57+12));d=ImageDraw.Draw(p)
        bolt(d,12,12,3);d.line((7,12,10,15,17,8),fill=0,width=2)
        tile(x-12,y-12,p,2+i)
    p=im.crop((24,70,56,102));d=ImageDraw.Draw(p)
    d.ellipse((1,1,30,30),fill=0,outline=6,width=2)
    d.line((8,24,21,10),fill=1,width=4);d.arc((15,4,26,15),20,270,fill=1,width=3)
    tile(24,127,p,1)
    for name,art in [('ADJUST','air'),('CALIBRATE','lab')]:
        begin(name)
        im=Image.new('L',(320,55),4)
        resting_panel(im,art,150,50,2)
        d=ImageDraw.Draw(im);d.rounded_rectangle((154,3,316,51),radius=5,outline=15,fill=0)
        lettering(im,(162,11),'BLOWER CAPACITY' if name=='ADJUST' else 'REFERENCE / PANEL',1)
        tile(0,59,border(im))
        strip=Image.new('L',(320,44),0);d=ImageDraw.Draw(strip)
        d.rounded_rectangle((32,1,288,42),radius=9,fill=4,outline=15,width=2)
        d.rectangle((58,10,262,14),fill=0,outline=1)
        for v in range(0,101,10):
            x=60+v*2;d.line((x,16,x,21 if v%20==0 else 18),fill=6)
            if v%20==0:lettering(strip,(x-6,23),str(v),1,SMALL)
        tile(0,113,strip)
        knob=Image.new('L',(8,19),0);d=ImageDraw.Draw(knob)
        d.polygon([(0,2),(3,0),(7,2),(7,12),(4,18),(0,12)],fill=6,outline=0)
        d.line((2,3,2,10),fill=1)
        tile(0,116,knob,12)
    begin('VERIFY')
    im=Image.new('L',(320,120),0);d=ImageDraw.Draw(im)
    im.paste(crop('lab',44,120),(276,0))
    d.rectangle((2,0,273,118),outline=15);d.rectangle((40,9,271,115),outline=1)
    for n in range(0,101,10):
        y=115-n
        d.line((42,y,269,y),fill=8 if n%20 else 4)
        if n%20==0:lettering(im,(6,y-8),str(n),1,SMALL)
    for x in (80,160,240):d.line((x,10,x,115),fill=15)
    tile(0,57,im)
    rule=Image.new('L',(228,1),6);tile(42,0,rule,5)
    for i,x in enumerate((80,160,240)):
        pin=Image.new('L',(8,7),0);ImageDraw.Draw(pin).ellipse((1,0,7,6),fill=3,outline=1)
        tile(x-4,0,pin,6+i)
        cue=Image.new('L',(10,6),0);ImageDraw.Draw(cue).polygon([(0,0),(8,0),(4,5)],fill=6)
        tile(x-4,60,cue,9+i)
    header=['/* Generated packed artwork atlas index. */',*constants,
            f'#define G_COUNT {len(scenes)}',f'#define G_MAX_BYTES {max(len(s[0]) for s in scenes)}']
    names=[]
    for i,(data,first) in enumerate(scenes):
        assert len(data)<32768,(i,len(data))
        name=f'view{i:02}';(dest/name).write_bytes(data);names.append(name)
    header+=['static char *gallery_file[]={'+','.join('"/plant/'+n+'"' for n in names)+'};',
             'static unsigned gallery_size[]={'+','.join(str(len(s[0])) for s in scenes)+'};',
             'static int gallery_first[]={'+','.join(str(s[1]) for s in scenes)+','+str(len(records))+'};',
             'static int gallery_rect[][7]={'+','.join('{'+','.join(map(str,r))+'}' for r in records)+'};']
    (dest/'gallery_index.h').write_text('\n'.join(header)+'\n')
    # The guest test samples the same first rectangle from the live framebuffer.
    manifest = {line.split()[1][2:]: [names[i],*records[scenes[i][1]][:4]]
                for i,line in enumerate(constants)}
    (dest/'gallery.json').write_text(json.dumps(manifest))
    (dest/'gallery_files').write_text('\n'.join(names)+'\n')
