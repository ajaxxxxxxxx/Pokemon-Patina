"""Export one catalog of the actual regional battle graphics referenced by the engine."""
import json, re
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
from generate import read_pal

engine=Path("engine")
out=Path("regional-catalog")
out.mkdir(exist_ok=True)
recipes=json.loads(Path("tools/patina_palette/approved.json").read_text())["characters"]
gfx=(engine/"src/data/graphics/pokemon.h").read_text()
symbols={}
for symbol,path in re.findall(r'\b(gMon\w+)\[\]\s*=\s*INCGFX_\w+\("([^"]+)"',gfx):
    if "_gba." not in path:
        symbols.setdefault(symbol,path)
blocks={}
for p in (engine/"src/data/pokemon/species_info").glob("*_families.h"):
    for m in re.finditer(r'^    \[(SPECIES_[A-Z0-9_]+)\] =\s*\{.*?^    \},',p.read_text(),re.M|re.S):
        blocks[m[1]]=m[0]
extras=[dict(id=n.lower(),species="SPECIES_"+n.upper()+"_PATINA") for n in ["Tentacool","Tentacruel"]]
entries=recipes+extras
expected={s for s,b in blocks.items() if ".isPatinianForm = TRUE" in b and s!="SPECIES_CELEBI_PATINA"}|{"SPECIES_CAUSTOLA"}
assert {r["species"] for r in entries}==expected, (expected-{r["species"] for r in entries})
def field(block,key):
    return re.search(r'\.'+key+r'\s*=\s*(gMon\w+)',block)[1]
def get_sprite(pic,pal):
    with Image.open(engine/symbols[pic]) as original:
        im=original.crop((0,0,64,64))
        assert im.mode=="P" and max(im.getdata())<=15
        colors=read_pal(engine/symbols[pal])
        im.putpalette([v for c in colors for v in c]+[0]*720)
        im.info["transparency"]=0
        return im.convert("RGBA").resize((192,192),Image.Resampling.NEAREST)
def prettify(s): return s.replace("_"," ").title()
records=[]
for r in entries:
    block=blocks[r["species"]]
    name=re.search(r'\.speciesName\s*=\s*_\("([^"]+)"\)',block)[1]
    suffix={"shellos-west":"West Sea","shellos-east":"East Sea","gastrodon-west":"West Sea","gastrodon-east":"East Sea","shuckle-male":"Male","shuckle-female":"Female","dudunsparce":"Two-Segment"}.get(r["id"])
    if r["id"].endswith("-mega"): name="Mega "+name
    if suffix: name+=" · "+suffix
    types=list(dict.fromkeys(prettify(t) for t in re.findall(r'TYPE_([A-Z_]+)',re.search(r'\.types\s*=\s*([^\n]+)',block)[1])))
    abilities=re.findall(r'ABILITY_([A-Z_]+)',re.search(r'\.abilities\s*=\s*\{([^}]+)',block)[1])
    regular=list(dict.fromkeys(prettify(a) for a in abilities[:2] if a!="NONE"))
    hidden=prettify(abilities[2]) if len(abilities)>2 and abilities[2]!="NONE" and abilities[2] not in abilities[:2] else None
    female=r.get("gender")=="female"
    keys=["paletteFemale","shinyPaletteFemale"] if female else ["palette","shinyPalette"]
    pics=[field(block,"frontPic"),field(block,"backPic")]
    pals=[field(block,k) for k in keys]
    records.append(dict(name=name,id=r["id"],species=r["species"],types=types,regular=regular,hidden=hidden,pics=pics,pals=pals))
# National dex order, with regional special forms alongside their base species.
# Use explicit family ordering rather than parsing symbolic dex numbers.
order="beedrill beedrill-mega ekans arbok sandshrew sandslash bellsprout weepinbell victreebel tentacool tentacruel grimer muk shellder cloyster horsea seadra kingdra staryu starmie shuckle-male shuckle-female girafarig farigiraf dunsparce dudunsparce sneasel sneasler corsola caustola houndour houndoom houndoom-mega shellos-west gastrodon-west shellos-east gastrodon-east finneon lumineon carnivine purrloin liepard heatmor".split()
assert set(order)=={r["id"] for r in records}
records.sort(key=lambda r:order.index(r["id"]))
fontpath="/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
boldpath="/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
def font(sz,bold=False): return ImageFont.truetype(boldpath if bold else fontpath,sz)
cols=3; cw=840; ch=322; margin=28; top=140; rows=(len(records)+cols-1)//cols
sheet=Image.new("RGB",(cols*cw+margin*2,top+rows*ch+margin),(18,25,31))
d=ImageDraw.Draw(sheet)
d.text((margin,24),"POKÉMON PATINA  /  REGIONAL FIELD GUIDE",font=font(46,True),fill="#F5F1DE")
d.text((margin,87),f"{len(records)} form entries  •  Engine battle assets  •  HA = Hidden Ability  •  Default graphics style",font=font(23),fill="#B7C5C8")
for i,r in enumerate(records):
    x=margin+(i%cols)*cw; y=top+(i//cols)*ch
    d.rounded_rectangle((x+5,y+5,x+cw-7,y+ch-7),radius=14,fill="#F4F1E8")
    d.text((x+20,y+15),r["name"],font=font(29,True),fill="#162A31")
    d.text((x+20,y+53)," / ".join(r["types"]).upper(),font=font(19,True),fill="#71611B" if "Acid" in r["types"] else "#236E85")
    ab="  •  ".join(r["regular"])+("  |  HA: "+r["hidden"] if r["hidden"] else "")
    fs=20
    while d.textlength(ab,font=font(fs))>cw-40: fs-=1
    d.text((x+20,y+79),ab,font=font(fs),fill="#34434A")
    for j,(pic,pal) in enumerate((p,q) for q in r["pals"] for p in r["pics"]):
        sx=x+17+j*202; sy=y+100
        d.rounded_rectangle((sx,sy,sx+195,sy+192),radius=8,fill="#E2E6DE" if j<2 else "#E7E2EF")
        im=get_sprite(pic,pal)
        sheet.paste(im,(sx+1,sy),im)
        label=["Normal front","Normal rear","Shiny front","Shiny rear"][j]
        d.text((sx+97,y+295),label,font=font(15),anchor="mt",fill="#33434B")
sheet.save(out/"patina-regional-sprites.png",optimize=True)
(out/"catalog.json").write_text(json.dumps(records,indent=2))
print(f"Rendered {len(records)} entries, {len(records)*4} battle views")
