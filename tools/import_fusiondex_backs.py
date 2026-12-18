"""Convert the four owner-supplied rear drawings to Patina's indexed battle graphics.

Use the installed front palettes, retain all opaque source pixels (including
black), and restore a little interior color to the large black shadow areas.
Needs Pillow. No synthesized poses or palette changes.
"""
from pathlib import Path
from collections import deque
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
GRAPHICS = ROOT / 'engine/graphics/pokemon'
SOURCES = ROOT / 'assets/Fusiondex'
PREVIEW = ROOT / 'assets/previews/fusiondex-backs.png'
FORMS = [
    ('Papileon', '12.133', 'papileon', 'butterfree'),
    ('Mega Papileon', '12.197', 'papileon/mega', 'butterfree'),
    ('Familieon', '133.133l', 'familieon', 'familieon'),
    ('Mega Familieon', '133.133i', 'familieon/mega', 'familieon/mega'),
]
# The rear artwork is significantly darkened compared with the fronts. Use the
# corresponding color families instead of blindly mapping dark RGB to black.
COLORS = {
    '12.133': {(0,0,0):15,(161,161,177):13,(7,7,47):1,(20,20,20):15,(255,255,255):14},
    '12.197': {(0,0,0):15,(183,183,200):14,(11,11,52):1,(5,0,1):15},
    '133.133l': {(0,0,0):1,(189,164,73):9,(99,33,82):13,(255,255,255):8,
        (0,27,35):3,(96,96,96):2,(23,19,0):1,(238,228,228):8,
        (64,42,0):11,(99,0,27):15,(136,87,136):14,(163,132,0):10,
        (102,80,80):11,(31,23,0):1,(57,130,156):5,(123,103,0):10},
    '133.133i': {(0,0,0):1,(206,189,115):4,(95,38,0):7,(0,27,35):12,
        (99,0,27):6,(41,123,131):10,(124,108,0):8,(136,87,136):14},
}
# Translate by semantic role rather than sharing index numbers across the
# different Butterfree palettes. Each original front palette remains untouched.
PAPILEON_GBA = {15:2, 14:1, 13:12, 12:4, 1:7, 2:6, 3:5, 4:4, 5:5, 6:14}

def palette(path):
    lines = path.read_text().splitlines()
    assert lines[:3] == ['JASC-PAL', '0100', '16'], path
    return [tuple(map(int, x.split())) for x in lines[3:19]]

def flat(pal):
    return [v for c in pal for v in c]

def shadow_index(id, x, y, distance):
    """Select interior shadow on the supplied native crop, preserving edges."""
    if distance < 2:
        return None
    if id == '12.133':
        # Head, antenna roots, body and feet; wing linework stays black.
        if ((20 <= x <= 40 and 8 <= y <= 33)
                or (9 <= x <= 37 and 33 <= y <= 47)):
            return 2 if distance == 2 else 3
    elif id == '12.197':
        # Rear-facing head and body, then the curved abdomen. Wing on left.
        if (24 <= x and y < 57) or (y >= 51 and 14 <= x <= 34):
            return 2 if distance == 2 else 3
    elif id == '133.133l':
        if y < 30 and x >= 25:
            return 3 if distance == 2 else 4
        if 23 <= y <= 42 and 7 <= x <= 36:
            return 2 if distance == 2 else 3
        if y >= 40 and x <= 28:
            return 11
    elif id == '133.133i':
        if y < 22 and x >= 46:
            return 2 if distance == 2 else 12
        if x >= 39 and 18 <= y < 38:
            return 2 if distance == 2 else 3
        if 15 <= x <= 55 and 37 <= y <= 69:
            return 12 if distance == 2 else 10
        if y >= 49 and x >= 55:
            return 7 if distance == 2 else 5
        if y >= 67 and 22 <= x <= 54:
            return 7
    return None

