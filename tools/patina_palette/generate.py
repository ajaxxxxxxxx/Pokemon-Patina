"""Experimental, artifact-only regional palette generator (no ROM integration)."""
import argparse
import colorsys
import json
from collections import Counter
from pathlib import Path
from PIL import Image

ACID = [(73,55,21),(128,96,30),(177,138,41),(215,182,78),(240,215,139)]
HUES = {"RED":0, "ORANGE":30, "OCHRE":43, "YELLOW":60, "GREEN":120,
        "CYAN":180, "BLUE":220, "PURPLE":280, "PINK":330}
def read_pal(path):
    lines = path.read_text().splitlines()
    if lines[:3] != ["JASC-PAL","0100","16"] or len(lines) != 19:
        raise ValueError(f"Expected 16-color JASC palette: {path}")
    colors = [tuple(map(int,line.split())) for line in lines[3:]]
    if any(len(c)!=3 or any(not 0<=v<=255 for v in c) for c in colors):
        raise ValueError(f"Invalid RGB: {path}")
    return colors

def write_pal(path, colors):
    path.write_text("JASC-PAL\n0100\n16\n"+"".join(" ".join(map(str,c))+"\n" for c in colors))

def hsv(c):
    h,s,v=colorsys.rgb_to_hsv(*(x/255 for x in c))
    return h*360,s,v

def hue_matches(c, hue):
    h,s,v=hsv(c)
    return s>=0.24 and v>=0.20 and abs((h-HUES[hue]+180)%360-180)<=36

def sprites(folder, gba):
    suffix="_gba" if gba else ""
    names=[f"anim_front{suffix}.png",f"front{suffix}.png",f"back{suffix}.png"]
    if not gba:
        names += ["anim_frontf.png","frontf.png","backf.png"]
    paths=[folder/n for n in names if (folder/n).is_file()]
    if not any(p.name.startswith(("front","anim_front")) for p in paths) or not any(p.name.startswith("back") for p in paths):
        raise ValueError(f"Missing front/back sprite in {folder}")
    return paths

def usage(paths):
    counts=Counter()
    for path in paths:
        with Image.open(path) as im:
            if im.mode!="P" or max(im.getdata())>15:
                raise ValueError(f"Expected 4bpp indexed PNG: {path}")
            counts.update(im.getdata())
    counts.pop(0,None)
    return counts

def choose(colors, counts, rule):
    if rule.get("mode")=="INHERIT":
        return []
    if "indices" in rule:
        chosen=sorted(set(rule["indices"]))
        if any(not isinstance(i,int) or not 1<=i<=15 for i in chosen):
            raise ValueError("Indices must be 1..15")
        return chosen
    if rule.get("mode") not in ("AUTO","ACCENT","DOMINANT"):
        raise ValueError("Unsupported mode; anatomical masks and bands are deferred")
    protected=set(rule.get("protect_indices",[]))
    candidates=[i for i in counts if i not in protected and
                any(hue_matches(colors[i],h) for h in rule.get("source_hues",[]))]
    return sorted(candidates)

def recolor(colors, indices, shiny=False):
    out=list(colors)
    if not indices:
        return out
    # Preserve relative lightness order within the chosen family.
    light=lambda c: sum(a*b for a,b in zip(c,(.2126,.7152,.0722)))
    lo=min(light(colors[i]) for i in indices)
    hi=max(light(colors[i]) for i in indices)
    ramp=ACID if not shiny else [(65,39,24),(115,61,33),(161,91,45),(205,139,70),(248,202,123)]
    for i in indices:
        pos=(light(colors[i])-lo)/(hi-lo) if hi>lo else .5
        # Avoid collapsing a one-color accent into the darkest shade.
        pos=.15+.70*pos
        x=pos*(len(ramp)-1)
        j=min(int(x),len(ramp)-2)
        c=tuple(round((a+(b-a)*(x-j))/8)*8 for a,b in zip(ramp[j],ramp[j+1]))
        out[i]=tuple(min(248,max(0,v)) for v in c)
    return out

def preview(path, palette, destination):
    with Image.open(path) as im:
        im=im.copy()
        im.putpalette([v for c in palette for v in c]+[0]*(768-48))
        im.info["transparency"]=0
        im.save(destination)

def run(root, config, output):
    report=[]
    for character in config["characters"]:
        for form in character["forms"]:
            folder=root/form["source"]
            for gba in (False,True):
                suffix="_gba" if gba else ""
                normal=folder/f"normal{suffix}.pal"
                shiny=folder/f"shiny{suffix}.pal"
                if gba and not normal.exists() and not shiny.exists():
                    continue
                paths=sprites(folder,gba)
                counts=usage(paths)
                n,s=read_pal(normal),read_pal(shiny)
                rule={**character,**form}
                indices=choose(n,counts,rule)
                dest=output/character["id"]/form["id"]/("gba" if gba else "standard")
                dest.mkdir(parents=True,exist_ok=True)
                for name,colors in (("normal",n),("shiny",s)):
                    new=recolor(colors,indices,name=="shiny")
                    assert new[0]==colors[0] and len(new)==16
                    assert all(new[i]==colors[i] for i in range(16) if i not in indices)
                    write_pal(dest/f"{name}.pal",new)
                    for path in paths:
                        preview(path,new,dest/f"{name}_{path.name}")
                        with Image.open(path) as original, Image.open(dest/f"{name}_{path.name}") as generated:
                            assert original.size==generated.size and list(original.getdata())==list(generated.getdata())
                report.append({"character":character["id"],"form":form["id"],"style":dest.name,
                    "indices":indices,"coverage":sum(counts[i] for i in indices)/max(1,sum(counts.values())),
                    "sprites":[p.name for p in paths],"review_required":True,
                    "note":"No anatomical inference; shared palette indices affect every matching pixel."})
    (output/"report.json").write_text(json.dumps(report,indent=2)+"\n")
    return report

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--root",type=Path,default=Path("engine/graphics/pokemon"))
    p.add_argument("--config",type=Path,default=Path("tools/patina_palette/experiment.json"))
    p.add_argument("--output",type=Path,required=True)
    a=p.parse_args()
    if a.output.exists():
        p.error("Output must be a new directory; source assets are never overwritten.")
    a.output.mkdir(parents=True)
    run(a.root,json.loads(a.config.read_text()),a.output)
if __name__=="__main__":
    main()
