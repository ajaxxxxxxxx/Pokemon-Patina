"""Developer-only trainer library: pinned local input, previews, explicit apply."""
import argparse
import hashlib
import json
import re
import shutil
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
LIB = ROOT / "assets/trainer_library"
CREDITS = ROOT / "design-notes/credits.txt"
KINDS = {"front", "back", "overworld"}

def slug(value):
    if not re.fullmatch(r"[a-z0-9][a-z0-9_-]*", value):
        raise ValueError("Invalid identifier")
    return value

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def validate(im, spec, kind):
    w, h = spec["frame"]
    cols, rows = spec["grid"]
    if any(type(n) is not int or n <= 0 for n in (w,h,cols,rows)):
        raise ValueError("Invalid frame/grid")
    if w % 8 or h % 8 or im.size != (w*cols,h*rows):
        raise ValueError("Invalid tile/frame dimensions")
    if kind == "front" and (w,h,cols,rows) != (64,64,1,1):
        raise ValueError("Front must be 64x64")
    if kind == "back" and (w,h) != (64,64):
        raise ValueError("Back frames must be 64x64")
    if im.mode != "P" or max(im.getdata()) > 15:
        raise ValueError("Expected indexed 16-color PNG; prepare manually, no lossy quantization")
    if im.info.get("transparency") != 0:
        raise ValueError("Explicit transparent index zero required")
    if not im.getpalette() or len(im.getpalette()) < 3*(max(im.getdata())+1):
        raise ValueError("Incomplete palette")

def provenance(spec):
    for field in ("source_url","terms_url","permission","curator_note","artist_note"):
        if not isinstance(spec.get(field),str) or not spec[field].strip():
            raise ValueError("Missing "+field)
    for field in ("source_url","terms_url"):
        if not spec[field].startswith("https://"):
            raise ValueError("HTTPS evidence URL required")
    for field in ("artists","curators"):
        if not isinstance(spec.get(field),list) or any(not isinstance(x,str) or not x.strip() for x in spec[field]):
            raise ValueError("Invalid credits: "+field)
    if not spec["artists"]:
        raise ValueError("Artist attribution unresolved")
    if spec.get("reviewed") is not True or spec.get("owner_approved") is not True:
        raise ValueError("Attribution and owner approval required")
    if spec["permission"] not in ("reuse_and_redistribute","reuse_only"):
        raise ValueError("Permission unresolved")
    if spec["permission"] != "reuse_and_redistribute":
        raise ValueError("Tracked library requires redistribution permission")

def safe_input(root, name):
    path = (root/name).resolve()
    if not path.is_relative_to(root.resolve()) or not path.is_file():
        raise ValueError("Invalid input path")
    return path

def credit_block(identifier, records, variant=False):
    lines = ["TRAINER LIBRARY "+identifier+" BEGIN"]
    for kind,s in sorted(records.items()):
        lines += [f"Asset: {identifier} / {kind}", "Artists: "+ "; ".join(s["artists"]),
                  "Resource curators: "+("; ".join(s["curators"]) or s["curator_note"]),
                  "Artist attribution evidence: "+s["artist_note"],
                  "Curator attribution evidence: "+s["curator_note"],
                  "Source: "+s["source_url"], "Usage terms: "+s["terms_url"],
                  "Permission: "+s["permission"], "Original SHA256: "+s["sha256"]]
        if variant:
            lines += ["Derived from: "+s["derived_from"], "Modifications: "+json.dumps(s["edits"],sort_keys=True)]
    return "\n".join(lines+["TRAINER LIBRARY "+identifier+" END",""])

def publish(dest, preview, identifier, records, variant=False):
    if dest.exists():
        raise ValueError("Destination already exists; never overwrite original or variant")
    old=CREDITS.read_text()
    block=credit_block(identifier,records,variant)
    if block.splitlines()[0] in old.splitlines():
        raise ValueError("Credit ID already exists")
    dest.parent.mkdir(parents=True,exist_ok=True)
    shutil.copytree(preview,dest)
    try:
        CREDITS.write_text(old.rstrip()+"\n\n"+block)
    except Exception:
        shutil.rmtree(dest)
        raise