def native_indices(id):
    source = Image.open(SOURCES / f'{id}back.png').convert('RGBA')
    assert source.size == (288, 288)
    source = source.resize((96, 96), Image.Resampling.NEAREST)
    source = source.crop(source.getbbox())
    w,h = source.size
    black = {(x,y) for y in range(h) for x in range(w)
             if source.getpixel((x,y))[:3] == (0,0,0) and source.getpixel((x,y))[3] >= 128}
    # Distance from non-black/transparent pixels: keep one pixel of linework.
    distances = {}
    queue = deque()
    for x,y in black:
        if any((x+dx,y+dy) not in black for dx,dy in ((1,0),(-1,0),(0,1),(0,-1))):
            distances[x,y] = 1
            queue.append((x,y))
    while queue:
        x,y = queue.popleft()
        for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
            q=(x+dx,y+dy)
            if q in black and q not in distances:
                distances[q] = distances[x,y]+1
                queue.append(q)
    result = Image.new('P', source.size)
    data=[]
    for y in range(h):
        for x in range(w):
            r,g,b,a = source.getpixel((x,y))
            if a < 128:
                data.append(0)
            else:
                idx = COLORS[id][r,g,b]
                if (x,y) in black:
                    idx = shadow_index(id,x,y,distances[x,y]) or idx
                data.append(idx)
    result.putdata(data)
    return result

def convert(id, colors, gba=False):
    native = native_indices(id)
    if gba:
        native.putdata([PAPILEON_GBA[i] if i else 0 for i in native.getdata()])
    ratio = min(1, 62/native.width, 62/native.height)
    tile = native.resize((round(native.width*ratio), round(native.height*ratio)), Image.Resampling.NEAREST)
    frame = Image.new('P',(64,64),0)
    frame.putpalette(flat(colors))
    frame.paste(tile,((64-tile.width)//2, (64-tile.height)//2))
    return frame

def render(frame, pal):
    frame = frame.copy()
    frame.putpalette(flat(pal))
    frame.info['transparency'] = 0
    return frame.convert('RGBA').resize((192,192),Image.Resampling.NEAREST)

def main():
    sheet = Image.new('RGB',(865,1014),'#e5ebe7')
    draw=ImageDraw.Draw(sheet)
    font=ImageFont.load_default(size=18)
    small=ImageFont.load_default(size=14)
    draw.text((16,10),'Patina - supplied rear battle artwork (normal / shiny)',font=ImageFont.load_default(size=22),fill='#263333')
    for row,(label,id,folder,parent) in enumerate(FORMS):
        out=GRAPHICS/folder
        p=GRAPHICS/parent
        for suffix in ('','_gba') if parent=='butterfree' else ('',):
            normal=palette(p/f'normal{suffix}.pal')
            shiny=palette(p/f'shiny{suffix}.pal')
            frame=convert(id,normal, bool(suffix))
            path=out/f'back{suffix}.png'
            frame.save(path,bits=4,transparency=0,optimize=True)
            check=Image.open(path)
            assert check.mode=='P' and check.size==(64,64) and check.info['transparency']==0
            assert max(check.getdata())<=15 and check.getpalette()[:48]==flat(normal)
            bbox=check.getbbox()
            print(id,suffix or 'DS',bbox, f'coords={((bbox[2]-bbox[0]+7)//8)*8},{((bbox[3]-bbox[1]+7)//8)*8}', f'yoffset={64-bbox[3]}')
            if suffix:
                continue
            y=45+row*240
            draw.rounded_rectangle((10,y,855,y+230),radius=8,fill='white')
            draw.text((20,y+5),f'{label}  /  {id}back',font=font,fill='#263333')
            front=Image.open(out/'anim_front.png').crop((0,0,64,64))
            for j,(kind,sprite,pal) in enumerate((('Normal front',front,normal),('Normal back',frame,normal),('Shiny front',front,shiny),('Shiny back',frame,shiny))):
                pic=render(sprite,pal)
                x=20+j*208
                sheet.paste(pic,(x,y+26),pic)
                draw.text((x+96,y+214),kind,font=small,anchor='mt',fill='#263333')
    PREVIEW.parent.mkdir(parents=True,exist_ok=True)
    sheet.save(PREVIEW)

if __name__=='__main__':
    main()
