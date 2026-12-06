"""Stage regional palette imports using shared battle graphics and engine icon palettes."""
import argparse
import json
import re
from pathlib import Path
from PIL import Image
from generate import read_pal, write_pal

def remap_icon(source, target, palettes):
    """Choose the existing engine palette with lowest pixel-weighted RGB error."""
    with Image.open(source) as im:
        if im.mode != "P" or max(im.getdata()) > 15:
            raise ValueError("Expected indexed 4bpp icon")
        pixels = list(im.getdata())
        colors = im.getpalette()
        used = set(pixels) - {0}
        def distance(a,b):
            return sum((x-y)**2 for x,y in zip(a,b))
        def mapping(pal):
            return {i:min(range(1,16), key=lambda j:distance(colors[3*i:3*i+3],pal[j])) for i in used}
        def score(pal):
            m = mapping(pal)
            return sum(distance(colors[3*i:3*i+3],pal[m[i]]) for i in pixels if i)
        idx = min(range(len(palettes)), key=lambda i:score(palettes[i]))
        pal = palettes[idx]
        m = mapping(pal)
        out = Image.new("P",im.size)
        out.putpalette([v for c in pal for v in c]+[0]*720)
        out.putdata([m[i] if i else 0 for i in pixels])
        out.info["transparency"] = 0
        out.save(target)
        return idx, score(pal)

def replace_once(text, old, new):
    if text.count(old) != 1:
        raise ValueError("Expected exactly one match: "+old)
    return text.replace(old,new,1)

