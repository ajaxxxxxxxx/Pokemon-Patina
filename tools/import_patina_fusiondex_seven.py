"""Index the owner-selected FusionDex fronts into 64x64 4bpp battle frames.
Each sheet contains two identical frames and uses its normal/shiny donor palette.
No poses are synthesized; only native-pixel fitting and semantic recoloring.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[1]
GFX=ROOT/'engine/graphics/pokemon'
SOURCES=ROOT/'assets/Fusiondex'
PREVIEW=ROOT/'assets/previews/fusiondex-charm-sun-vee.png'

CHARMITE={
 (238,131,180):6,(255,180,213):5,(16,16,16):7,(90,41,82):3,
 (180,98,148):4,(255,255,255):12,(0,0,0):7,(123,123,123):2,
 (41,98,230):10,(131,172,246):11,(213,213,213):14,(82,16,16):3,
 (205,205,205):14,(255,213,238):12,
}
CHARMOTH={
 (238,131,180):4,(255,180,213):6,(255,213,238):5,(106,49,90):3,
 (0,0,0):7,(180,98,148):4,(157,73,133):3,(255,239,248):12,
 (255,255,255):12,(24,57,106):1,(131,172,246):11,(90,74,115):2,
 (41,98,230):10,(105,48,89):3,
}
# Warm petals and yellow sun disk, with a distinct leaf green ramp.
SUN_NORMAL=[
 (152,208,160),(16,16,16),(104,32,16),(200,48,16),
 (240,88,32),(248,160,64),(224,144,16),(240,208,16),
 (248,248,72),(248,248,176),(24,88,48),(32,128,64),
 (48,176,72),(112,216,48),(104,104,96),(248,248,248),
]
SUN_SHINY=[
 (152,208,160),(16,16,16),(48,40,104),(80,72,184),
 (136,120,240),(192,176,248),(144,104,176),(224,184,120),
 (248,232,144),(248,248,216),(24,88,80),(32,128,104),
 (64,192,144),(144,232,176),(104,104,112),(248,248,248),
]
SUNFLAREA={
 (16,16,16):1,(222,57,0):3,(114,66,16):2,(238,99,56):4,
 (238,205,8):7,(102,41,4):2,(49,173,66):12,(255,246,16):8,
 (222,148,16):6,(255,255,164):9,(107,214,49):13,(239,210,94):7,
 (254,165,73):5,(222,164,24):6,(33,123,74):11,(24,90,66):10,
 (18,17,16):1,(102,99,97):14,(218,213,200):9,(246,245,244):15,
 (94,38,5):2,(18,18,18):1,(0,0,0):1,
}
CHAMPEON={
 (74,156,239):4,(90,90,90):6,(16,16,16):1,(58,58,58):5,
 (41,115,156):3,(16,74,123):2,(145,184,221):13,(222,66,66):8,
 (181,181,181):13,(255,255,255):9,(165,49,49):7,(207,118,147):14,
}
# Exact Patinian Cloyster palette: lime body, deep jade fins, amber trim.
ERODEON={
 (17,58,72):8,(1,0,1):14,(84,197,230):1,(70,167,196):2,
 (27,115,148):4,(14,40,48):9,(250,230,164):10,(254,255,254):15,
 (189,172,90):11,(205,205,205):6,(106,98,32):13,(40,110,131):7,
 (13,24,28):9,(139,139,139):7,(141,172,184):6,(165,16,15):13,
 (82,15,115):9,(121,21,170):12,(163,205,200):6,
}
# Arbok body ramp has the same index roles for both style options.
NOXEON={
 (255,222,82):10,(205,172,74):11,(0,0,0):8,(90,74,16):12,
 (16,16,16):8,(255,255,139):9,(131,131,139):11,(82,82,82):12,
 (255,255,255):15,(189,189,189):14,(37,34,34):8,(202,202,202):14,
 (46,44,41):8,
}
SPECTREON={
 (16,16,16):6,(246,90,24):12,(106,41,24):14,(255,156,32):13,
 (180,65,49):11,(90,82,82):5,(74,49,115):14,(255,255,255):7,
 (213,205,205):8,(106,98,180):12,(213,180,123):9,(164,123,0):10,
 (172,164,164):9,(173,119,57):15,(255,230,156):8,
}
# Tail is a separate ghostlight region, matching Alolan Marowak's flame ramp.
SPECTREON_TAIL={
 (246,90,24):1,(106,41,24):4,(255,156,32):2,(180,65,49):4,
}
# Each tuple: name, source ID, folder, palette donor, semantic indexes.
FORMS=[
 ('Charmite','151.48','charmite','vivillon/meadow',CHARMITE),
 ('Charmoth','151.12','charmoth','vivillon/meadow',CHARMOTH),
 ('Sunflarea','192.192','sunflarea',None,SUNFLAREA),
 ('Champeon','384.133','champeon','riolu',CHAMPEON),
 ('Erodeon','134.503','erodeon','cloyster',ERODEON),
 ('Noxeon','135.135b','noxeon','arbok',NOXEON),
 ('Spectreon','165.196','spectreon','marowak/alola',SPECTREON),
]
def read(p):
 a=p.read_text().splitlines(); assert a[:3]==['JASC-PAL','0100','16'],p
 return [tuple(map(int,l.split())) for l in a[3:19]]
def write(p,colors):
 p.parent.mkdir(parents=True,exist_ok=True)
 p.write_text('JASC-PAL\n0100\n16\n'+''.join(' '.join(map(str,c))+'\n' for c in colors))
def flat(colors):return [v for c in colors for v in c]
def palette(folder,donor,suffix):
 if folder=='sunflarea':
  normal,shiny=SUN_NORMAL,SUN_SHINY
 elif folder=='erodeon':
  normal=read(GFX/donor/'patina_normal.pal')
  shiny=read(GFX/donor/'patina_shiny.pal')
 else:
  normal=read(GFX/donor/f'normal{suffix}.pal')
  shiny=read(GFX/donor/f'shiny{suffix}.pal')
 # Dedicated palettes fix role/index arrangements independently of donor config.
 if folder in ('sunflarea','erodeon'):
  write(GFX/folder/'normal.pal',normal);write(GFX/folder/'shiny.pal',shiny)
 return normal,shiny
def frame(id,mapping,colors):
 im=Image.open(SOURCES/f'{id}.png').convert('RGBA')
 assert im.size==(288,288)
 im=im.resize((96,96),Image.Resampling.NEAREST)
 im=im.crop(im.getbbox())
 tile=Image.new('P',im.size,0);tile.putpalette(flat(colors))
 px=[]
 for y in range(im.height):
  for x in range(im.width):
   r,g,b,a=im.getpixel((x,y));rgb=r,g,b
   if a<128:
    px.append(0)
   elif id=='165.196' and x<23 and y<30 and rgb in SPECTREON_TAIL:
    px.append(SPECTREON_TAIL[rgb])
   else:
    px.append(mapping[rgb])
 tile.putdata(px)
 ratio=min(1,62/tile.width,62/tile.height)
 tile=tile.resize((round(tile.width*ratio),round(tile.height*ratio)),Image.Resampling.NEAREST)
 tile=tile.crop(tile.getbbox())
 out=Image.new('P',(64,64),0);out.putpalette(flat(colors))
 out.paste(tile,((64-tile.width)//2,(64-tile.height)//2))
 return out
def save(frame,path):
 sheet=Image.new('P',(64,128),0);sheet.putpalette(frame.getpalette())
 sheet.paste(frame,(0,0));sheet.paste(frame,(0,64));path.parent.mkdir(parents=True,exist_ok=True)
 sheet.save(path,bits=4,transparency=0,optimize=True)
 check=Image.open(path)
 assert check.mode=='P' and check.size==(64,128) and check.info['transparency']==0
 assert max(check.getdata())<=15 and check.crop((0,0,64,64)).tobytes()==check.crop((0,64,64,128)).tobytes()
 assert check.getpalette()[:48]==frame.getpalette()[:48]
def render(frame,colors):
 p=frame.copy();p.putpalette(flat(colors));p.info['transparency']=0
 return p.convert('RGBA').resize((192,192),Image.Resampling.NEAREST)
def main():
 preview=Image.new('RGB',(3*432,3*250+45),'#e5ebe7')
 d=ImageDraw.Draw(preview)
 d.text((16,10),'Patina - Charm family, Sunflarea and Eeveelutions (normal / shiny)',font=ImageFont.load_default(size=22),fill='#263333')
 for i,(name,id,folder,donor,mapping) in enumerate(FORMS):
  for suffix in ('','_gba') if folder=='noxeon' else ('',):
   normal,shiny=palette(folder,donor,suffix)
   f=frame(id,mapping,normal)
   save(f,GFX/folder/f'anim_front{suffix}.png')
   b=f.getbbox()
   print(name,suffix or 'DS',((b[2]-b[0]+7)//8)*8,((b[3]-b[1]+7)//8)*8,64-b[3])
   if suffix:continue
   x=i%3*432+10;y=i//3*250+45
   d.rounded_rectangle((x,y,x+412,y+240),radius=8,fill='white')
   d.text((x+12,y+8),f'{name} / {id}',font=ImageFont.load_default(size=17),fill='#263333')
   for j,pal in enumerate((normal,shiny)):
    pic=render(f,pal);preview.paste(pic,(x+8+j*204,y+26),pic)
    d.text((x+104+j*204,y+218),('Normal','Shiny')[j],anchor='mt',font=ImageFont.load_default(size=13),fill='#263333')
 PREVIEW.parent.mkdir(parents=True,exist_ok=True);preview.save(PREVIEW)
if __name__=='__main__':main()
