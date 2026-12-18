#!/usr/bin/env python3
"""Construct Mega Vaporeon's three-quarter rear battle sprite on its native pixel grid.

The fan-tail is segmented from the approved indexed front sprite and reposed.
The occluded torso, shoulders, head, crest, frill, and dorsal fins are explicitly
reconstructed as layered indexed pixel paths, not a mirrored front. No new
palette entries or transparent RGB guesses are introduced.
"""
from pathlib import Path
from collections import deque
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
VAPOREON = ROOT / "engine/graphics/pokemon/vaporeon"
MEGA = VAPOREON / "mega"

# Semantic palette indices already present in DS-style normal/shiny Vaporeon.
T, DARK_BLUE, BLUE_SHADOW, GOLD_MID, GOLD_DARK, GRAY, OUTLINE, WHITE, GOLD, LIGHT_GRAY, BLUE, BLUE_LIGHT, BLUE_MID, PURPLE, RED_DARK, RED = range(16)
# Maps the DS color roles to the alternative original-GBA Vaporeon palette.
GBA_REMAP = [0,9,14,5,6,10,15,1,4,2,12,11,13,10,15,10]


def palette(name):
    lines = (VAPOREON / name).read_text().splitlines()
    assert lines[:3] == ["JASC-PAL", "0100", "16"]
    return [int(n) for line in lines[3:] for n in line.split()]


def points(start, *commands):
    """Sample line and cubic contour paths in pixel coordinates."""
    pts = [start]
    for command in commands:
        if len(command) == 2:
            pts.append(command)
        else:
            assert len(command) == 6
            x0, y0 = pts[-1]
            x1,y1,x2,y2,x3,y3 = command
            for step in range(1, 25):
                t = step/24
                u = 1-t
                pts.append((u**3*x0+3*u*u*t*x1+3*u*t*t*x2+t**3*x3,
                            u**3*y0+3*u*u*t*y1+3*u*t*t*y2+t**3*y3))
    result = []
    for x, y in pts:
        p = (round(x),round(y))
        if not result or p != result[-1]:
            result.append(p)
    return result


def shape(d, color, start, *path, border=None):
    pts = points(start,*path)
    d.polygon(pts, fill=color)
    if border is not None:
        d.line(pts + [pts[0]], fill=border, width=1)


def line(d,color,start,*path):
    d.line(points(start,*path),fill=color,width=1)


def source_fan():
    """Isolate the gold tail fan from the user-approved front using its indices."""
    front = Image.open(MEGA/"anim_front.png").crop((0,0,64,64))
    region = front.crop((0,18,27,56))
    # The fan contains only gold and outline indices. Restrict connectivity to
    # the left-hand fan so head/torso pixels cannot be pulled into the segment.
    allowed = {GOLD,GOLD_MID,GOLD_DARK,OUTLINE}
    seed=(10,9)
    assert region.getpixel(seed) in allowed
    todo=deque([seed]); found={seed}
    while todo:
        x,y=todo.popleft()
        for dx,dy in [(0,1),(1,0),(0,-1),(-1,0),(1,1),(1,-1),(-1,1),(-1,-1)]:
            q=(x+dx,y+dy)
            if q in found or not (0<=q[0]<27 and 0<=q[1]<38):
                continue
            if region.getpixel(q) in allowed:
                found.add(q);todo.append(q)
    fan=Image.new("P",region.size,0)
    fan.putpalette(palette("normal.pal"))
    for q in found:
        fan.putpixel(q,region.getpixel(q))
    fan=fan.crop(fan.getbbox())
    # Repose the fin slightly toward the viewer: preserve interior pixel
    # ornamentation, foreshorten and turn the tip outward.
    fan=fan.resize((21,29),Image.Resampling.NEAREST)
    fan=fan.rotate(-11,Image.Resampling.NEAREST,expand=True,fillcolor=0)
    return fan.crop(fan.getbbox())