def integrate(engine, config, preview):
    root=engine/"graphics/pokemon"
    palettes=[read_pal(root/"icon_palettes"/f"pal{i}.pal") for i in range(6)]
    graphics=engine/"src/data/graphics/pokemon.h"
    gfx=graphics.read_text()
    reports=[]
    for character in config["characters"]:
        for form in character["forms"]:
            rule={**character,**form}
            if rule.get("preview_only", False):
                continue
            species=rule["species"]
            symbol=rule["symbol"]
            family=engine/"src/data/pokemon/species_info"/rule["species_file"]
            source=root/form["source"]
            base=rule.get("base_symbol",symbol.removesuffix("Patina"))
            original=family.read_text()
            match=re.search(r"(?ms)^    \["+re.escape(species)+r"\] =\s*\{.*?^    \},",original)
            if not match:
                raise ValueError("Missing species block: "+species)
            block=match.group()
            if ".isPatinianForm = TRUE" not in block and not (species == "SPECIES_CAUSTOLA" and symbol == "Caustola" and form["source"] == "corsola" and rule.get("asset_prefix") == "caustola"):
                raise ValueError("Refusing nonregional species: "+species)
            asset_prefix = rule.get("asset_prefix", "patina")
            female = rule.get("gender") == "female"
            if female and (species != "SPECIES_SHUCKLE_PATINA" or symbol != "ShucklePatinaF" or form["source"] != "shuckle" or asset_prefix != "patina_female"):
                raise ValueError("Unexpected female graphics target")
            if asset_prefix not in ("patina", "caustola", "patina_female") or (asset_prefix == "caustola" and species != "SPECIES_CAUSTOLA") or (asset_prefix == "patina_female" and not female):
                raise ValueError("Invalid asset prefix")
            icon_indices={}
            for style,suffix in (("standard",""),("gba","_gba")):
                dest=preview/character["id"]/form["id"]/style
                if not dest.exists():
                    continue
                for kind,prefix in (("normal","gMonPalette_"),("shiny","gMonShinyPalette_")):
                    name=f"{asset_prefix}_{kind}{suffix}.pal"
                    write_pal(source/name,read_pal(dest/f"{kind}.pal"))
                    old=f'const u16 {prefix}{base}[] = INCGFX_U16("graphics/pokemon/{form["source"]}/{kind}{suffix}.pal", ".gbapal");'
                    new=f'const u16 {prefix}{symbol}[] = INCGFX_U16("graphics/pokemon/{form["source"]}/{name}", ".gbapal");'
                    if new not in gfx:
                        gfx=replace_once(gfx,old,old+"\n    "+new)
                if (dest/"icon.png").exists():
                    name=f"{asset_prefix}_icon{suffix}.png"
                    idx,error=remap_icon(dest/"icon.png",source/name,palettes)
                    icon_indices[style]=idx
                    (dest/"icon.png").replace(dest/"icon_ideal.png")
                    from shutil import copyfile
                    copyfile(source/name,dest/"icon.png")
                    old=f'const u8 gMonIcon_{base}[] = INCGFX_U8("graphics/pokemon/{form["source"]}/icon{suffix}.png", ".4bpp.rlfast");'
                    new=f'const u8 gMonIcon_{symbol}[] = INCGFX_U8("graphics/pokemon/{form["source"]}/{name}", ".4bpp.rlfast");'
                    if new not in gfx:
                        gfx=replace_once(gfx,old,old+"\n    "+new)
                    reports.append({"species":species,"style":style,"icon_palette":idx,"icon_squared_error":error})
            if female:
                if set(icon_indices) != {"standard","gba"}:
                    raise ValueError("Missing female Shuckle icon styles")
                female_fields = (
                    "    #if P_GENDER_DIFFERENCES\n"
                    f"        .paletteFemale = gMonPalette_{symbol},\n"
                    f"        .shinyPaletteFemale = gMonShinyPalette_{symbol},\n"
                    f"        .iconSpriteFemale = gMonIcon_{symbol},\n"
                    f"        .iconPalIndexFemale = P_GBA_STYLE_SPECIES_ICONS ? {icon_indices['gba']} : {icon_indices['standard']},\n"
                    "    #endif //P_GENDER_DIFFERENCES\n"
                )
                pattern = r"(?ms)^    #if P_GENDER_DIFFERENCES\n        \.paletteFemale = gMonPalette_ShucklePatinaF,\n.*?^    #endif //P_GENDER_DIFFERENCES\n"
                if ".paletteFemale = " in block:
                    block, count = re.subn(pattern, female_fields, block)
                    if count != 1:
                        raise ValueError("Unexpected existing female graphics")
                else:
                    block=block.replace("        .pokemonJumpType", female_fields+"        .pokemonJumpType",1)
                family.write_text(original[:match.start()]+block+original[match.end():])
                continue
            for field,prefix in (("palette","gMonPalette_"),("shinyPalette","gMonShinyPalette_")):
                block=re.sub(r"(\."+field+r" = )"+prefix+re.escape(base)+r"(?=,)",r"\g<1>"+prefix+symbol,block)
                if f".{field} = {prefix}{symbol}," not in block:
                    raise ValueError("Unexpected palette reference "+species)
            if icon_indices:
                if set(icon_indices)=={"standard","gba"}:
                    icon_index = f'P_GBA_STYLE_SPECIES_ICONS ? {icon_indices["gba"]} : {icon_indices["standard"]}'
                elif set(icon_indices)=={"standard"} and not (source/"icon_gba.png").exists() and not (source/"normal_gba.pal").exists() and not (source/"shiny_gba.pal").exists():
                    icon_index = str(icon_indices["standard"])
                else:
                    raise ValueError("Missing required icon style")
                block=re.sub(r"\.iconSprite = [^,]+,",f".iconSprite = gMonIcon_{symbol},",block,count=1)
                block=re.sub(r"\.iconPalIndex = [^,]+,",f'.iconPalIndex = {icon_index},',block,count=1)
            family.write_text(original[:match.start()]+block+original[match.end():])
    graphics.write_text(gfx)
    (preview/"integration-report.json").write_text(json.dumps(reports,indent=2)+"\n")

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--engine",type=Path,default=Path("engine"))
    p.add_argument("--config",type=Path,default=Path("tools/patina_palette/experiment.json"))
    p.add_argument("--preview",type=Path,required=True)
    a=p.parse_args()
    integrate(a.engine,json.loads(a.config.read_text()),a.preview)
