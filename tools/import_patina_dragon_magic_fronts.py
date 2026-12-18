"""Owner-selected Patina battle fronts, including gender-specific palettes.
Requires source PNGs and existing donor palettes. Outputs 4bpp 64x128
two-frame sheets and shared custom Rapidash-inspired Magic form palettes.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
GRAPHICS = ROOT / 'engine/graphics/pokemon'
SOURCES = ROOT / 'assets/Fusiondex'
PREVIEW = ROOT / 'assets/previews/dragon-magic-fronts.png'
# Source-specific semantic maps are indexed directly to donor palettes.
DRAKEON = {
 (164,131,197):4,(16,16,16):7,(82,57,123):1,(112,85,162):6,
 (197,164,238):4,(156,16,0):14,(197,65,24):15,(246,115,74):12,
 (65,45,98):3,(123,98,172):6,(223,197,47):2,(65,57,65):7,
 (238,230,82):5,(255,255,255):8,(57,41,24):7,(197,197,197):10,
}
INCHID_F = {
 (255,255,255):7,(255,230,41):3,(205,189,32):2,(230,204,39):9,
 (222,213,222):8,(16,16,16):5,(56,52,11):1,(90,57,8):4,
 (131,90,16):4,(246,246,164):7,(172,131,41):2,(90,90,90):15,
 (156,148,139):15,(131,98,8):4,(179,164,29):2,(172,139,24):2,
}
INCHID_M = {
 (242,218,242):13,(184,161,229):6,(143,125,179):3,(191,172,191):10,
 (0,0,0):5,(128,115,128):7,(77,69,77):1,(102,89,128):4,
 (77,153,61):11,(102,204,82):8,(255,255,255):9,
}
ACIDCOIL_F = {
 (255,255,255):12,(90,98,189):3,(222,213,222):15,(115,131,213):6,
 (0,0,0):7,(41,49,131):2,(180,205,255):5,(156,148,139):14,
 (90,90,90):7,(139,156,246):4,
}
ACIDCOIL_M = {
 (255,255,255):10,(90,98,189):4,(222,213,222):12,(115,131,213):3,
 (0,0,0):2,(41,49,131):1,(180,205,255):3,(156,148,139):5,
 (90,90,90):6,(139,156,246):3,
}
# Purple skin -> blue or olive; green poison orbs -> yellow or red;
# rock and dark facial markings retain separate neutral ramps.
CORROSAUR_F = {
 (173,119,167):6,(115,74,123):1,(165,82,156):6,(24,24,24):7,
 (82,66,107):3,(156,132,107):9,(98,180,64):2,(99,181,66):2,
 (189,213,64):5,(132,107,99):9,(82,66,82):3,(197,115,189):4,
 (181,156,148):10,(16,16,16):7,(107,87,91):9,(49,66,49):3,
 (43,56,43):7,(49,99,74):2,(255,222,15):5,(255,255,255):8,
 (222,214,247):10,(189,214,66):5,(37,45,37):7,(255,222,16):5,
 (222,214,0):5,(255,247,0):8,
}
CORROSAUR_M = {
 (173,119,167):9,(115,74,123):10,(165,82,156):9,(24,24,24):2,
 (82,66,107):6,(156,132,107):8,(98,180,64):3,(99,181,66):3,
 (189,213,64):5,(132,107,99):4,(82,66,82):11,(197,115,189):7,
 (181,156,148):8,(16,16,16):2,(107,87,91):4,(49,66,49):11,
 (43,56,43):2,(49,99,74):1,(255,222,15):5,(255,255,255):12,
 (222,214,247):12,(189,214,66):5,(37,45,37):2,(255,222,16):5,
 (222,214,0):5,(255,247,0):12,
}
# Custom role-preserving palette derived from Galarian Rapidash's violet,
# turquoise and pastel colors. Shiny swaps hue emphasis without needing a
# second image: brilliant mint body and a quieter, essentially violet mane.
MAGIC_NORMAL = [
 (152,208,160),(16,16,16),(80,8,112),(128,80,168),
 (192,136,216),(232,192,240),(32,128,136),(56,192,184),
 (128,224,208),(240,240,240),(120,72,144),(200,136,216),
 (248,200,232),(16,24,64),(248,248,248),(200,248,232),
]
MAGIC_SHINY = [
 (152,208,160),(16,16,16),(32,128,120),(56,192,168),
 (128,224,200),(224,248,224),(80,8,112),(128,80,168),
 (176,136,192),(232,192,240),(80,56,112),(152,120,176),
 (208,184,224),(16,24,64),(248,248,248),(232,216,240),
]
MAGIC_BASE = {
 (255,238,205):5,(255,200,0):8,(255,90,0):7,(224,183,132):4,
 (255,228,0):15,(181,56,6):6,(9,4,0):1,(178,126,0):3,
 (255,171,0):11,(28,13,0):1,(112,17,6):10,(88,59,0):2,
 (255,120,0):7,(13,2,0):1,(255,255,255):14,(14,1,0):1,
 (11,3,0):1,(12,2,0):1,
}
MAGIC_MEGA = {
 (0,0,0):1,(132,222,255):8,(255,238,164):12,(247,115,74):4,
 (214,66,82):3,(90,197,230):7,(222,189,139):11,(16,74,99):6,
 (115,33,25):2,(115,90,65):10,(249,150,117):5,(110,50,32):2,
 (197,164,106):10,(66,156,189):7,(13,13,51):13,(32,32,106):13,
 (255,255,255):14,
}
# Bottom edge for dimorphic Inchid is shared so both genders use one y-offset.
FORMS = [
 ('Drakeon','24.271','drakeon','anim_front.png','garchomp',DRAKEON,None),
 ('Inchid (female)','63.147','inchid','anim_front_female.png','gible',INCHID_F,54),
 ('Inchid (male)','444.147','inchid','anim_front.png','axew',INCHID_M,54),
 ('Acidcoil (female)','147.95','acidcoil','anim_front_female.png','gabite',ACIDCOIL_F,None),
 ('Acidcoil (male)','147.95','acidcoil','anim_front.png','fraxure',ACIDCOIL_M,None),
 ('Corrosaur (female)','295.342','corrosaur','anim_front_female.png','garchomp',CORROSAUR_F,None),
 ('Corrosaur (male)','295.342','corrosaur','anim_front.png','haxorus',CORROSAUR_M,None),
 ('Mysticeon','77.134','mysticeon','anim_front.png',None,MAGIC_BASE,None),
 ('Mega Mysticeon','136.134','mysticeon/mega','anim_front.png',None,MAGIC_MEGA,None),
]
def read_palette(path):
    a=path.read_text().splitlines()
    assert a[:3]==['JASC-PAL','0100','16'],path
    return [tuple(map(int,l.split())) for l in a[3:19]]

def write_palette(path, pal):
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_text('JASC-PAL\n0100\n16\n'+''.join(' '.join(map(str,c))+'\n' for c in pal))

def flat(pal):
    return [v for c in pal for v in c]

def frame(id, mapping, colors, bottom):
    orig=Image.open(SOURCES/f'{id}.png').convert('RGBA')
    assert orig.size==(288,288)
    # Source art is 3x nearest-neighbor enlarged. 295.342 includes offset
    # paintings and irregular alpha, so fit original crop directly.
    native=orig if id=='295.342' else orig.resize((96,96),Image.Resampling.NEAREST)
    art=native.crop(native.getbbox())
    scale=min(1,62/art.width,62/art.height)
    art=art.resize((round(art.width*scale),round(art.height*scale)),Image.Resampling.NEAREST)
    indexed=Image.new('P',art.size,0)
    indexed.putpalette(flat(colors))
    indexed.putdata([mapping[p[:3]] if p[3]>=128 else 0 for p in art.getdata()])
    bbox=indexed.getbbox()
    indexed=indexed.crop(bbox)
    tile=Image.new('P',(64,64),0);tile.putpalette(flat(colors))
    x=(64-indexed.width)//2
    y=(64-indexed.height)//2 if bottom is None else bottom-indexed.height
    tile.paste(indexed,(x,y))
    return tile

def save(tile,path):
    out=Image.new('P',(64,128),0);out.putpalette(tile.getpalette())
    out.paste(tile,(0,0));out.paste(tile,(0,64));path.parent.mkdir(parents=True,exist_ok=True)
    out.save(path,bits=4,transparency=0,optimize=True)
    check=Image.open(path)
    assert check.mode=='P' and check.size==(64,128) and check.info['transparency']==0
    assert max(check.getdata())<=15 and check.crop((0,0,64,64)).tobytes()==check.crop((0,64,64,128)).tobytes()
    assert check.getpalette()[:48]==tile.getpalette()[:48]

def render(tile,pal):
    tile=tile.copy();tile.putpalette(flat(pal));tile.info['transparency']=0
    return tile.convert('RGBA').resize((192,192),Image.Resampling.NEAREST)

def main():
    sheet=Image.new('RGB',(3*432,3*250+45),'#e5ebe7')
    d=ImageDraw.Draw(sheet)
    d.text((15,10),'Patina - Dragon, Acid family and Magic Eeveelution (normal / shiny)',font=ImageFont.load_default(size=22),fill='#263333')
    for i,(label,id,folder,filename,donor,mapping,bottom) in enumerate(FORMS):
        out=GRAPHICS/folder
        if donor:
            p=GRAPHICS/donor
            normal=read_palette(p/'normal.pal');shiny=read_palette(p/'shiny.pal')
        else:
            normal=MAGIC_NORMAL;shiny=MAGIC_SHINY
            # Both Magic forms share the base form's palette pair.
            if folder=='mysticeon':
                write_palette(out/'normal.pal',normal);write_palette(out/'shiny.pal',shiny)
        tile=frame(id,mapping,normal,bottom)
        save(tile,out/filename)
        b=tile.getbbox()
        print(folder,filename,((b[2]-b[0]+7)//8)*8,((b[3]-b[1]+7)//8)*8,64-b[3])
        x=i%3*432+10;y=i//3*250+45
        d.rounded_rectangle((x,y,x+412,y+240),radius=8,fill='white')
        d.text((x+12,y+8),f'{label} / {id}',font=ImageFont.load_default(size=17),fill='#263333')
        for j,pal in enumerate((normal,shiny)):
            pic=render(tile,pal);sheet.paste(pic,(x+8+j*204,y+26),pic)
            d.text((x+104+j*204,y+218),('Normal','Shiny')[j],anchor='mt',font=ImageFont.load_default(size=13),fill='#263333')
    PREVIEW.parent.mkdir(parents=True,exist_ok=True)
    sheet.save(PREVIEW)

if __name__=='__main__':
    main()
