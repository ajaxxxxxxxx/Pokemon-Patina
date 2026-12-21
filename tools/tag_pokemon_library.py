#!/usr/bin/env python3
"""Populate developer-only Pokemon candidate palette and possible-type tags.

Run from repository root: python -m pip install Pillow
python tools/tag_pokemon_library.py
Color associations are suggestions, never canonical typing.
"""
import colorsys
import json
from collections import Counter
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
CATALOG = ROOT / "assets/catalog.json"
TYPE_HINTS = {
    "red": ["Fire", "Fighting"], "orange": ["Fire", "Ground"],
    "yellow": ["Electric"], "ochre": ["Ground", "Rock", "Acid"],
    "lime": ["Acid", "Grass", "Bug"], "green": ["Grass", "Bug"],
    "teal": ["Water", "Ice", "Crystal"], "cyan": ["Water", "Ice", "Crystal"],
    "blue": ["Water", "Flying"], "indigo": ["Cosmic", "Psychic", "Dragon"],
    "purple": ["Magic", "Psychic", "Poison", "Ghost", "Cosmic"],
    "pink": ["Fairy", "Psychic", "Magic"], "brown": ["Ground", "Rock", "Normal"],
    "gray": ["Steel", "Rock", "Normal"], "white": ["Ice", "Normal", "Flying"],
    "black": ["Dark", "Ghost"], "gold": ["Electric", "Steel", "Magic"],
}
# Sound has no dependable palette. Require explicit acoustic name evidence.
SOUND_WORDS = ("sound", "chime", "sonic", "phony", "orchestra", "choir",
               "music", "melody", "bell", "drum", "speaker", "siren", "song")

def color_name(rgb):
    r, g, b = (v / 255 for v in rgb)
    h, s, v = colorsys.rgb_to_hsv(r, g, b)
    h *= 360
    if v < .16: return "black"
    if s < .16: return "white" if v > .83 else "gray"
    if 15 <= h < 65 and v < .52: return "brown"
    if 35 <= h < 65 and s < .65 and v < .85: return "ochre"
    if h < 15 or h >= 345: return "pink" if s < .55 and v > .7 else "red"
    if h < 35: return "orange"
    if h < 65: return "gold" if v < .83 else "yellow"
    if h < 90: return "lime"
    if h < 155: return "green"
    if h < 185: return "teal"
    if h < 205: return "cyan"
    if h < 245: return "blue"
    if h < 270: return "indigo"
    if h < 315: return "purple"
    return "pink"

def palette(path):
    with Image.open(path) as src:
        im = src.convert("RGBA")
        # Exclude transparent pixels. For opaque sheets, remove only a uniform
        # corner background when it occupies a substantial fraction of pixels.
        px = list(im.getdata())
        corners = [im.getpixel(p) for p in [(0,0),(im.width-1,0),
                   (0,im.height-1),(im.width-1,im.height-1)]]
        bg = corners[0] if len(set(corners)) == 1 and px.count(corners[0]) > len(px)*.20 else None
        counts = Counter(color_name(p[:3]) for p in px if p[3] >= 128 and p != bg)
        total = sum(counts.values())
        if not total: return {}
        return {k: round(v/total,4) for k,v in counts.most_common()
                if v/total >= .08}

def main():
    records = json.loads(CATALOG.read_text(encoding="utf-8"))
    success = failed = 0
    for r in records:
        if r.get("category") != "pokemon_sprite": continue
        files = r["assets"]["files"]
        # Never derive normal typing suggestions from shiny variants or icons.
        candidates = [f for f in files if f["variant"] == "normal" and f["role"] == "front"]
        if not candidates:
            candidates = [f for f in files if f["variant"] == "normal" and f["role"] == "back"]
        if not candidates:
            candidates = [f for f in files if f["variant"] == "normal" and f["role"] == "unclassified"]
        tags = [t for t in r["tags"] if not t.startswith(("color:", "possible_type:")) and t != "color_review_pending"]
        r["possible_elemental_types"] = []
        r["color_tag_status"] = "pending_pixel_analysis"
        r.pop("palette_evidence", None)
        if not candidates:
            r["tags"] = tags + ["color_review_pending"]
            failed += 1
            continue
        try:
            evidence = [{"path": f["path"], "colors": palette(ROOT / f["path"])} for f in candidates]
        except (OSError, ValueError) as exc:
            r["color_tag_error"] = str(exc)
            r["tags"] = tags + ["color_review_pending"]
            failed += 1
            continue
        colors = sorted({c for e in evidence for c in e["colors"]})
        types = sorted({t for c in colors for t in TYPE_HINTS[c]})
        if any(word in r["description"].lower() for word in SOUND_WORDS):
            types = sorted(set(types) | {"Sound"})
            tags.append("sound_name_hint")
        r["palette_evidence"] = evidence
        r["possible_elemental_types"] = types
        r["color_tag_status"] = "heuristic_review_required" if colors else "empty_palette_review"
        r["tags"] = list(dict.fromkeys(tags + ["color:"+c for c in colors] +
                                        ["possible_type:"+t.lower() for t in types]))
        r.pop("color_tag_error", None)
        success += bool(colors)
        failed += not bool(colors)
    CATALOG.write_text(json.dumps(records, indent=2, ensure_ascii=False)+"\n", encoding="utf-8")
    print(f"Palette candidates processed: {success}; unresolved: {failed}")

if __name__ == "__main__":
    main()
