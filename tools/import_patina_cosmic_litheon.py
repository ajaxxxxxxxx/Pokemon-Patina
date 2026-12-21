"""Reindex selected Litheon and Luneon front source art.
Run from the repository with Pillow installed. Rear sprites are deliberately not generated.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[1]
GFX=ROOT/'engine/graphics/pokemon'
SRC=ROOT/'assets/Fusiondex'
PREVIEW=ROOT/'assets/previews/fusiondex-litheon-luneon.png'
# Retain the Golem-derived semantic indexes while replacing the palette.
# Normal: slate body/plate ramp (6–9), sandstone and burnt ochre (10–13).
# Shiny: deep lapis-lazuli body/plates, golden pyrite veining.
LITH_NORMAL=[
 (152,208,160),(248,240,222),(192,196,200),(104,108,120),
 (224,80,64),(120,32,24),(152,164,172),(104,116,128),
 (64,76,88),(40,44,56),(240,208,160),(208,160,112),
 (152,104,72),(88,64,48),(248,0,248),(16,16,24),
]
LITH_SHINY=[
 (152,208,160),(248,248,224),(192,208,248),(88,104,176),
 (240,88,100),(104,24,40),(88,144,224),(56,96,184),
 (40,56,128),(24,32,80),(248,224,120),(216,168,64),
 (160,112,40),(96,64,24),(248,0,248),(16,16,24),
]
LITHEON={
 (0,0,0):15,(65,65,65):9,(106,106,106):8,(197,205,213):10,
 (156,156,172):11,(255,255,255):1,(106,189,255):6,(139,139,139):7,
 (63,148,216):7,(65,74,82):13,(106,106,123):12,(0,90,166):8,(123,131,148):12,
}
MEGA={
 (98,98,123):7,(16,16,16):15,(65,65,82):8,(41,49,74):9,
 (65,65,65):9,(106,106,106):8,(172,172,172):6,(238,213,82):10,
 (180,148,41):11,(130,126,116):7,(252,233,133):1,(82,82,0):13,
 (85,1,0):5,(106,32,16):5,(172,65,74):4,(0,0,0):15,(255,255,255):1,
}
# Muted indigo and lavender body; separate gold/cyan orbit with violet trail.
COSMIC_NORMAL=[
 (152,208,160),(16,16,32),(40,40,80),(72,72,120),(104,112,168),
 (152,160,200),(192,200,232),(232,240,248),(72,48,104),
 (136,112,184),(192,160,240),(232,200,248),(248,232,120),
 (232,136,56),(56,184,216),(248,248,248),
]
COSMIC_SHINY=[
 (152,208,160),(16,24,32),(24,56,72),(48,88,104),(80,128,136),
 (128,176,176),(184,224,216),(232,248,240),(80,40,96),
 (144,72,136),(216,128,184),(248,192,232),(152,240,248),
 (56,152,216),(248,184,104),(248,248,248),
]
COSMIC={
 (240,112,72):4,(192,160,104):5,(248,232,160):6,(0,0,0):1,
 (208,64,80):3,(226,203,242):10,(112,32,24):2,(112,88,64):3,
 (255,108,63):5,(216,184,136):5,(248,248,248):15,(241,222,254):11,
 (109,109,25):8,(16,16,16):1,(185,185,93):9,(32,32,104):2,
 (247,247,229):7,(238,134,39):13,(212,101,11):13,(247,229,142):12,
 (242,166,96):12,(159,77,9):8,(220,220,109):14,(160,64,80):3,
}
def read(p):
 a=p.read_text().splitlines();assert a[:3]==['JASC-PAL','0100','16'],p
 return [tuple(map(int,l.split())) for l in a[3:19]]
def write(p,c):
 p.parent.mkdir(parents=True,exist_ok=True);p.write_text('JASC-PAL\n0100\n16\n'+''.join(' '.join(map(str,x))+'\n' for x in c))
def fit(name,mapping,pal):
 im=Image.open(SRC/name).convert('RGBA')
 assert im.size==(288,288),name
 im=im.resize((96,96),Image.Resampling.NEAREST);im=im.crop(im.getbbox())
 f=Image.new('P',im.size,0);f.putpalette([x for c in pal for x in c])
 data=[]
 for y in range(im.height):
  for x in range(im.width):
   r,g,b,a=im.getpixel((x,y))
   idx=mapping[(r,g,b)] if a>=128 else 0
   # Keep the floating meteor's orbit independent of the body ramp.
   if name=='136.196a.png' and x<13 and y<24 and a>=128:
    if (r,g,b)==(109,109,25):idx=8
    elif (r,g,b) in ((185,185,93),(220,220,109)):idx=14
    elif (r,g,b) in ((226,203,242),(241,222,254)):idx=10 if r==226 else 11
   data.append(idx)
 f.putdata(data)
 ratio=min(1,62/f.width,62/f.height)
 f=f.resize((round(f.width*ratio),round(f.height*ratio)),Image.Resampling.NEAREST);f=f.crop(f.getbbox())
 o=Image.new('P',(64,64),0);o.putpalette(f.getpalette());o.paste(f,((64-f.width)//2,(64-f.height)//2))
 return o
def save(f,p,front):
 p.parent.mkdir(parents=True,exist_ok=True)
 if front:
  o=Image.new('P',(64,128),0);o.putpalette(f.getpalette());o.paste(f,(0,0));o.paste(f,(0,64))
 else:o=f
 o.save(p,bits=4,transparency=0,optimize=True)
 r=Image.open(p);assert r.mode=='P' and r.size==(64,128 if front else 64) and r.info['transparency']==0 and max(r.getdata())<16
 assert r.getpalette()[:48]==o.getpalette()[:48]
 if front:assert r.crop((0,0,64,64)).tobytes()==r.crop((0,64,64,128)).tobytes()
def draw_preview():
 o=Image.new('RGB',(650,760),'#e5ebe7');d=ImageDraw.Draw(o)
 d.text((16,12),'Patina - Slate / sandstone and lapis lazuli',font=ImageFont.load_default(size=24),fill='#263333')
 for n,(name,folder) in enumerate([('Litheon','litheon'),('Mega Litheon','litheon/mega'),('Luneon (Mega front provisional)','luneon')]):
  y=53+230*n
  d.rounded_rectangle((10,y,640,y+220),radius=8,fill='white')
  d.text((24,y+9),name,font=ImageFont.load_default(size=18),fill='#263333')
  pals=[read(GFX/('litheon' if folder.startswith('litheon') else folder)/f'{pal}.pal') for pal in ('normal','shiny')]
  for j,(pal,kind) in enumerate(zip(pals,('Normal','Shiny'))):
   f=Image.open(GFX/folder/'anim_front.png').crop((0,0,64,64))
   f.putpalette([x for c in pal for x in c]);f.info['transparency']=0
   pic=f.convert('RGBA').resize((176,176),Image.Resampling.NEAREST)
   x=70+j*300
   o.paste(pic,(x,y+28),pic);d.text((x+88,y+207),kind,anchor='mm',font=ImageFont.load_default(size=14),fill='#263333')
 PREVIEW.parent.mkdir(parents=True,exist_ok=True);o.save(PREVIEW)

def main():
 write(GFX/'litheon/normal.pal',LITH_NORMAL);write(GFX/'litheon/shiny.pal',LITH_SHINY)
 for folder,src,mapping in [('litheon','391.197.png',LITHEON),('litheon/mega','197.391.png',MEGA)]:
  f=fit(src,mapping,LITH_NORMAL)
  save(f,GFX/folder/'anim_front.png',True)
  print(folder,f.getbbox())
 write(GFX/'luneon/normal.pal',COSMIC_NORMAL);write(GFX/'luneon/shiny.pal',COSMIC_SHINY)
 frame=fit('136.196a.png',COSMIC,COSMIC_NORMAL);save(frame,GFX/'luneon/anim_front.png',True)
 print('luneon',frame.getbbox())
 draw_preview()
if __name__=='__main__':main()