def run_import(config, inputs, output, apply):
    identifier=slug(config["id"])
    records=config["assets"]
    if not records or not set(records)<=KINDS:
        raise ValueError("Invalid asset types")
    if output.exists():
        raise ValueError("Use fresh output directory")
    for kind,s in records.items():
        provenance(s)
        src=safe_input(inputs,s["file"])
        if digest(src)!=s["sha256"]:
            raise ValueError("Source hash mismatch")
        with Image.open(src) as im:
            validate(im,s,kind)
    output.mkdir(parents=True)
    for kind,s in records.items():
        shutil.copyfile(safe_input(inputs,s["file"]),output/(kind+".png"))
    (output/"manifest.json").write_text(json.dumps(config,indent=2)+"\n")
    if apply:
        publish(LIB/"originals"/identifier,output,identifier,records)

def run_variant(config, output, apply):
    base=slug(config["base"])
    identifier=slug(config["id"])
    src=LIB/"originals"/base
    manifest=json.loads((src/"manifest.json").read_text())
    records=manifest["assets"]
    if output.exists() or not set(config["edits"])<=set(records):
        raise ValueError("Invalid output or unknown sprite type")
    generated={}
    for kind,s in records.items():
        provenance(s)
        if s.get("allow_derivatives") is not True:
            raise ValueError("Derivative permission required")
        original=src/(kind+".png")
        if digest(original)!=s["sha256"]:
            raise ValueError("Original has changed")
        with Image.open(original) as opened:
            im=opened.copy()
        validate(im,s,kind)
        edits=config["edits"].get(kind,{})
        if not set(edits)<={"palette","protect","pixels"}:
            raise ValueError("Unknown edit")
        protected={0,*edits.get("protect",[])}
        palette=im.getpalette()
        for index,rgb in edits.get("palette",{}).items():
            i=int(index)
            if i in protected or not 1<=i<=15 or len(rgb)!=3 or any(type(v) is not int or not 0<=v<=255 for v in rgb):
                raise ValueError("Invalid/protected palette index")
            if 3*i+3>len(palette):
                raise ValueError("Palette entry absent")
            palette[3*i:3*i+3]=rgb
        im.putpalette(palette)
        for x,y,before,after in edits.get("pixels",[]):
            if not (0<=x<im.width and 0<=y<im.height and 1<=before<=15 and 1<=after<=15 and before not in protected and after not in protected):
                raise ValueError("Invalid or protected pixel edit")
            if 3*after+3>len(palette) or im.getpixel((x,y))!=before:
                raise ValueError("Pixel precondition mismatch")
            im.putpixel((x,y),after)
        im.info["transparency"]=0
        validate(im,s,kind)
        generated[kind]=im
        records[kind]={**s,"derived_from":base,"edits":edits}
    output.mkdir(parents=True)
    for kind,im in generated.items():
        im.save(output/(kind+".png"))
    (output/"manifest.json").write_text(json.dumps({"id":identifier,"base":base,"assets":records},indent=2)+"\n")
    if apply:
        if config.get("approved") is not True:
            raise ValueError("Preview approval required")
        # Bind approval to exact generated PNGs.
        if config.get("approved_hashes")!={k:digest(output/(k+".png")) for k in generated}:
            raise ValueError("Approved preview hashes mismatch")
        publish(LIB/"variants"/identifier,output,identifier,records,True)

def main():
    p=argparse.ArgumentParser()
    p.add_argument("mode",choices=["import","variant"])
    p.add_argument("config",type=Path)
    p.add_argument("--inputs",type=Path,default=Path("trainer-input"))
    p.add_argument("--output",type=Path,required=True)
    p.add_argument("--apply",action="store_true")
    a=p.parse_args()
    config=json.loads(a.config.read_text())
    if a.mode=="import":
        run_import(config,a.inputs,a.output,a.apply)
    else:
        run_variant(config,a.output,a.apply)

if __name__=="__main__":
    main()
