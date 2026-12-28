#!/usr/bin/env python3
"""Patina developer-only CAP importer. Run from any directory."""
import argparse
import collections
import io
import json
import re
import urllib.request
import urllib.error
from pathlib import Path
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
ENGINE = ROOT / "engine"
WORK = HERE / ".work"
MANIFEST = json.loads((HERE / "manifest.json").read_text())
RAW = "https://raw.githubusercontent.com/"
def fetch(repo, rev, path):
    url = RAW + repo + "/" + rev + "/" + path
    cache = WORK / repo / rev / path
    if not cache.exists():
        req = urllib.request.Request(url, headers={"User-Agent": "Patina-CAP-importer"})
        with urllib.request.urlopen(req, timeout=60) as response:
            data = response.read()
        cache.parent.mkdir(parents=True, exist_ok=True)
        cache.write_bytes(data)
    return cache.read_bytes(), url

def block(source, name):
    match = re.search(r"\n\t" + re.escape(name) + r": (\{[\s\S]*?\n\t\}),", source)
    if not match:
        raise ValueError("missing upstream entry " + name)
    return match[1]

def strip_inherited_form_metadata(block):
    return re.sub(r"(?m)^        \.(?:formSpeciesIdTable|formChangeTable|isMegaEvolution) = [^\n]+\n", "", block)

def species_data(source, name):
    s = re.sub(r"([,{]\s*)([A-Za-z][A-Za-z0-9]*|\d+):", r'\1"\2":', block(source, name))
    return json.loads(re.sub(r",\s*([}\]])", r"\1", s))

def symbol(name):
    return re.sub(r"[^A-Z0-9]+", "_", name.upper())

def cblock(source, name):
    return re.search(r"    \[SPECIES_" + symbol(name) + r"\] =[\s\S]*?\n    },", source)

def load_sprite(name, suffix):
    repo = "smogon/sprites"
    rev = MANIFEST["sprites_revision"]
    for ext in ("png", "gif"):
        path = "src/sprites/gen5/s" + name + suffix + "." + ext
        try:
            raw, url = fetch(repo, rev, path)
            with Image.open(io.BytesIO(raw)) as im:
                return im.convert("RGBA"), url
        except urllib.error.HTTPError as e:
            if e.code != 404:
                raise
    directories={"":"gen5","-b":"gen5-back","-s":"gen5-shiny","-b-s":"gen5-back-shiny"}
    directory=directories[suffix]
    url="https://play.pokemonshowdown.com/sprites/"+directory+"/"+name+".png"
    cache=WORK/"showdown-published"/directory/(name+".png")
    if not cache.exists():
        req=urllib.request.Request(url,headers={"User-Agent":"Patina-CAP-importer"})
        with urllib.request.urlopen(req,timeout=60) as response:
            raw=response.read()
        with Image.open(io.BytesIO(raw)) as im:
            if im.format!="PNG": raise ValueError("published sprite is not PNG")
            im.verify()
        cache.parent.mkdir(parents=True,exist_ok=True)
        cache.write_bytes(raw)
    with Image.open(cache) as im:
        return im.convert("RGBA"),url

