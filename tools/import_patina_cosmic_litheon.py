"""Reindex the selected source art, including supplied shadowed rears.
Run from the repository with Pillow installed. No rear poses are synthesized.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[1]
GFX=ROOT/'engine/graphics/pokemon'
SRC=ROOT/'assets/Fusiondex'
PREVIEW=ROOT/'assets/previews/fusiondex-litheon-luneon.png'
# Golem's DS palette indexes: body olive ramp 6–9; rock ramp 10–13.
# The GBA variant permutes these and the red/gray indexes.
GBA={0:0,1:1,2:2,3:14,4:4,5:3,6:5,7:6,8:7,9:8,10:9,11:10,12:11,13:12,15:15}
LITHEON={
 (0,0,0):15,(65,65,65):9,(106,106,106):8,(197,205,213):10,
 (156,156,172):11,(255,255,255):1,(106,189,255):6,(139,139,139):7,
 (63,148,216):7,(65,74,82):13,(106,106,123):12,(0,90,166):8,(123,131,148):12,
}
LITHEON_BACK={
 (0,0,0):15,(1,1,1):15,(14,14,14):9,(121,129,137):11,
 (54,54,70):13,(0,3,5):15,(255,255,255):1,(8,91,157):8,
 (37,37,37):9,(0,37,67):9,(13,13,30):15,(22,30,47):13,
}
MEGA={
 (98,98,123):7,(16,16,16):15,(65,65,82):8,(41,49,74):9,
 (65,65,65):13,(106,106,106):12,(172,172,172):11,(238,213,82):10,
 (180,148,41):11,(130,126,116):12,(252,233,133):1,(82,82,0):13,
 (85,1,0):5,(106,32,16):5,(172,65,74):4,(0,0,0):15,(255,255,255):1,
}
MEGA_BACK={
 (28,28,53):9,(3,3,3):15,(13,13,30):15,(1,9,34):15,
 (14,14,14):15,(34,34,34):13,(98,98,98):12,(186,161,30):11,
 (88,68,0):13,(52,48,38):13,(221,202,102):10,(19,19,0):15,
 (15,0,0):15,(26,5,0):5,(94,0,8):5,(0,0,0):15,(255,255,255):1,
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
 o=Image.new('RGB',(820,730),'#e5ebe7');d=ImageDraw.Draw(o)
 d.text((18,12),'Patina - Litheon and Luneon battle art',font=ImageFont.load_default(size=25),fill='#263333')
 for n,(name,folder,suffix) in enumerate([('Litheon','litheon','_gba'),('Mega Litheon','litheon/mega','_gba'),('Luneon (Mega front provisional)','luneon','')]):
  y=53+224*n
  d.rounded_rectangle((10,y,810,y+215),radius=8,fill='white')
  d.text((24,y+8),name,font=ImageFont.load_default(size=18),fill='#263333')
  pals=[read(GFX/('golem' if suffix else folder)/f'{p}{suffix}.pal') for p in ('normal','shiny')]
  for j,(pose,kind) in enumerate([('anim_front','Normal front'),('back','Normal rear'),('anim_front','Shiny front'),('back','Shiny rear')]):
   p=GFX/folder/f'{pose}{suffix}.png'
   if not p.exists():continue
   f=Image.open(p).crop((0,0,64,64));f.putpalette([x for c in pals[j//2] for x in c]);f.info['transparency']=0
   pic=f.convert('RGBA').resize((160,160),Image.Resampling.NEAREST)
   x=36+j*192
   o.paste(pic,(x,y+35),pic);d.text((x+80,y+196),kind,anchor='mm',font=ImageFont.load_default(size=13),fill='#263333')
 PREVIEW.parent.mkdir(parents=True,exist_ok=True);o.save(PREVIEW)
def main():
 for folder,f,b,fm,bm in [('litheon','391.197.png','391.197Back.png',LITHEON,LITHEON_BACK),('litheon/mega','197.391.png','197.391back.png',MEGA,MEGA_BACK)]:
  for suffix in ('','_gba'):
   p=read(GFX/'golem'/f'normal{suffix}.pal')
   for name,m,front in [(f,fm,True),(b,bm,False)]:
    if suffix:m={c:GBA[i] for c,i in m.items()}
    frame=fit(name,m,p);save(frame,GFX/folder/f'{"anim_front" if front else "back"}{suffix}.png',front)
    print(folder,suffix,front,frame.getbbox())
 write(GFX/'luneon/normal.pal',COSMIC_NORMAL);write(GFX/'luneon/shiny.pal',COSMIC_SHINY)
 frame=fit('136.196a.png',COSMIC,COSMIC_NORMAL);save(frame,GFX/'luneon/anim_front.png',True)
 print('luneon',frame.getbbox())
 draw_preview()
if __name__=='__main__':main()
