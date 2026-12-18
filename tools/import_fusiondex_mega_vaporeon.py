#!/usr/bin/env python3
"""Convert the owner-approved emisys 134.134 sprite into indexed Mega Vaporeon fronts.

Run from any directory with Pillow installed. The original PNG and Vaporeon
palettes are never changed. Both graphics-config modes use their own existing
Vaporeon palette indexes, so the normal and shiny forms need no new palettes.
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "assets/Fusiondex/134.134.png"
VAPOREON = ROOT / "engine/graphics/pokemon/vaporeon"
OUTPUT = VAPOREON / "mega"

# Map the source's actual color values, not its arbitrary PNG palette order.
# Blue/body and eye colors use existing matching DS-style indices. The source
# has a larger gold ramp; two light shades merge into Vaporeon's pale gold.
DS_INDEX = {
    (0, 0, 0): 6, (93, 81, 37): 6, (200, 182, 120): 3,
    (16, 74, 98): 1, (65, 156, 189): 12, (90, 197, 230): 10,
    (131, 222, 255): 11, (82, 16, 115): 13, (255, 255, 255): 7,
    (123, 8, 41): 14, (213, 82, 115): 15, (255, 238, 198): 8,
    (139, 123, 67): 4, (231, 214, 158): 8, (16, 115, 148): 2,
    (7, 54, 73): 6,
}
# The optional original-GBA-styled Vaporeon has a different index layout and
# green/teal body colors; map independently so its existing shiny palette and
# base back sprite still work if the graphics config is toggled.
GBA_INDEX = {
    (0, 0, 0): 15, (93, 81, 37): 15, (200, 182, 120): 5,
    (16, 74, 98): 9, (65, 156, 189): 13, (90, 197, 230): 12,
    (131, 222, 255): 11, (82, 16, 115): 10, (255, 255, 255): 1,
    (123, 8, 41): 15, (213, 82, 115): 10, (255, 238, 198): 4,
    (139, 123, 67): 6, (231, 214, 158): 4, (16, 115, 148): 14,
    (7, 54, 73): 15,
}


def read_palette(path):
    lines = path.read_text().splitlines()
    assert lines[:3] == ["JASC-PAL", "0100", "16"], path
    colors = [tuple(map(int, line.split())) for line in lines[3:]]
    assert len(colors) == 16 and all(len(c) == 3 for c in colors)
    return [v for c in colors for v in c]


def source_art():
    original = Image.open(SOURCE).convert("RGBA")
    assert original.size == (288, 288)
    native = original.resize((96, 96), Image.Resampling.NEAREST)
    assert native.resize(original.size, Image.Resampling.NEAREST).tobytes() == original.tobytes()
    assert native.getbbox() == (7, 5, 85, 84)
    art = native.crop(native.getbbox())
    # Fit the actual silhouette rather than the padded 96x96 source canvas.
    # Leave one pixel at the bottom, with centered horizontal positioning.
    return art.resize((61, 62), Image.Resampling.NEAREST)


def convert(art, mapping, palette):
    source_pixels = list(art.getdata())
    assert all(a in (0, 255) for _, _, _, a in source_pixels)
    assert all(rgb[:3] in mapping for rgb in source_pixels if rgb[3])
    pixels = [mapping[(r, g, b)] if a else 0 for r, g, b, a in source_pixels]
    assert all(0 < i < 16 for i in mapping.values())
    part = Image.new("P", art.size)
    part.putpalette(palette)
    part.putdata(pixels)
    frame = Image.new("P", (64, 64), 0)
    frame.putpalette(palette)
    frame.paste(part, (1, 1))
    assert frame.getbbox() == (1, 1, 62, 63), frame.getbbox()
    anim = Image.new("P", (64, 128), 0)
    anim.putpalette(palette)
    anim.paste(frame, (0, 0))
    anim.paste(frame, (0, 64))  # static frame duplicated; engine glow animation retained
    anim.info["transparency"] = 0
    assert anim.crop((0, 0, 64, 64)).tobytes() == anim.crop((0, 64, 64, 128)).tobytes()
    assert max(anim.getdata()) < 16
    assert anim.getpalette()[:48] == palette
    return anim


def as_rgba(frame, palette):
    frame = frame.copy()
    frame.putpalette(palette)
    frame.info["transparency"] = 0
    return frame.convert("RGBA")


def preview(mega, mega_gba):
    entries = [
        ("Base Vaporeon", Image.open(VAPOREON / "anim_front.png").crop((0, 0, 64, 64)), "normal.pal"),
        ("Base Vaporeon - shiny", Image.open(VAPOREON / "anim_front.png").crop((0, 0, 64, 64)), "shiny.pal"),
        ("Mega Vaporeon", mega.crop((0, 0, 64, 64)), "normal.pal"),
        ("Mega Vaporeon - shiny", mega.crop((0, 0, 64, 64)), "shiny.pal"),
        ("GBA palette fallback", mega_gba.crop((0, 0, 64, 64)), "normal_gba.pal"),
        ("GBA fallback - shiny", mega_gba.crop((0, 0, 64, 64)), "shiny_gba.pal"),
    ]
    img = Image.new("RGB", (840, 630), "#e4ede8")
    d = ImageDraw.Draw(img)
    font = ImageFont.load_default(size=20)
    label = ImageFont.load_default(size=15)
    d.text((16, 12), "Mega Vaporeon - 64x64 indexed sprite comparison", font=font, fill="#243e39")
    for i, (name, frame, palette_name) in enumerate(entries):
        x, y = (i // 2) * 280, 45 + (i % 2) * 290
        d.rounded_rectangle((x + 7, y, x + 272, y + 283), fill="#fff", radius=9)
        rgba = as_rgba(frame, read_palette(VAPOREON / palette_name)).resize((256, 256), Image.Resampling.NEAREST)
        img.paste(rgba, (x + 12, y + 4), rgba)
        d.text((x + 140, y + 265), name, anchor="mt", font=label, fill="#243e39")
    dest = ROOT / "assets/previews/mega-vaporeon-palettes.png"
    dest.parent.mkdir(parents=True, exist_ok=True)
    img.save(dest)


def main():
    art = source_art()
    OUTPUT.mkdir(parents=True, exist_ok=True)
    images = []
    for file, mapping, palette_file in [
        ("anim_front.png", DS_INDEX, "normal.pal"),
        ("anim_front_gba.png", GBA_INDEX, "normal_gba.pal"),
    ]:
        palette = read_palette(VAPOREON / palette_file)
        anim = convert(art, mapping, palette)
        path = OUTPUT / file
        anim.save(path, bits=4, optimize=True, transparency=0)
        saved = Image.open(path)
        assert saved.mode == "P" and saved.size == (64, 128)
        assert saved.getpalette()[:48] == palette and saved.info.get("transparency") == 0
        assert saved.tobytes() == anim.tobytes()
        images.append(anim)
    preview(*images)


if __name__ == "__main__":
    main()