def align_pair(normal, shiny):
    # Align independently cropped sprites, not their original transparent margins.
    def crop(im):
        mask = im.getchannel("A").point(lambda a: 255 if a >= 128 else 0)
        bounds = mask.getbbox()
        if not bounds:
            raise ValueError("empty sprite")
        return im.crop(bounds)
    a,b = crop(normal),crop(shiny)
    w,h = a.size
    scale = min(1,64/w,64/h)
    size = (max(1,int(w*scale)),max(1,int(h*scale)))
    # Preserve normal geometry; use the shiny artwork as a color reference.
    # Minor pose differences are handled by learning a dominant color mapping.
    result=[]
    for im in (a,b):
        im=im.resize(size,Image.Resampling.NEAREST)
        canvas=Image.new("RGBA",(64,64))
        canvas.paste(im,((64-size[0])//2,64-size[1]))
        result.append(canvas)
    return result

def convert(images):
    normal_counts=collections.Counter()
    shiny_counts=collections.Counter()
    votes=collections.defaultdict(collections.Counter)
    def gba(rgb):
        return tuple(round(round(v*31/255)*255/31) for v in rgb)
    for a,b in images:
        for p,q in zip(a.getdata(),b.getdata()):
            if p[3]>=128:
                color=gba(p[:3])
                normal_counts[color]+=1
                if q[3]>=128:
                    votes[color][gba(q[:3])]+=1
            if q[3]>=128:
                shiny_counts[gba(q[:3])]+=1
    if not normal_counts or not shiny_counts:
        raise ValueError("empty sprite pair")
    # Quantize the normal colors jointly across front/back, weighted by use.
    pixels=[c for c,n in normal_counts.items() for _ in range(n)]
    sample=Image.new("RGB",(len(pixels),1))
    sample.putdata(pixels)
    quant=sample.quantize(colors=15,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
    palette=quant.getpalette()
    chosen=[tuple(palette[i*3:i*3+3]) for i in sorted(set(quant.getdata()))]
    def dist(a,b): return sum((x-y)**2 for x,y in zip(a,b))
    lookup={c:min(range(len(chosen)),key=lambda i:dist(c,chosen[i]))+1 for c in normal_counts}
    grouped=collections.defaultdict(collections.Counter)
    for c,counts in votes.items():
        grouped[lookup[c]].update(counts)
    shiny=[]
    for i,c in enumerate(chosen,1):
        shiny.append(grouped[i].most_common(1)[0][0] if grouped[i] else min(shiny_counts,key=lambda q:dist(c,q)))
    palettes=[[(0,0,0)]+chosen,[(0,0,0)]+shiny]
    for p in palettes:p.extend([(0,0,0)]*(16-len(p)))
    result=[]
    for a,b in images:
        im=Image.new("P",(64,64))
        im.putpalette([v for p in palettes[0] for v in p])
        im.putdata([lookup[gba(p[:3])] if p[3]>=128 else 0 for p in a.getdata()])
        result.append(im)
    return result,palettes,len(normal_counts)

def png(im):
    out = io.BytesIO()
    im.save(out, format="PNG", bits=4, transparency=0)
    return out.getvalue()

def pal(colors):
    return ("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n"%p for p in colors)).encode()

def learnsets(source, name, moves):
    rows = re.findall(r'^\s+([a-z0-9]+): \[([^\]]+)\],', block(source,name), re.M)
    rows = [(key,json.loads("["+s+"]")) for key,s in rows]
    gen = max(int(s[0]) for _,ss in rows for s in ss)
    levels, teach, egg, missing = [],set(),set(),[]
    for key, ss in rows:
        if key not in moves:
            missing.append(key); continue
        m = moves[key]
        for s in ss:
            if re.fullmatch(str(gen)+r"L\d+",s):
                levels.append((int(s[2:]),m))
        if any(re.fullmatch(r"\d[MT]",s) for s in ss): teach.add(m)
        if any(re.fullmatch(r"\dE",s) for s in ss): egg.add(m)
    if not levels: raise ValueError("empty level-up list")
    return sorted(levels),sorted(teach),sorted(egg),missing

def replace_field(b, field, value):
    # SpeciesInfo fields are indented eight spaces; nested overworld fields are not.
    b,n = re.subn(r"(?m)^        \."+re.escape(field)+r" = [^\n]+", lambda _: "        ."+field+" = "+value+",",b)
    if n!=1: raise ValueError("expected one field "+field)
    return b

def insert_cap_dex_entry(nat, ident):
    # The final Patina original remains the National Dex count sentinel.
    boundary = "\n    // Patina originals\n"
    if nat.count(boundary) != 1:
        raise ValueError("missing or ambiguous Patina originals section")
    entry = f"    NATIONAL_DEX_{ident},\n"
    if entry in nat:
        raise ValueError("duplicate National Dex entry " + ident)
    return nat.replace(boundary, entry + boundary)

def prepare(name, dex, learns):
    if name not in MANIFEST["approved"]:
        raise ValueError("species not approved: "+name)
    attribution = json.loads((HERE / "attribution.json").read_text()).get(name, {})
    # Missing individual categories are permitted; retain sourced credits only.
    if not attribution.get("sources"):
        raise ValueError("CAP attribution sources missing for "+name)
    data = species_data(dex,name.replace("-", ""))
    mega = data.get("forme") == "Mega"
    base_name = data.get("baseSpecies", name).lower()
    base_ident = symbol(base_name)
    ident = symbol(name)
    path = ENGINE/"src/data/pokemon/species_info/cap_families.h"
    cap = path.read_text()
    speciespath = ENGINE/"include/constants/species.h"
    species = speciespath.read_text()
    dexpath = ENGINE/"include/constants/pokedex.h"
    nat = dexpath.read_text()
    files = {}
    existing = cblock(cap,name)
    if existing:
        b = existing[0]
    else:
        template = cblock(cap,base_name if mega else "crucibelle")
        if not template: raise ValueError("missing CAP template")
        b = template[0].replace("[SPECIES_"+(base_ident if mega else "CRUCIBELLE")+"]", "[SPECIES_"+ident+"]")
        b = re.sub(r"\n        \.evolutions = [^\n]+","",b)
        if "SPECIES_"+ident+"," in species and not mega: raise ValueError("duplicate species constant")
        if "SPECIES_"+ident+"," not in species:
            species = species.replace("    SPECIES_CUSTOM_END,", "    SPECIES_"+ident+",\n    SPECIES_CUSTOM_END,")
        files[speciespath]=species.encode()
        if not mega:
            files[dexpath] = insert_cap_dex_entry(nat, ident).encode()
    for field,key in (("HP","hp"),("Attack","atk"),("Defense","def"),("SpAttack","spa"),("SpDefense","spd"),("Speed","spe")):
        b=replace_field(b,"base"+field,str(data["baseStats"][key]))
    fields={
        "speciesName": '_("'+(data["baseSpecies"] if mega else data["name"])+'")',
        "natDexNum":"NATIONAL_DEX_"+(base_ident if mega else ident),
        "types":"MON_TYPES("+", ".join("TYPE_"+symbol(x) for x in data["types"])+")",
        "abilities":"{ "+", ".join("ABILITY_"+({"MOUNTAINEER": "MAGIC_GUARD"}.get(ability, ability) if name == "syclant" else ability) for ability in (symbol(data["abilities"].get("0") if mega else data["abilities"].get(k,"None")) for k in ("0","1","H")))+" }",
        "eggGroups":"MON_EGG_GROUPS("+", ".join("EGG_GROUP_"+symbol(x) for x in data["eggGroups"])+")",
        "genderRatio":{"F":"MON_FEMALE","M":"MON_MALE","N":"MON_GENDERLESS"}.get(data.get("gender"),"PERCENT_FEMALE("+str(data.get("genderRatio",{}).get("F",.5)*100)+")"),
        "bodyColor":"BODY_COLOR_"+symbol(data["color"]),
        "height":str(round(data["heightm"]*10)),
        "weight":str(round(data["weightkg"]*10)),
        "cryId":"CRY_PORYGON",
    }
    moves={}
    for m in re.findall(r"\b(MOVE_[A-Z0-9_]+)\s*(?:=|,)",(ENGINE/"include/constants/moves.h").read_text()):
        moves.setdefault(m[5:].replace("_","").lower(),m)
    lv,tm,egg,missing=learnsets(learns,base_name if mega else name,moves)
    fields["levelUpLearnset"]="(const struct LevelUpMove[]) { "+", ".join("{ %s, %d }"%(m,l) for l,m in lv)+", { LEVEL_UP_MOVE_END, 0 } }"
    for key,values in (("teachableLearnset",tm),("eggMoveLearnset",egg)):
        fields[key]="(const u16[]) { "+", ".join(values+["MOVE_UNAVAILABLE"])+" }"
    sprites,urls=[],[]
    for suffix in ("","-b"):
        normal,u=load_sprite(name,suffix)
        shiny,v=load_sprite(name,suffix+"-s")
        sprites.append(align_pair(normal,shiny)); urls.extend([u,v])
    (front,back),palettes,count=convert(sprites)
    sheet=Image.new("P",(64,128))
    sheet.putpalette(front.getpalette())
    sheet.paste(front,(0,0)); sheet.paste(front,(0,64))
    folder=ENGINE/"graphics/pokemon/cap"/name
    for filename,content in (("anim_front.png",png(sheet)),("back.png",png(back)),("normal.pal",pal(palettes[0])),("shiny.pal",pal(palettes[1]))):
        files[folder/filename]=content
    token="Cap"+data["name"].replace("-","")
    fields.update(frontPic="gMonFrontPic_"+token,backPic="gMonBackPic_"+token,
                  palette="gMonPalette_"+token,shinyPalette="gMonShinyPalette_"+token,
                  frontAnimFrames="sAnims_SingleFramePlaceHolder",
                  frontPicSize="MON_COORDS_SIZE(64, 64)",backPicSize="MON_COORDS_SIZE(64, 64)")
    for key,value in fields.items(): b=replace_field(b,key,value)
    if name not in ("crucibelle", "crucibelle-mega"):
        b = strip_inherited_form_metadata(b)
    if mega:
        for field,value in (("formSpeciesIdTable","sCapCrucibelleForms"),("formChangeTable","sCapCrucibelleChange"),("isMegaEvolution","TRUE")):
            if re.search(r"(?m)^        \."+field+r" =",b):
                b=replace_field(b,field,value)
            else:
                b=b.replace("\n    },","\n        ."+field+" = "+value+",\n    },")
        b=re.sub(r"\n        \.eggMoveLearnset = [^\n]+","",b)
    cap=cap.replace(existing[0],b) if existing else cap+"\n"+("#if P_MEGA_EVOLUTIONS\n"+b+"\n#endif\n" if mega else b+"\n")
    if mega:
        pre=cblock(cap,base_name)
        if not pre: raise ValueError("missing mega base")
        bb=pre[0]
        for field,value in (("formSpeciesIdTable","sCapCrucibelleForms"),("formChangeTable","sCapCrucibelleChange")):
            if re.search(r"(?m)^        \."+field+r" =",bb):
                bb=replace_field(bb,field,value)
            else:
                bb=bb.replace("\n    },","\n        ."+field+" = "+value+",\n    },")
        cap=cap.replace(pre[0],bb)
    if data.get("prevo"):
        pre=cblock(cap,data["prevo"])
        if not pre: raise ValueError("import pre-evolution first")
        if "evoLevel" in data:
            evo="{EVO_LEVEL, %d, SPECIES_%s}"%(data["evoLevel"],ident)
        elif data.get("evoMove"):
            evo="{EVO_LEVEL, 0, SPECIES_%s, CONDITIONS({IF_KNOWS_MOVE, MOVE_%s})}"%(ident,symbol(data["evoMove"]))
        else: raise ValueError("unsupported evolution")
        prev=re.sub(r"\n        \.evolutions = [^\n]+","",pre[0])
        prev=prev.replace("\n    },","\n        .evolutions = EVOLUTION("+evo+"),\n    },")
        cap=cap.replace(pre[0],prev)
    files[path]=cap.encode()
    gp=ENGINE/"src/data/graphics/cap_pokemon.h"
    g=gp.read_text() if gp.exists() else "// Imported CAP battle graphics.\n"
    marker="// CAP "+name+"\n"
    base="graphics/pokemon/cap/"+name+"/"
    decl=marker+f'const u32 gMonFrontPic_{token}[] = INCGFX_U32("{base}anim_front.png", ".4bpp.smol");\nconst u32 gMonBackPic_{token}[] = INCGFX_U32("{base}back.png", ".4bpp.smol");\nconst u16 gMonPalette_{token}[] = INCGFX_U16("{base}normal.pal", ".gbapal");\nconst u16 gMonShinyPalette_{token}[] = INCGFX_U16("{base}shiny.pal", ".gbapal");\n'
    if marker not in g:g+=decl
    files[gp]=g.encode()
    cp=ENGINE/"src/pokemon.c"
    c=cp.read_text()
    inc='#include "data/graphics/cap_pokemon.h"'
    if inc not in c:
        c=c.replace('#include "data/graphics/pokemon.h"','#include "data/graphics/pokemon.h"\n'+inc)
        files[cp]=c.encode()
    credits=ROOT/"design-notes/credits.txt"
    cr=credits.read_text()
    begin="CAP IMPORT "+name+" BEGIN"
    end="CAP IMPORT "+name+" END"
    note=begin+"\nAsset: "+data["name"]+" battle sprites and species/learnset data\nSource: Smogon Create-A-Pokemon Project / Pokemon Showdown contributors\nProject: https://www.smogon.com/cap/\nUsage terms: https://www.smogon.com/forums/threads/ask-a-simple-question-get-a-simple-answer-cap-v-3-0-read-the-op.3463255/\nCompetitive reference: https://www.smogon.com/dex/sv/pokemon/"+name+"/\n"+ "\n".join("Sprite URL: "+u for u in urls)+"\nData revision: "+MANIFEST["data_revision"]+"\nModifications: crop, nearest-neighbor fit, joint GBA color quantization and dominant shiny color mapping (normal silhouette retained), duplicate static front frame. Icon, cry, footprint and overworld retain engine placeholders.\n"+end
    contributor_lines="\n".join(k+": "+v for k,v in attribution.items() if isinstance(v,str) and v.strip() and "UNVERIFIED" not in v)
    contributor_lines+="\n"+"\n".join("Contributor source: "+u for u in attribution["sources"])
    note=note.replace("\n"+end,"\n"+contributor_lines+"\n"+end)
    cr=re.sub(re.escape(begin)+r"[\s\S]*?"+re.escape(end),lambda _:note,cr) if begin in cr else cr+"\n"+note+"\n"
    files[credits]=cr.encode()
    report={"species":name,"level_moves":len(lv),"teachable":len(tm),"egg_moves":len(egg),"unsupported_moves":missing,"original_normal_colors_gba":count,"palette_reduced":count>15,"files":[str(p.relative_to(ROOT)) for p in files],"placeholder_assets":["icon","cry","footprint","overworld"],"metadata_pending":["catch rate","experience yield","EV yield","growth rate","egg cycles","dex description"]}
    return files,report

def main():
    p=argparse.ArgumentParser()
    p.add_argument("species",nargs="+")
    p.add_argument("--apply",action="store_true")
    args=p.parse_args()
    if len(args.species)!=1:
        p.error("import one species per invocation; commit between invocations")
    name=args.species[0].lower()
    if name not in MANIFEST["approved"]: p.error("not approved")
    rev=MANIFEST["data_revision"]
    dex=fetch("smogon/pokemon-showdown",rev,"data/pokedex.ts")[0].decode()
    learn=fetch("smogon/pokemon-showdown",rev,"data/learnsets.ts")[0].decode()
    files,report=prepare(name,dex,learn)
    target=WORK/"preview"/name
    for path,data in files.items():
        preview=target/path.relative_to(ROOT)
        preview.parent.mkdir(parents=True,exist_ok=True)
        preview.write_bytes(data)
    (target/"report.json").write_text(json.dumps(report,indent=2)+"\n")
    if args.apply:
        for path,data in files.items():
            path.parent.mkdir(parents=True,exist_ok=True)
            path.write_bytes(data)
    print(json.dumps(report,indent=2))
if __name__=="__main__":
    main()
