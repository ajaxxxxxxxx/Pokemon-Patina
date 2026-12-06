#!/usr/bin/env python3
"""Convert the supplied, owner-approved asset packs to a developer-only library.
Run: python convert.py INPUT_DIRECTORY OUTPUT_DIRECTORY
Requires Pillow. No engine files are written automatically.
"""
from pathlib import Path
from PIL import Image, ImageDraw
import sys, zipfile, io, json, hashlib, collections
src=Path(sys.argv[1]); out=Path(sys.argv[2]); out.mkdir(parents=True,exist_ok=True)
ROOT=out/'assets'; records=[]
PACKS={
'ForestNpcs.zip':('forest', 'ForestNpcs', ['flower girl green dress blonde','gardener red hair potted plant','male hiker green hat red jacket walking stick','male hiker orange jacket walking stick','female bug catcher net safari hat','male bug catcher net safari hat','male lumberjack red shirt axe','female lumberjack blue hat axe','female scientist glasses dark hair flask lab coat','male scientist glasses flask lab coat','male wild man beard ragged clothes','male explorer foil hat bottle','young boy scout green uniform hat','young girl scout green uniform hat','male park ranger green uniform radio','female park ranger green uniform map']),
'MinersConstruction.zip':('industrial','MinersConstruction',['construction worker orange vest road sign','construction worker yellow hard hat shovel','construction worker white hard hat timber','construction supervisor yellow hard hat orange vest','miner yellow hard hat pickaxe','miner yellow hard hat pickaxe blue overalls','worker orange hard hat plaid shirt','worker green overalls shovel','worker grey hard hat red plaid shirt','worker green shirt pickaxe','worker grey hard hat carrying stone','worker orange helmet safety harness','traffic controller orange vest stop sign','worker yellow helmet hammer drill','worker green helmet shovel','worker yellow helmet grey clothing']),
'Townspeople.zip':('town','Townspeople',['blond boy blue jacket','purple haired girl red dress','grey haired boy orange sweater','pink haired girl green shirt','boy red cap green hoodie','girl straw hat pink dress','male business suit tie','girl dark hair purple skirt yellow top','woman dark bob maroon dress','older man bald red sweater','man green t shirt jeans','blonde woman blue maid apron','old man red jacket cane','boy brown hair green overalls','girl straw hat pink skirt','elderly woman purple dress glasses']),
'TownsPeople2.zip':('town2','TownsPeople2',['boy blue cap shorts white shirt','man dark suit raised hand','male butcher apron cleaver','male martial artist blue hair black outfit','boy blue cap blue shorts','woman blonde black outfit','male muscular worker carrying sack','female martial artist green hair blue outfit','woman brown hair white blouse bag','female maid black white apron','female traditional blue dress basket','male police officer blue uniform','man pink shirt sunglasses','male butler black suit serving tray','male detective brown coat hat','male police officer muscular blue uniform']),
'WaterNPCs.zip':('water','WaterNPCs',['female swimmer blue swimsuit orange hair','male sailor navy uniform white cap','female lifeguard red white outfit rescue float','male fisherman orange hat fishing rod','male swimmer white cap diving pose','male sailor blue uniform saluting','male lifeguard red shorts rescue float','female fisherman orange hat fishing rod','male tourist sunglasses snorkel fins','female tourist pink shirt green hat ice cream','male bodybuilder swim trunks flexing','female bodybuilder pink swimwear flexing','young boy swim trunks','young girl pink swimsuit pigtails','diver black wetsuit scuba','child yellow raincoat umbrella'])}
# Exact source names are verified from archive, not separately exported previews.
def load(z,n):return Image.open(io.BytesIO(z.read(n))).convert('RGBA')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def opaque_palette(im):
    # Reserve palette index 0 and quantize only visible pixels, avoiding transparent RGB pollution.
    pix=list(im.getdata()); vis=[(r,g,b) for r,g,b,a in pix if a>=128]; unique=list(dict.fromkeys(vis))
    if not vis: raise ValueError('empty image')
    if len(unique)<=15: colors=unique
    else:
        sample=Image.new('RGB',(len(vis),1));sample.putdata(vis)
        q=sample.quantize(colors=15,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
        raw=q.getpalette(); colors=[tuple(raw[i:i+3]) for i in range(0,45,3)]
    # Collapse colors that map to the same GBA BGR555 value, then use expanded 5-bit colors.
    def hw(c):return tuple((v>>3)*255//31 for v in c)
    colors=list(dict.fromkeys(hw(c) for c in colors)); pal=[(255,0,255)]+colors
    def index(c):return 1+min(range(len(colors)),key=lambda i:sum((c[k]-colors[i][k])**2 for k in range(3)))
    cache={c:index(c) for c in unique}
    p=Image.new('P',im.size);p.putpalette([v for c in pal for v in c]+[0]*(768-3*len(pal)))
    p.putdata([0 if a<128 else cache[(r,g,b)] for r,g,b,a in pix]);p.info['transparency']=0
    return p

def save(im,path):
    path.parent.mkdir(parents=True,exist_ok=True); p=opaque_palette(im);p.save(path,bits=4,transparency=0)
    v=Image.open(path); assert v.mode=='P' and v.info['transparency']==0 and max(v.getdata())<=15
    return {'path':str(path.relative_to(out)),'size':list(v.size),'sha256':sha(path),'opaque_colors':len(set(v.getdata())-{0})}

def canvas(im,w,h,fit=False):
    im=im.crop(im.getbbox()) if im.getbbox() else im
    if im.width>w or im.height>h:
        if not fit: raise ValueError((im.size,w,h))
        im.thumbnail((w,h),Image.Resampling.NEAREST)
    c=Image.new('RGBA',(w,h));c.alpha_composite(im,((w-im.width)//2,h-im.height));return c

def directional(block,cw,ch,rows):
    # Retain every supplied direction independently, preserving within-cell offsets.
    frame=lambda r,c:block.crop((c*cw,r*ch,(c+1)*cw,(r+1)*ch))
    def pad(im):
        c=Image.new('RGBA',(32,32));c.alpha_composite(im,((32-cw)//2,32-ch));return c
    full=Image.new('RGBA',(96,128));
    for r,d in enumerate(('south','west','east','north')):
        for c in range(3):full.alpha_composite(pad(frame(rows[d],c)),(32*c,32*r))
    order=[('south',1),('north',1),('west',1),('south',0),('south',2),('north',0),('north',2),('west',0),('west',2)]
    standard=Image.new('RGBA',(288,32))
    for i,(d,c) in enumerate(order):standard.alpha_composite(pad(frame(rows[d],c)),(32*i,0))
    return full,standard

def category(label):
    for keys,cat in [(('scientist','miner','construction','lumberjack','worker','butcher'),'industrial_scientific'),(('ranger','police','traffic controller','butler','detective','lifeguard'),'administration_services'),(('boy','girl','child','scout','bug catcher'),'young_trainers'),(('hiker','swimmer','fisherman','bodybuilder','martial artist','diver'),'conventional_trainers')]:
        if any(k in label for k in keys):return cat
    return 'town_route_npcs'
for filename,(slug,stem,labels) in PACKS.items():
    with zipfile.ZipFile(src/filename) as z:
        front=load(z,stem+'_Trainers.png');ow=load(z,stem+'.png');an=load(z,stem+'_Animations.png')
        assert (front.size,ow.size,an.size)==((256,256),(504,416),(216,416))
        for i,label in enumerate(labels):
            x=i%4;y=i//4;id=f'screensmith_{slug}_{i+1:02d}'; d=ROOT/'trainer_library'/'converted'/id
            b=ow.crop((x*126,y*104,x*126+54,(y+1)*104)); extra=an.crop((x*54,y*104,(x+1)*54,(y+1)*104))
            full,standard=directional(b,18,26,{'south':0,'west':1,'east':2,'north':3})
            # Additional sheet may represent other motions; preserve cell ordering without guessing semantics.
            extra_pad=Image.new('RGBA',(96,128))
            for rr in range(4):
                for cc in range(3):extra_pad.alpha_composite(extra.crop((cc*18,rr*26,(cc+1)*18,(rr+1)*26)),(cc*32+7,rr*32+6))
            assets={'front':save(front.crop((x*64,y*64,(x+1)*64,(y+1)*64)),d/'front.png'),'overworld_4dir':save(full,d/'overworld_4dir.png'),'overworld_standard':save(standard,d/'overworld_standard.png'),'additional_animation':save(extra_pad,d/'additional_animation.png')}
            records.append({'id':id,'description':label,'category':category(label),'tags':label.split()+(['professor','hemlock_candidate','laboratory','researcher'] if slug=='forest' and i==8 else []),'status':'unused','source':filename,'source_sha256':sha(src/filename),'artist':'Screen Smith','license':'CC0; source attribution and AI-generation disclosure retained','ai_generated':True,'row':y+1,'column':x+1,'assets':assets,'battle_back':False,'notes':'Descriptions and animation mapping inferred visually; review before registration.'})
# Openmon 80 32x32 icons and 20 16x16 icons. Blank cells skipped.
item=Image.open(src/'OpenmonItemIcons.webp').convert('RGBA');assert item.size==(320,272)
labels=['red root fruit','paired cherries','blue wrapped parcel','yellow wrapped parcel','green vegetable','purple berries','blue berries','blue flower','purple star flower','pink flower','red berry','orange berry','orange fruit','bananas','green pod','green leaf','blue geometric fruit','blue heart fruit','purple heart fruit','pink blossom','blue jar','green jar','silver canister','red pouch','green red carton','green herb','blue canister','glass bottle','orange can','purple vial','green crystal','grey blade','red green device','yellow egg','red triangular gem','orange capsule','envelope','green electronic card','red white mushroom','rope','document','grey briefcase','red mechanical device','diskette','optical disc','gold key','orange electronic device','fishing rod','blue goggles','yellow goggles','red mug','red yellow mug','gold bell','red balloon','grey obelisk','gold crown','grey stone','potted plant','mushrooms','gold stone','magnet','blue droplets','green cable coil','dark metal ingot','silver plate','blue globe grid','multicolor feather','black rod','ice crystal','gold ticket','grey ore','white cloth','brown claw','dark claw','tan horn','cyan gem','purple flask','pink flask','red book','red cross']
for i in range(100):
    if i<80: x,y=(i%10)*32,(i//10)*32;size=32;desc=labels[i]
    else:x,y=(i-80)*16,256;size=16;desc=f'small colored emblem {i-79:02d}'
    im=item.crop((x,y,x+size,y+size));
    if not im.getbbox():continue
    id=f'openmon_item_{i+1:03d}'; d=ROOT/'item_library'/'converted'/'openmon';a=save(canvas(im,24,24,True),d/(id+'.png'))
    records.append({'id':id,'description':desc,'category':'item_icon','tags':desc.split(),'status':'unused','source':'OpenmonItemIcons.webp','source_sha256':sha(src/'OpenmonItemIcons.webp'),'artist':'Screen Smith (publisher; commissioned artist credits not supplied)','license':'CC0','ai_generated':False,'source_box':[x,y,x+size,y+size],'assets':{'icon':a}})
# Mangrove: game-specific adaptations only; never redistribute the unchanged source archive.
with zipfile.ZipFile(src/'mad-professor-v4.0.zip') as z:
    d=ROOT/'trainer_library'/'converted'/'professor_mangrove'; a={}
    for i in (1,2):a['front' if i==1 else 'alternate_front']=save(canvas(load(z,f'mad-professor-battle-{i}.png'),64,64,True),d/f'professor_mangrove_front_{i}.png')
    ow=load(z,'mad-professor-overworld.png');assert ow.size==(96,128)
    full,standard=directional(ow,32,32,{'south':0,'west':1,'north':2,'east':3})
    a['overworld_standard']=save(standard,d/'professor_mangrove_overworld.png')
    # Fit intro frames individually to 64x64, and VS to 64x64, as reusable library material.
    cut=load(z,'mad-professor-cutscene-idle-sheet.png'); c=Image.new('RGBA',(256,64))
    for i in range(4):c.alpha_composite(canvas(cut.crop((i*128,0,(i+1)*128,128)),64,64,True),(i*64,0))
    a['intro_frames']=save(c,d/'professor_mangrove_intro.png');a['vs']=save(canvas(load(z,'mad-professor-vs.png'),64,64,True),d/'professor_mangrove_vs.png')
    records.append({'id':'professor_mangrove','description':'male mad professor scientist brown hair glasses white lab coat antagonist','category':'industrial_scientific','tags':['professor','scientist','researcher','antagonist','laboratory','male','Mangrove'],'status':'assigned_pending_engine_registration','source':'mad-professor-v4.0.zip','source_sha256':sha(src/'mad-professor-v4.0.zip'),'artist':'Ian Skelskey','license':'Custom game-use license; no unchanged asset redistribution','ai_generated':False,'assets':a,'battle_back':False})
    lab=load(z,'lab-items.png');assert lab.size==(264,88)
    for i in range(48):
        x,y=i%12*22,i//12*22;im=lab.crop((x,y,x+22,y+22))
        if not im.getbbox():continue
        id=f'mangrove_lab_{i+1:02d}';desc=['bowl','bowl','bowl','mortar pestle','book','book','purple bottle','petri dish','flask','beaker','test tube','bottle'][i%12] if i<12 else ('laboratory glassware or prop')
        a=save(canvas(im,24,24),ROOT/'item_library'/'converted'/'mangrove_lab'/(id+'.png'))
        records.append({'id':id,'description':desc,'category':'laboratory_prop','tags':['laboratory','science','chemistry']+desc.split(),'status':'unused','source':'mad-professor-v4.0.zip','source_sha256':sha(src/'mad-professor-v4.0.zip'),'artist':'Ian Skelskey','license':'Custom game-use license; no unchanged asset redistribution','ai_generated':False,'source_box':[x,y,x+22,y+22],'assets':{'icon':a}})
# Validate every output file against recorded checksum and GBA-index constraints.
for r in records:
    for a in r['assets'].values():
        p=out/a['path']; assert sha(p)==a['sha256'];im=Image.open(p);assert im.mode=='P' and im.info['transparency']==0 and max(im.getdata())<=15
(ROOT/'catalog.json').write_text(json.dumps(records,indent=2)+'\n')
(ROOT/'CATALOG.md').write_text('# Patina developer-only asset library\n\nAll records describe converted candidates, not installed engine assets. Search by ID, description, tags, category or source in catalog.json. Descriptions inferred from source art; no official identities implied.\n\n| ID | Category | Description | Status |\n|---|---|---|---|\n'+'\n'.join(f"| {r['id']} | {r['category']} | {r['description']} | {r['status']} |" for r in records)+'\n')
(ROOT/'PROVENANCE.md').write_text('''# Source notices\n\n- Screen Smith: https://screensmith.itch.io/ — Forest NPCs, Miners & Construction, Townspeople, Townspeople 2, Water NPCs. Source artwork is AI-generated using Retro Diffusion; attribution and AI disclosure retained; CC0 per source notices previously reviewed.\n- Openmon Item Icons: Screen Smith publisher, commissioned artwork, CC0; original individual illustrator credit not identified from upload.\n- Ian Skelskey: https://ianskelskey.itch.io/mad-professor — Mad Professor v4.0, custom game-use license, no unchanged redistribution. Converted derivatives only; original ZIP not included.\n- Conversion: crop, frame ordering, padding, resizing where needed, GBA BGR555 palette reduction and index-zero transparency. External source terms remain applicable; Patina CC0 dedication does not override them.\n''')
# Compact visual reference of actual converted art, with stable ID labels.
for category_name,subset in [('trainers',[r for r in records if 'front' in r['assets']]),('items',[r for r in records if 'icon' in r['assets']])]:
    cols=8; cw=150 if category_name=='trainers' else 120;ch=88 if category_name=='trainers' else 52
    sheet=Image.new('RGB',(cols*cw,((len(subset)+cols-1)//cols)*ch),(208,208,208));draw=ImageDraw.Draw(sheet)
    for i,r in enumerate(subset):
        x=i%cols*cw;y=i//cols*ch;img=Image.open(out/r['assets']['front' if category_name=='trainers' else 'icon']['path']).convert('RGBA');sheet.paste(img,(x+(cw-img.width)//2,y),img);draw.text((x+3,y+ch-15),r['id'].replace('screensmith_','ss_'),fill=(0,0,0))
    dest=ROOT/'contact_sheets'/f'{category_name}.png';dest.parent.mkdir(exist_ok=True);sheet.save(dest)
print(collections.Counter('trainer' if 'front' in r['assets'] else r['category'] for r in records),sum(len(r['assets']) for r in records),'indexed PNG files')
