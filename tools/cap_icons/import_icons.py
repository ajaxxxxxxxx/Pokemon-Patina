#!/usr/bin/env python3
"""Import authentic Showdown menu icons only; never consume battle sprites."""
import argparse
import hashlib
import io
import json
import re
import urllib.request
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine"
HERE = Path(__file__).resolve().parent
URL = "https://play.pokemonshowdown.com/sprites/pokemonicons-sheet.png?v22"
INDEX_SOURCE = "https://github.com/smogon/pokemon-showdown-client/blob/815e2eb90fc6b31e3993a6a4018ddcb0763c84a5/play.pokemonshowdown.com/src/battle-dex-data.ts"
INDEX = json.loads((HERE / "icon_indices.json").read_text())

def convert(cell, palettes, allow_resize=False):
    rgba = cell.convert("RGBA")
    bounds = rgba.getchannel("A").getbbox()
    if not bounds:
        raise ValueError("empty icon")
    cropped = rgba.crop(bounds)
    w, h = cropped.size
    if w > 32 or h > 32:
        if not allow_resize:
            raise ValueError(f"original artwork {w}x{h} exceeds 32x32; no scaling")
        # Chuggalong is wider than the GBA canvas; preserve aspect ratio and pixel edges.
        cropped.thumbnail((32, 32), Image.Resampling.NEAREST)
        w, h = cropped.size
    pixels = list(cropped.getdata())
    def nearest(c, pal):
        return min(range(1, 16), key=lambda i: sum((a-b)**2 for a,b in zip(c[:3],pal[i])))
    def error(pal):
        return sum(sum((a-b)**2 for a,b in zip(c[:3],pal[nearest(c,pal)])) for c in pixels if c[3]>=128)
    idx = min(range(len(palettes)), key=lambda i:error(palettes[i]))
    pal = palettes[idx]
    frame = Image.new("P",(w,h))
    frame.putpalette([v for c in pal for v in c])
    frame.putdata([nearest(c,pal) if c[3]>=128 else 0 for c in pixels])
    out = Image.new("P",(32,64))
    out.putpalette(frame.getpalette())
    for y in (0,32):
        out.paste(frame,((32-w)//2,y+32-h))
    assert out.crop((0,0,32,32)).tobytes()==out.crop((0,32,32,64)).tobytes()
    buf=io.BytesIO()
    out.save(buf,format="PNG",bits=4,transparency=0)
    return buf.getvalue(),idx,(w,h)

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--apply",action="store_true")
    args=parser.parse_args()
    req=urllib.request.Request(URL,headers={"User-Agent":"Patina-CAP-icon-importer"})
    with urllib.request.urlopen(req,timeout=60) as r:
        raw=r.read()
    sheet=Image.open(io.BytesIO(raw)).convert("RGBA")
    if sheet.width!=480 or sheet.height < (max(INDEX.values())//12+1)*30:
        raise ValueError(f"unexpected Showdown icon sheet dimensions {sheet.size}")
    palettes=[]
    for i in range(6):
        p=ENGINE/f"graphics/pokemon/icon_palettes/pal{i}.pal"
        rows=p.read_text().splitlines()
        assert rows[:3]==["JASC-PAL","0100","16"]
        palettes.append([tuple(map(int,l.split())) for l in rows[3:]])
    species=ENGINE/"src/data/pokemon/species_info/cap_families.h"
    graphics=ENGINE/"src/data/graphics/cap_pokemon.h"
    s=species.read_text()
    g=graphics.read_text()
    # Replace only the icon declaration section on repeat runs.
    g=re.sub(r"\n// CAP MENU ICONS BEGIN\n[\s\S]*?// CAP MENU ICONS END\n?","\n",g)
    decl=[]
    output={}
    report={"sheet":URL,"sha256":hashlib.sha256(raw).hexdigest(),"index_source":INDEX_SOURCE,"imported":[],"skipped":[]}
    for name,num in INDEX.items():
        ident=name.upper().replace("-","_")
        match=re.search(r"(?m)^    \[SPECIES_"+ident+r"\] =[\s\S]*?^    },",s)
        if not match:
            report["skipped"].append({"species":name,"reason":"not implemented"});continue
        block=match[0]
        token=re.search(r"\.frontPic = gMonFrontPic_(\w+),",block)[1]
        x=(num%12)*40
        y=(num//12)*30
        try:
            image,pal,size=convert(sheet.crop((x,y,x+40,y+30)),palettes,allow_resize=(name=="chuggalong"))
        except ValueError as e:
            report["skipped"].append({"species":name,"reason":str(e)})
            # Keep prior icon if present, including its declaration.
            if re.search(r"\.iconSprite = gMonIcon_"+token+r",",block):
                raise ValueError("previously imported icon no longer convertible: "+name)
            continue
        folder="crucibelle/mega" if name=="crucibelle-mega" else name
        path=f"graphics/pokemon/{folder}/icon.png"
        output[ENGINE/path]=image
        decl.append(f'const u8 gMonIcon_{token}[] = INCGFX_U8("{path}", ".4bpp");')
        updated,n=re.subn(r"\.iconSprite = [^,\n]+,",f".iconSprite = gMonIcon_{token},",block)
        assert n==1
        updated,n=re.subn(r"\.iconPalIndex = [^,\n]+,",f".iconPalIndex = {pal},",updated)
        assert n==1
        s=s.replace(block,updated,1)
        report["imported"].append({"species":name,"index":num,"dimensions":size,"palette":pal,"path":path,"resize_allowed":name=="chuggalong"})
    if not output:
        raise ValueError("no icons imported")
    g=g.rstrip()+"\n\n// CAP MENU ICONS BEGIN\n"+"\n".join(decl)+"\n// CAP MENU ICONS END\n"
    output[species]=s.encode()
    output[graphics]=g.encode()
    reportpath=HERE/".work"/"icon-report.json"
    reportpath.parent.mkdir(parents=True,exist_ok=True)
    reportpath.write_text(json.dumps(report,indent=2)+"\n")
    if args.apply:
        for path,data in output.items():
            path.parent.mkdir(parents=True,exist_ok=True)
            path.write_bytes(data)
    print(json.dumps(report,indent=2))

if __name__=="__main__":
    main()
