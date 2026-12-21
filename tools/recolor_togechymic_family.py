"""Palette-only Fairy/Acid pass for Togecidic and Togechymic.
Keep all front indices and geometry unchanged; update indexed PNG palettes
and corresponding battle palette files. DS/GBA variants share visual roles.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[1]
GFX=ROOT/'engine/graphics/pokemon'
# Shell-white -> soft Fairy pink; red shell/markings -> acidic lime.
# Shiny: cream-mint body with a rich magenta shell/marking ramp.
NORMAL_BODY=[(248,248,248),(240,216,232),(208,168,208),(136,104,152)]
SHINY_BODY=[(248,248,232),(216,240,208),(160,200,168),(88,136,112)]
NORMAL_ACID=[(200,240,72),(112,176,40),(64,112,24)]
SHINY_ACID=[(240,120,192),(168,64,136),(96,40,88)]
NORMAL_FAIRY=[(240,128,200),(160,72,144),(248,184,232)]
SHINY_FAIRY=[(112,208,144),(48,128,88),(192,240,176)]
def load(p):
    a=p.read_text().splitlines();assert a[:3]==['JASC-PAL','0100','16']
    return [tuple(map(int,x.split())) for x in a[3:19]]
def save(p,colors):
    p.write_text('JASC-PAL\n0100\n16\n'+''.join(' '.join(map(str,c))+'\n' for c in colors))
def recolor(folder,suffix,old,shiny):
    body=SHINY_BODY if shiny else NORMAL_BODY
    acid=SHINY_ACID if shiny else NORMAL_ACID
    fairy=SHINY_FAIRY if shiny else NORMAL_FAIRY
    if folder=='togecidic':
        if suffix:
            roles={15:body[0],1:body[1],2:body[2],3:body[2],4:body[3],5:body[3],6:(16,16,16),11:acid[0],12:acid[1],10:acid[2],13:fairy[0],14:fairy[1]}
        else:
            roles={2:body[0],5:body[1],4:body[2],1:body[3],3:(16,16,16),6:acid[0],7:acid[1],8:fairy[0],9:fairy[1],10:acid[0],11:acid[2]}
    else:
        roles={10:body[0],4:body[1],1:body[2],2:body[3],3:body[3],
               5:(16,16,16),13:(16,16,16),6:fairy[0],12:fairy[1],9:fairy[2],
               8:acid[0],7:acid[2],11:acid[1]}
    new=old.copy()
    for i,c in roles.items():new[i]=c
    return new

def render(tile,colors):
    tile=tile.copy();tile.putpalette([v for c in colors for v in c]);tile.info['transparency']=0
    return tile.convert('RGBA').resize((192,192),Image.Resampling.NEAREST)

def main():
    sheet=Image.new('RGB',(865,795),'#e5ebe7');d=ImageDraw.Draw(sheet)
    d.text((16,10),'Patina - Fairy/Acid Togepi branch palette pass',font=ImageFont.load_default(size=22),fill='#263333')
    for idx,(folder,donor,suffix) in enumerate([('togecidic','togetic',''),('togechymic','togekiss',''),('togecidic','togetic','_gba')]):
        out=GFX/folder;p=GFX/donor
        path=out/f'anim_front{suffix}.png'
        source=Image.open(path)
        old=load(p/f'normal{suffix}.pal');old_shiny=load(p/f'shiny{suffix}.pal')
        normal=recolor(folder,suffix,old,False);shiny=recolor(folder,suffix,old_shiny,True)
        save(out/f'normal{suffix}.pal',normal);save(out/f'shiny{suffix}.pal',shiny)
        pixels=source.tobytes()
        source.putpalette([v for c in normal for v in c])
        source.save(path,bits=4,transparency=0,optimize=True)
        check=Image.open(path)
        assert check.size==(64,128) and check.tobytes()==pixels and check.info['transparency']==0
        assert check.getpalette()[:48]==[v for c in normal for v in c]
        tile=check.crop((0,0,64,64))
        y=45+idx*250
        d.rounded_rectangle((10,y,855,y+240),radius=8,fill='white')
        d.text((20,y+7),folder.capitalize()+(' (GBA palette order)' if suffix else ''),font=ImageFont.load_default(size=18),fill='#263333')
        for j,(label,palette) in enumerate([('Previous normal',old),('New normal',normal),('Previous shiny',old_shiny),('New shiny',shiny)]):
            pic=render(tile,palette);x=20+j*208
            sheet.paste(pic,(x,y+28),pic)
            d.text((x+96,y+221),label,anchor='mt',font=ImageFont.load_default(size=14),fill='#263333')
    path=ROOT/'assets/previews/togechymic-palettes.png'
    path.parent.mkdir(parents=True,exist_ok=True);sheet.save(path)

if __name__=='__main__':main()
