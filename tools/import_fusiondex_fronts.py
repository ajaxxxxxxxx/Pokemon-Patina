"""Patina's selected FusionDex front sprites: 64x64, 4bpp, two identical frames.
Source PNGs and existing species palettes must be present in the repository.
Requires Pillow. Outputs indexed PNGs, custom Familieon palettes, and preview.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
from collections import Counter
import math

ROOT = Path(__file__).resolve().parents[1]
GRAPHICS = ROOT / 'engine/graphics/pokemon'
SOURCES = ROOT / 'assets/Fusiondex'
PREVIEW = ROOT / 'assets/previews/fusiondex-fronts.png'
FORMS = [
    ('Papileon', '12.133', 'papileon', 'butterfree'),
    ('Mega Papileon', '12.197', 'papileon/mega', 'butterfree'),
    ('Familieon', '133.133l', 'familieon', None),
    ('Mega Familieon', '133.133i', 'familieon/mega', None),
    ('Mega Jolteon', '135.135a', 'jolteon/mega', 'jolteon'),
    ('Togecidic', '213.176', 'togecidic', 'togetic'),
    ('Togechymic', '176.213', 'togechymic', 'togekiss'),
    ('Mega Umbreon', '197.197a', 'umbreon/mega', 'umbreon'),
    ('Mega Glaceon', '272.272', 'glaceon/mega', 'glaceon'),
]
# Explicitly preserve shared outline, body, accent and highlight families.
# Index zero is never used for an opaque pixel.
CUSTOM = {
    '133.133l': [
        (32,32,32),(56,56,80),(64,88,104),(80,96,152),
        (80,152,216),(88,192,232),(152,216,240),(248,248,248),
        (248,224,136),(184,160,88),(144,96,48),(208,176,112),
        (120,72,120),(176,120,176),(248,144,176),
    ],
    '133.133i': [
        (8,8,8),(48,48,64),(88,80,88),(248,232,160),
        (248,160,104),(240,112,72),(152,80,40),(248,216,0),
        (144,120,0),(88,192,232),(144,224,232),(56,136,152),
        (48,152,112),(248,136,168),(232,184,232),
    ],
}
SHINY = {
    '133.133l': [
        (32,32,40),(64,64,88),(80,80,112),(104,80,152),
        (144,128,216),(168,168,240),(200,208,248),(248,248,248),
        (248,232,168),(192,168,104),(112,88,88),(184,160,144),
        (112,88,112),(176,144,192),(248,176,208),
    ],
    '133.133i': [
        (8,8,16),(48,48,72),(88,80,104),(248,232,184),
        (248,144,152),(232,88,128),(144,64,88),(248,208,80),
        (144,112,32),(144,152,240),(192,208,248),(96,112,176),
        (72,176,144),(248,168,208),(232,208,248),
    ],
}
PAPILEON = {
(232,232,248):14,(184,184,224):13,(64,64,88):1,(0,0,0):15,(16,16,16):15,
(49,49,82):1,(152,152,176):12,(88,72,112):2,(115,98,172):3,(112,96,168):3,
(216,48,48):8,(82,123,197):5,(128,128,184):4,(48,48,80):1,(131,131,189):4,
(90,74,115):2,(96,48,56):7,(248,152,176):10,(224,96,128):9,(192,192,192):13,
(120,120,152):11,(255,255,255):14,(176,176,192):12,
(238,238,255):14,(189,189,230):13,(32,32,58):1,(11,11,11):15,
(69,104,165):5,(106,189,205):6,(222,49,49):8,(156,156,180):12,
(255,156,180):10,(98,49,57):7,(230,98,131):9
}
# Togecidic replaces Shuckle yellows with Togetic's shell-white ramp.
TOGECIDIC_DS = {
(255,255,90):2,(238,197,74):5,(189,139,41):4,(115,82,16):1,
(16,16,16):3,(180,49,41):7,(230,74,65):6,(131,32,0):7,
(255,255,255):2,(213,205,180):5,
}
TOGECIDIC_GBA = {
(255,255,90):15,(238,197,74):1,(189,139,41):3,(115,82,16):5,
(16,16,16):6,(180,49,41):12,(230,74,65):11,(131,32,0):10,
(255,255,255):15,(213,205,180):2,
}
def read_palette(path):
    lines=path.read_text().splitlines()
    assert lines[:3]==['JASC-PAL','0100','16'],path
    return [tuple(map(int,line.split())) for line in lines[3:19]]
def write_palette(path,colors):
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_text('JASC-PAL\n0100\n16\n'+''.join(' '.join(map(str,c))+'\n' for c in colors))
def flat(colors):
    return [v for c in colors for v in c]
def distance(a,b):
    # Redmean weighted RGB, retaining contrast across the available palette.
    r=(a[0]+b[0])/2
    return (2+r/256)*(a[0]-b[0])**2+4*(a[1]-b[1])**2+(2+(255-r)/256)*(a[2]-b[2])**2
def to_indexed(source,palette,semantic=None):
    original=Image.open(source).convert('RGBA')
    assert original.size==(288,288),source
    native=original.resize((96,96),Image.Resampling.NEAREST)
    assert native.resize(original.size,Image.Resampling.NEAREST).tobytes()==original.tobytes(),source
    art=native.crop(native.getbbox())
    ratio=min(1,62/art.width,62/art.height)
    art=art.resize((round(art.width*ratio),round(art.height*ratio)),Image.Resampling.NEAREST)
    # Pure magenta and trailing padded black indices are not palette colors.
    candidates=[i for i in range(1,16) if palette[i]!=(255,0,255)]
    first_black=next((i for i in candidates if palette[i]==(0,0,0)),None)
    candidates=[i for i in candidates if palette[i]!=(0,0,0) or i==first_black]
    cache={}
    for rgb in set(p[:3] for p in art.getdata() if p[3]>=128):
        cache[rgb]=semantic[rgb] if semantic is not None else min(candidates,key=lambda i:distance(rgb,palette[i]))
    tile=Image.new('P',art.size);tile.putpalette(flat(palette))
    tile.putdata([cache[p[:3]] if p[3]>=128 else 0 for p in art.getdata()])
    frame=Image.new('P',(64,64),0);frame.putpalette(flat(palette))
    frame.paste(tile,((64-art.width)//2,(64-art.height)//2))
    return frame
def save_frames(frame,path):
    frames=Image.new('P',(64,128),0);frames.putpalette(frame.getpalette())
    frames.paste(frame,(0,0));frames.paste(frame,(0,64))
    path.parent.mkdir(parents=True,exist_ok=True)
    frames.save(path,bits=4,transparency=0,optimize=True)
    check=Image.open(path)
    assert check.mode=='P' and check.size==(64,128) and check.info['transparency']==0
    assert max(check.getdata())<=15 and check.crop((0,0,64,64)).tobytes()==check.crop((0,64,64,128)).tobytes()
def render(frame,colors):
    frame=frame.copy();frame.putpalette(flat(colors));frame.info['transparency']=0
    return frame.convert('RGBA').resize((192,192),Image.Resampling.NEAREST)
def main():
    sheet=Image.new('RGB',(3*432,3*250+45),'#e8eae8');draw=ImageDraw.Draw(sheet)
    font=ImageFont.load_default(size=17);small=ImageFont.load_default(size=13)
    draw.text((20,12),'Patina - FusionDex front battle sprites (normal / shiny)',font=ImageFont.load_default(size=23),fill='#263333')
    for idx,(label,id,folder,parent) in enumerate(FORMS):
        out=GRAPHICS/folder
        if parent:
            p=GRAPHICS/parent
        else:
            p=out
            write_palette(p/'normal.pal',[(152,208,160)]+CUSTOM[id])
            write_palette(p/'shiny.pal',[(152,208,160)]+SHINY[id])
        for suffix in ['','_gba'] if (p/'normal_gba.pal').exists() else ['']:
            normal=read_palette(p/f'normal{suffix}.pal');shiny=read_palette(p/f'shiny{suffix}.pal')
            semantic=(PAPILEON if id in ('12.133','12.197') and not suffix else
                      TOGECIDIC_GBA if id=='213.176' and suffix else
                      TOGECIDIC_DS if id=='213.176' else None)
            frame=to_indexed(SOURCES/f'{id}.png',normal,semantic)
            save_frames(frame,out/f'anim_front{suffix}.png')
            bbox=frame.getbbox()
            w,h=bbox[2]-bbox[0],bbox[3]-bbox[1]
            print(id,folder,suffix or 'DS',math.ceil(w/8)*8,math.ceil(h/8)*8,64-bbox[3],Counter(frame.getdata()))
            if not suffix:
                x=idx%3*432+10;y=idx//3*250+45
                draw.rounded_rectangle((x,y,x+412,y+240),radius=9,fill='white')
                draw.text((x+12,y+8),f'{label}  /  {id}',font=font,fill='#263333')
                for j,pal in enumerate((normal,shiny)):
                    pic=render(frame,pal)
                    sheet.paste(pic,(x+8+j*204,y+26),pic)
                    draw.text((x+104+j*204,y+218),('Normal','Shiny')[j],anchor='mt',font=small,fill='#263333')
    PREVIEW.parent.mkdir(parents=True,exist_ok=True);sheet.save(PREVIEW)
if __name__=='__main__':
    main()