def generate():
    im=Image.new("P",(64,64),0)
    im.putpalette(palette("normal.pal"))
    d=ImageDraw.Draw(im)

    # Far foreleg, mostly obscured by the broad shoulder and the near foreleg.
    shape(d,BLUE_SHADOW,(44,36),(49,36,51,39,51,44),(50,53,52,57,54,61),(55,63),(44,63),(42,54,43,44,44,36),border=OUTLINE)
    shape(d,BLUE_MID,(47,40),(49,41),(49,53),(51,60),(47,61),(46,53),(46,44))

    # Tail sweeps up toward us from the seated haunch; silhouette is unique
    # to the rear view and recedes behind the body.
    shape(d,BLUE_MID,(40,55),(35,60,27,63,17,62),(9,62,5,58,5,52),(5,48,7,43,10,39),(14,36),(18,42),(15,46,13,51,15,53),(17,57,26,55,30,51),(36,48),(40,55),border=OUTLINE)
    shape(d,BLUE_SHADOW,(39,55),(34,61,26,63,17,62),(10,62,6,57,6,53),(9,57),(14,59,25,60,31,55),(35,51),(39,55))
    shape(d,BLUE,(7,50),(9,44),(12,41),(15,43),(12,48),(12,53),(14,55),(12,57),(9,54))
    line(d,DARK_BLUE,(12,56),(17,59,25,57,31,53))

    # Gold ridge along the back of the long, curled body. It is behind the
    # blue body silhouette, rather than laid over the face or belly.
    shape(d,GOLD_MID,(30,29),(25,31),(26,35),(21,36),(22,39),(16,41),(18,44),(12,47),(14,50),(11,53),(15,57),(18,60),(30,62),(39,53),(39,37),(37,30),border=OUTLINE)
    shape(d,GOLD,(30,30),(27,35),(23,37),(24,40),(19,42),(20,45),(15,47),(17,50),(13,53),(16,56),(21,59),(24,58),(22,54),(24,49),(28,44),(35,34))
    line(d,GOLD_DARK,(28,33),(29,35),(25,38),(25,40),(21,43),(21,45),(17,48),(18,51),(16,54),(20,58))

    # Torso: broad near shoulder, back of the neck, rounded haunch;
    # dark form shadow is on its right/lower plane.
    shape(d,BLUE_MID,(34,28),(40,27,47,31,48,39),(49,44,49,50,45,54),(42,60,36,63,31,63),(18,63),(17,58,18,52,19,48),(20,42,24,37,28,32),(30,29,32,28,34,28),border=OUTLINE)
    shape(d,BLUE_SHADOW,(42,32),(47,34,49,39,48,44),(49,51,45,57,41,60),(39,62),(31,63),(26,62),(30,59),(35,56),(37,51),(37,45),(41,41),(40,36))
    shape(d,BLUE,(32,31),(36,30,40,33,41,36),(35,37,31,39,30,43),(26,47),(24,53),(22,57),(19,58),(20,48),(23,41),(27,36))
    shape(d,BLUE_LIGHT,(30,34),(33,32),(36,33),(34,35),(30,38),(28,41),(25,43),(26,39))
    shape(d,BLUE,(22,48),(24,47),(25,49),(24,52),(22,54),(21,53))
    line(d,DARK_BLUE,(32,59),(35,58,39,54,40,51),(41,47),(43,45))

    # The dorsal membrane is most visible from the back. A tapered row of
    # gold scallops follows the spine from the nape toward the tail, with
    # the body-side edge under a dark blue crease rather than a flat stripe.
    shape(d,GOLD_MID,(31,36),(29,38),(28,40),(25,40),(25,43),(23,43),(22,46),(20,46),(21,48),(18,50),(20,52),(18,55),(21,55),(23,51),(25,48),(28,44),(30,41),(34,38),(31,36),border=GOLD_DARK)
    shape(d,GOLD,(30,37),(28,40),(26,41),(26,43),(24,44),(24,46),(22,47),(22,49),(20,51),(21,52),(23,49),(25,46),(28,43),(30,40),(32,38))
    line(d,DARK_BLUE,(32,39),(29,42),(27,46),(24,49),(22,54))
    line(d,BLUE_LIGHT,(33,40),(31,43),(29,46))

    # Near shoulder and foreleg taper into the lower edge, reinforcing the
    # close-up rear-facing sprite pose used in Emerald battle scenes.
    shape(d,BLUE_MID,(43,36),(47,36,50,39,50,44),(49,50,49,56,52,60),(54,63),(40,63),(39,60),(40,54),(40,48),(38,44),(38,41),(40,38),(43,36),border=OUTLINE)
    shape(d,BLUE,(42,39),(44,38),(47,40),(47,44),(46,49),(46,52),(44,54),(42,52),(42,46),(40,43))
    shape(d,BLUE_LIGHT,(43,39),(45,39),(46,41),(44,43),(42,43),(42,41))
    shape(d,BLUE_SHADOW,(49,45),(49,53),(51,59),(53,63),(47,63),(45,58),(47,53),(47,49))
    line(d,DARK_BLUE,(40,57),(39,60),(40,63))

    # Fan tail from the authorized original, repositioned to the rear
    # foreground. The lowest seam is occluded by a short blue tail tip.
    fan=source_fan()
    mask=Image.new("L",fan.size)
    mask.putdata([255 if v else 0 for v in fan.getdata()])
    im.paste(fan,(1,25),mask)
    d=ImageDraw.Draw(im)
    shape(d,BLUE_MID,(16,48),(21,51),(23,54),(20,56),(17,54),(14,51),border=DARK_BLUE)
    shape(d,BLUE,(16,48),(20,50),(21,52),(19,52),(16,51))

    # Rear collar: an oversized gold, scalloped neck frill folds back
    # around the head. Far lobes behind the skull; near lobes conceal neck.
    shape(d,GOLD_MID,(29,20),(36,18,47,19,51,23),(54,21),(57,21),(56,24),(61,26),(59,29),(62,32),(58,34),(59,37),(54,37),(53,40),(48,39),(45,41),(41,38),(36,39),(30,37),(26,34),(23,30),(25,26),(24,22),(29,20),border=OUTLINE)
    shape(d,GOLD,(29,21),(27,25),(29,28),(27,30),(29,33),(34,35),(39,36),(42,34),(38,30),(35,25),(32,22))
    shape(d,GOLD,(48,23),(54,22),(55,25),(59,27),(57,29),(60,32),(55,34),(53,35),(50,33),(49,30))
    shape(d,GOLD_DARK,(54,36),(51,38),(48,37),(45,39),(42,36),(39,35),(42,32),(45,34),(49,34))
    line(d,GOLD_DARK,(29,25),(31,28),(34,30),(36,34))
    line(d,GOLD_DARK,(51,26),(53,28),(56,29))
    line(d,GOLD_DARK,(48,30),(52,32),(55,32))
    line(d,GOLD_DARK,(30,32),(32,34),(35,35))

    # Far ear fin angles away toward the upper right. Gold webbing edged
    # with blue, similar to the curled upper fins on the front design.
    shape(d,DARK_BLUE,(43,17),(46,12,52,7,61,7),(58,10),(62,11),(58,14),(59,16),(54,17),(55,20),(50,21),(47,24),(43,17),border=OUTLINE)
    shape(d,GOLD,(46,17),(51,11),(58,9),(55,12),(58,12),(54,14),(55,16),(51,16),(49,20))
    line(d,GOLD_MID,(48,18),(52,15),(55,14))
    line(d,BLUE_SHADOW,(50,12),(54,10),(57,9))

    # Near ear fin bends left from the crown and is partly obscured by
    # the oversized dorsal crown fin, creating an unmistakably finned head.
    shape(d,DARK_BLUE,(33,15),(29,10),(25,9),(21,10),(20,12),(17,12),(20,14),(19,16),(23,17),(23,19),(27,20),(29,23),(33,20),border=OUTLINE)
    shape(d,GOLD,(30,16),(27,12),(24,11),(22,13),(20,13),(22,15),(22,16),(25,16),(25,18),(28,19),(29,20),(31,19))
    line(d,GOLD_MID,(22,14),(25,15),(27,17),(29,18))

    # The back of the head, with no eye or face. Main plane wraps away to
    # the right; the nape is visible below the expanded crown.
    shape(d,BLUE_MID,(34,10),(41,9,48,12,51,17),(53,20,53,23,51,27),(49,31,45,34,40,34),(34,34,30,31,28,27),(26,23,28,17,30,13),(31,11,33,10,34,10),border=OUTLINE)
    shape(d,BLUE_SHADOW,(45,12),(48,14),(51,18),(52,23),(50,27),(47,30),(43,33),(39,33),(37,30),(40,28),(43,24),(44,19))
    shape(d,BLUE,(32,13),(36,12),(40,13),(43,16),(41,20),(39,23),(38,27),(35,30),(31,28),(29,24),(29,19))
    shape(d,BLUE_LIGHT,(32,15),(35,14),(37,15),(36,18),(34,20),(31,21),(31,18))
    shape(d,BLUE,(34,26),(36,25),(37,26),(36,28),(34,28))
    line(d,DARK_BLUE,(49,24),(48,27),(46,29))

    # Central and near crown fin. Rather than mirroring the front's eyes
    # or face, gold membrane folds into organic fan lobes on the rear.
    shape(d,DARK_BLUE,(31,19),(25,17,23,11,26,8),(29,4,35,3,41,4),(45,4),(48,6),(47,8),(51,9),(48,12),(49,14),(45,15),(43,18),(39,18),(35,20),(31,19),border=OUTLINE)
    shape(d,GOLD,(29,16),(26,13),(27,9),(31,6,36,5,41,6),(45,6),(44,8),(48,9),(45,11),(46,13),(43,13),(41,16),(36,16),(33,18),(30,17))
    shape(d,GOLD_MID,(31,6),(36,5),(41,6),(44,6),(43,8),(38,8),(34,9),(31,12),(29,12),(28,10))
    line(d,GOLD_DARK,(30,16),(34,13,38,10,42,9),(45,9))
    line(d,GOLD_MID,(35,15),(38,13),(42,12),(45,12))
    line(d,BLUE_LIGHT,(28,8),(31,6),(35,5),(39,5))
    line(d,BLUE_SHADOW,(26,11),(26,14),(29,17),(31,18),(34,19))
    shape(d,BLUE,(34,18),(37,17),(39,16),(40,18),(38,20),(35,21),(33,20))
    line(d,DARK_BLUE,(38,21),(39,24),(38,27),(37,28))
    line(d,BLUE,(37,22),(37,25),(36,27))

    # The near frill overlaps the nape and has pronounced scalloped folds.
    shape(d,GOLD,(28,24),(29,27),(32,29),(35,29),(38,32),(41,33),(39,36),(36,35),(35,38),(31,36),(29,37),(28,34),(25,34),(24,31),(22,29),(25,27),(24,24),(28,24),border=GOLD_DARK)
    shape(d,GOLD_MID,(25,29),(29,30),(31,32),(35,33),(37,35),(35,36),(32,34),(29,35),(28,32),(26,32))
    line(d,GOLD_DARK,(28,28),(31,30),(34,33))
    line(d,GOLD_DARK,(25,31),(28,32),(29,34))
    d.point((31,32),GOLD)

    # Discrete pixels at highlights/creases; indexed no antialiasing.
    d.point((34,15),GOLD)
    d.point((44,31),BLUE)
    d.point((28,42),BLUE_LIGHT)
    return im


