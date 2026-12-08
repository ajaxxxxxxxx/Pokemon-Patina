#!/usr/bin/env python3
"""Convert approved PansyGum/WolfPP assets; no network or gameplay changes."""
from pathlib import Path
import re, json, colorsys
from PIL import Image
ROOT=Path(__file__).resolve().parents[1]
E=ROOT/"engine"
SRC=ROOT/"assets/pokemon_library/Fakemon Festival Pack/PansyGum"
def load(p):
    im=Image.open(p).convert("RGBA")
    # Source PNGs may use a transparent palette index; never erase opaque black outlines.
    if im.getchannel("A").getextrema()==(255,255):
        raise ValueError(f"Missing source transparency: {p}")
    return im
def fit(im,size=64):
    # Original artwork is sometimes integer-upscaled. Recover its pixel grid
    # before fitting rather than sampling an arbitrarily cropped high-res sprite.
    from math import gcd
    from functools import reduce
    alpha=im.getchannel("A").point(lambda a: 255 if a>=128 else 0)
    im.putalpha(alpha)
    # Transparent RGB values are irrelevant to grid detection.
    clean=Image.new("RGBA",im.size)
    clean.paste(im,mask=alpha)
    im=clean
    bounds=alpha.getbbox()
    assert bounds, "Empty source sprite"
    im=im.crop(bounds)
    runs=[]
    for horizontal in (True,False):
        a,b=im.size if horizontal else im.size[::-1]
        for j in range(b):
            row=[im.getpixel((i,j) if horizontal else (j,i)) for i in range(a)]
            starts=[0]+[i for i in range(1,a) if row[i]!=row[i-1]]+[a]
            runs.extend(y-x for x,y in zip(starts,starts[1:]))
    factor=reduce(gcd,runs)
    original=im.size
    if factor>1:
        im=im.resize((im.width//factor,im.height//factor),Image.Resampling.NEAREST)
    # At least two transparent pixels on every battle-frame edge.
    margin=2 if size==64 else 1
    im.thumbnail((size-2*margin,size-2*margin),Image.Resampling.NEAREST)
    out=Image.new("RGBA",(size,size))
    out.paste(im,((size-im.width)//2,size-margin-im.height))
    l,t,r,b=out.getchannel("A").getbbox()
    assert min(l,t,size-r,size-b)>=margin
    print(f"fit: source bounds={original}, pixel grid={factor}, output bounds={(l,t,r,b)}")
    return out
def gba(c): return tuple(round(round(v*31/255)*255/31) for v in c)
def palette(images, preserve_outline=False):
    pixels=[gba(p[:3]) for im in images for p in im.getdata() if p[3]>=128]
    assert pixels
    sample=Image.new("RGB",(len(pixels),1));sample.putdata(pixels)
    if preserve_outline:
        # Keep the darkest source outline separate from adjacent blue-gray shadows.
        dark=min(pixels,key=lambda c:sum(c))
        rest=[c for c in pixels if c!=dark]
        sample=Image.new('RGB',(len(rest),1));sample.putdata(rest)
    # Keep original GBA-rounded colors exactly when they already fit.
    unique=list(dict.fromkeys(sample.getdata()))
    budget=14 if preserve_outline else 15
    if len(unique)<=budget:
        colors=([dark] if preserve_outline else [])+unique
        return [(0,0,0)]+colors+[(0,0,0)]*(15-len(colors))
    q=sample.quantize(colors=budget,dither=Image.Dither.NONE)
    p=q.getpalette()
    colors=[gba(tuple(p[i*3:i*3+3])) for i in sorted(set(q.getdata()))]
    if preserve_outline: colors=[dark]+colors
    return [(0,0,0)]+colors+[(0,0,0)]*(15-len(colors))
def indexed(im,pal):
    out=Image.new("P",im.size);out.putpalette([v for c in pal for v in c])
    def near(c):return min(range(1,16),key=lambda i:sum((a-b)**2 for a,b in zip(c,pal[i])))
    out.putdata([near(gba(p[:3])) if p[3]>=128 else 0 for p in im.getdata()])
    return out
def save(im,path):
    im.save(path,bits=4,transparency=0)
    with Image.open(path) as q:
        assert q.mode=="P" and max(q.getdata())<16 and q.info.get("transparency")==0
def palfile(path,p):
    path.write_text("JASC-PAL\n0100\n16\n"+"".join("%d %d %d\n"%c for c in p))
def shiny(pal,name):
    result=[pal[0]]
    for c in pal[1:]:
        h,s,v=colorsys.rgb_to_hsv(*(x/255 for x in c))
        if name=="Zephyreon":
            if s>.18 and .30<h<.62: h=.80; s=min(s,.55)
            elif s<=.18 and v>.55: h=.76; s=max(s,.16 if v>.85 else .23)
        else:
            if .48<h<.78 and s>.09: h=.08;s=min(.65,s+.20)
        result.append(gba(tuple(round(x*255) for x in colorsys.hsv_to_rgb(h,s,v))))
    assert result!=pal
    return result
def sheet(frames,pal):
    w,h=frames[0].size
    out=Image.new("P",(w*len(frames),h));out.putpalette([v for c in pal for v in c])
    for i,f in enumerate(frames):out.paste(indexed(f,pal),(i*w,0))
    return out
def main():
    species=E/"src/data/pokemon/species_info/patina_families.h"
    graphics=E/"src/data/graphics/pokemon.h"
    followers=E/"src/data/object_events/object_event_pic_tables_followers.h"
    s=species.read_text();g=graphics.read_text();f=followers.read_text()
    marker="// PATINA PANSYGUM ASSETS"
    g=re.sub(r"\n// PATINA PANSYGUM ASSETS BEGIN[\s\S]*?// PATINA PANSYGUM ASSETS END\n?","\n",g)
    f=re.sub(r"\n// PATINA PANSYGUM FOLLOWERS BEGIN[\s\S]*?// PATINA PANSYGUM FOLLOWERS END\n?","\n",f)
    decl=[];tables=[];report=[]
    icons=[]
    for i in range(6):
        p=(E/f"graphics/pokemon/icon_palettes/pal{i}.pal").read_text().splitlines()
        assert p[:3]==["JASC-PAL","0100","16"]
        icons.append([tuple(map(int,x.split())) for x in p[3:]])
    for name,original,frontfile in [("Zephyreon","Nimbeon","(eevee)Nimbeon.png"),("Ferreon","Titaneon","(eevee) Titaneon.png")]:
        folder=E/"graphics/pokemon"/name.lower();folder.mkdir(parents=True,exist_ok=True)
        front=fit(load(SRC/"Battlers"/frontfile));back=fit(load(SRC/"Battlers"/f"(eevee) {original}B.png"))
        p=palette([front,back],preserve_outline=True);sh=shiny(p,name)
        fr=indexed(front,p);out=Image.new("P",(64,128));out.putpalette(fr.getpalette());out.paste(fr,(0,0));out.paste(fr,(0,64))
        save(out,folder/"anim_front.png");save(indexed(back,p),folder/"back.png")
        palfile(folder/"normal.pal",p);palfile(folder/"shiny.pal",sh)
        ow=load(SRC/"Characters"/f"ow_{original.lower()}.png")
        assert ow.width%4==0 and ow.height%4==0
        w,h=ow.width//4,ow.height//4
        # RPG Maker down,left,right,up; Emerald down,up,side; first and second walking poses.
        def cell(row,col):
            im=ow.crop((col*w,row*h,(col+1)*w,(row+1)*h))
            return fit(im,32)
        frames=[cell(row,col) for row in (0,3,1) for col in (0,1)]
        op=palette(frames);osp=shiny(op,name)
        save(sheet(frames,op),folder/"overworld.png")
        palfile(folder/"overworld_normal.pal",op);palfile(folder/"overworld_shiny.pal",osp)
        # Derive party icon from the artist's dedicated overworld sprite, not battler.
        iconframes=[cell(0,0),cell(0,1)]
        def error(pal):
            return sum(min(sum((a-b)**2 for a,b in zip(px[:3],c)) for c in pal[1:]) for im in iconframes for px in im.getdata() if px[3]>=128)
        idx=min(range(6),key=lambda i:error(icons[i]))
        ip=icons[idx];ic=Image.new("P",(32,64));ic.putpalette([v for c in ip for v in c])
        for i,im in enumerate(iconframes):ic.paste(indexed(im,ip),(0,32*i))
        save(ic,folder/"icon.png")
        path=f"graphics/pokemon/{name.lower()}/"
        for prefix,typ,file,ext,macro in [
            ("gMonFrontPic","u32","anim_front.png",".4bpp.smol","INCGFX_U32"),
            ("gMonBackPic","u32","back.png",".4bpp.smol","INCGFX_U32"),
            ("gMonPalette","u16","normal.pal",".gbapal","INCGFX_U16"),
            ("gMonShinyPalette","u16","shiny.pal",".gbapal","INCGFX_U16"),
            ("gMonIcon","u8","icon.png",".4bpp.rlfast","INCGFX_U8")]:
            decl.append(f'const {typ} {prefix}_{name}[] = {macro}("{path}{file}", "{ext}");')
        decl.extend(["#if OW_POKEMON_OBJECT_EVENTS",f'const u32 gObjectEventPic_{name}[] = INCGFX_COMP("{path}overworld.png", ".4bpp", "-mwidth 4 -mheight 4");',
            "#if OW_PKMN_OBJECTS_SHARE_PALETTES == FALSE",
            f'const u16 gOverworldPalette_{name}[] = INCGFX_U16("{path}overworld_normal.pal", ".gbapal");',
            f'const u16 gShinyOverworldPalette_{name}[] = INCGFX_U16("{path}overworld_shiny.pal", ".gbapal");',"#endif","#endif"])
        tables.append(f"static const struct SpriteFrameImage sPicTable_{name}[] = {{\n    overworld_ascending_frames(gObjectEventPic_{name}, 4, 4),\n}};")
        m=re.search(r"(?m)^    \[SPECIES_"+name.upper()+r"\] =[\s\S]*?^    },",s);assert m
        b=m[0]
        b=re.sub(r"(?m)^#if P_GENDER_DIFFERENCES && !P_GBA_STYLE_SPECIES_GFX\n[\s\S]*?^#endif[^\n]*\n","",b)
        b=re.sub(r"(?m)^        OVERWORLD_FEMALE\([\s\S]*?^        \)\n","",b)
        for field,value in {"frontPic":"gMonFrontPic_"+name,"backPic":"gMonBackPic_"+name,"palette":"gMonPalette_"+name,"shinyPalette":"gMonShinyPalette_"+name,"iconSprite":"gMonIcon_"+name,"iconPalIndex":str(idx),"frontPicSize":"MON_COORDS_SIZE(64, 64)","backPicSize":"MON_COORDS_SIZE(64, 64)","frontPicYOffset":"0","backPicYOffset":"0"}.items():
            b,n=re.subn(r"(?m)^        \."+field+r" = [^\n]+",f"        .{field} = {value},",b);assert n==1,field
        b=re.sub(r"(?m)^        \.frontAnimFrames = ANIM_FRAMES\([\s\S]*?^        \),","        .frontAnimFrames = sAnims_SingleFramePlaceHolder,",b)
        b=b.replace("sPicTable_Eevee,","sPicTable_"+name+",").replace("gOverworldPalette_Eevee,","gOverworldPalette_"+name+",").replace("gShinyOverworldPalette_Eevee\n","gShinyOverworldPalette_"+name+"\n")
        s=s.replace(m[0],b,1)
        report.append({"species":name,"source":original,"icon_palette":idx,"battle_size":[64,64],"overworld_size":[192,32]})
    species.write_text(s)
    graphics.write_text(g.rstrip()+"\n\n"+marker+" BEGIN\n"+"\n".join(decl)+"\n"+marker+" END\n")
    followers.write_text(f.rstrip()+"\n\n// PATINA PANSYGUM FOLLOWERS BEGIN\n#if OW_POKEMON_OBJECT_EVENTS\n"+"\n".join(tables)+"\n#endif\n// PATINA PANSYGUM FOLLOWERS END\n")
    credits=ROOT/"design-notes/credits.txt"
    c=credits.read_text();c=re.sub(r"\nPANSYGUM EEVEELUTIONS BEGIN[\s\S]*?PANSYGUM EEVEELUTIONS END\n?","\n",c)
    credits.write_text(c.rstrip()+"\n\nPANSYGUM EEVEELUTIONS BEGIN\nAssets: Nimbeon (Zephyreon), Titaneon (Ferreon), front/back battle sprites and overworld frames.\nBattle sprites: PansyGum (PansyGumPKMN); original designs anonymous, sourced from a purported Sword/Shield leak (hoax). Overworld sprites: WolfPP.\nSource: Fakemon Festival Pack, https://eeveeexpo.com/resources/654/ ; assets/pokemon_library/Fakemon Festival Pack/PansyGum/Credits.txt\nModifications: crop, nearest-neighbor fit, shared indexed GBA palettes, new shiny recolors, static front frame duplication, overworld frame rearrangement, party icons derived from overworld sprites. No blanket redistribution license asserted.\nPANSYGUM EEVEELUTIONS END\n")
    catalog=ROOT/"assets/catalog.json";a=json.loads(catalog.read_text())
    for r in a:
        if r.get("artist")=="PansyGum":
            for name,original in [("Zephyreon","Nimbeon"),("Ferreon","Titaneon")]:
                if original.lower() in r["description"].lower():
                    r["status"]="used";r["used_for"]=name
    catalog.write_text(json.dumps(a,indent=2,ensure_ascii=False)+"\n")
    print(json.dumps(report,indent=2))
if __name__=="__main__":main()
