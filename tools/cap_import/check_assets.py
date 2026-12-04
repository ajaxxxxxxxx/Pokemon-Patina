import sys
from pathlib import Path
from PIL import Image
name=sys.argv[1]
root=Path(__file__).resolve().parents[2]
folder=root/"engine/graphics/pokemon/cap"/name
for filename,size in [("anim_front.png",(64,128)),("back.png",(64,64))]:
    with Image.open(folder/filename) as im:
        assert im.mode=="P" and im.size==size
        assert max(im.getdata())<=15 and im.info.get("transparency")==0
        assert any(im.getdata())
for filename in ["normal.pal","shiny.pal"]:
    lines=(folder/filename).read_text().splitlines()
    assert lines[:3]==["JASC-PAL","0100","16"] and len(lines)==19
    assert all(len(x.split())==3 and all(0<=int(v)<=255 for v in x.split()) for x in lines[3:])
print("Validated indexed battle graphics and palettes:",name)