def save_indexed(image, path, pal):
    image.putpalette(pal)
    assert image.size==(64,64) and max(image.getdata())<16
    image.save(path,bits=4,optimize=True,transparency=0)
    check=Image.open(path)
    assert check.tobytes()==image.tobytes()
    assert check.getpalette()[:48]==pal and check.info["transparency"]==0
    return image.getbbox()


def render(im, pal):
    im=im.copy()
    im.putpalette(pal)
    im.info["transparency"]=0
    return im.convert("RGBA")


def preview(back,gba):
    front=Image.open(MEGA/"anim_front.png").crop((0,0,64,64))
    entries=[("Normal front",front,"normal.pal"),("Normal back",back,"normal.pal"),
             ("Shiny front",front,"shiny.pal"),("Shiny back",back,"shiny.pal"),
             ("GBA fallback front",Image.open(MEGA/"anim_front_gba.png").crop((0,0,64,64)),"normal_gba.pal"),
             ("GBA fallback back",gba,"normal_gba.pal"),
             ("GBA shiny front",Image.open(MEGA/"anim_front_gba.png").crop((0,0,64,64)),"shiny_gba.pal"),
             ("GBA shiny back",gba,"shiny_gba.pal")]
    sheet=Image.new("RGB",(1120,630),"#e4ede8")
    d=ImageDraw.Draw(sheet)
    title=ImageFont.load_default(size=20); label=ImageFont.load_default(size=16)
    d.text((16,12),"Mega Vaporeon - front and reconstructed back",font=title,fill="#243e39")
    for i,(name,frame,pal) in enumerate(entries):
        x,y=(i//2)*280,45+(i%2)*290
        d.rounded_rectangle((x+7,y,x+272,y+283),radius=9,fill="white")
        r=render(frame,palette(pal)).resize((256,256),Image.Resampling.NEAREST)
        sheet.paste(r,(x+12,y+4),r)
        d.text((x+140,y+265),name,anchor="mt",font=label,fill="#243e39")
    path=ROOT/"assets/previews/mega-vaporeon-front-back.png"
    path.parent.mkdir(parents=True,exist_ok=True)
    sheet.save(path)


def main():
    back=generate()
    # Validate that the generated silhouette is a single 8-connected object
    # and that it is a separate view, not a reflected/recolored front.
    opaque={(x,y) for y in range(64) for x in range(64) if back.getpixel((x,y))}
    assert opaque
    pending=deque([opaque.pop()])
    while pending:
        x,y=pending.popleft()
        for dx,dy in [(0,1),(1,0),(0,-1),(-1,0),(1,1),(1,-1),(-1,1),(-1,-1)]:
            p=(x+dx,y+dy)
            if p in opaque:
                opaque.remove(p); pending.append(p)
    assert not opaque, "Disconnected pixels in rear silhouette"
    front=Image.open(MEGA/"anim_front.png").crop((0,0,64,64))
    assert back.tobytes()!=front.tobytes()
    assert back.tobytes()!=front.transpose(Image.Transpose.FLIP_LEFT_RIGHT).tobytes()
    bbox=save_indexed(back,MEGA/"back.png",palette("normal.pal"))
    assert bbox == (1,4,63,64), bbox
    gba=Image.new("P",back.size)
    gba.putdata([GBA_REMAP[v] for v in back.getdata()])
    assert save_indexed(gba,MEGA/"back_gba.png",palette("normal_gba.pal"))==bbox
    preview(back,gba)
    print("Rear sprite nontransparent bounds:",bbox)

if __name__=="__main__":
    main()
