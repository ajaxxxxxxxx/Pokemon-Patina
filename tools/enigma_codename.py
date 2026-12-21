#!/usr/bin/env python3
"""Choose a build codename from the ROM's actual word banks and glyph widths."""
from pathlib import Path
import argparse
import re
import secrets

ROOT = Path(__file__).resolve().parents[1]


def valid_names():
    source = (ROOT / "engine/src/field_specials.c").read_text()
    fonts = (ROOT / "engine/src/fonts.c").read_text()
    charmap = (ROOT / "engine/charmap.txt").read_text()
    def bank(label):
        block = re.search(r"static const u8 " + label + r"\[\]\[16\]\s*=\s*\{(.*?)\};", source, re.S)
        if not block:
            raise ValueError(f"Missing name bank: {label}")
        words = re.findall(r'_\("([A-Za-z]+)"\)', block[1])
        if len(words) != len(re.findall(r'_\(', block[1])) or not words:
            raise ValueError(f"Unsupported or empty name bank: {label}")
        return words

    table = re.search(r"gFontNarrowLatinGlyphWidths\[\]\s*=\s*\{(.*?)\};", fonts, re.S)
    widths = [int(n) for n in re.findall(r"\d+", table[1])]
    glyphs = {ch: int(value, 16) for ch, value in re.findall(r"^'([A-Za-z !])'\s*=\s*([0-9A-Fa-f]{2})\s*$", charmap, re.M)}
    limit = re.search(r"#define ENIGMA_NAME_MAX_WIDTH \((\d+) \* (\d+) - (\d+)\)", source)
    max_width = int(limit[1]) * int(limit[2]) - int(limit[3])
    def width(name):
        return sum(widths[glyphs[ch]] for ch in name)

    names = [f"{first} {second}!" for first in bank("sEnigmaFirstNames")
             for second in bank("sEnigmaSecondNames")]
    return [name for name in names if width(name) <= max_width]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--github-output", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    names = valid_names()
    if not names:
        raise SystemExit("No valid Enigma codenames")
    name = secrets.choice(names)
    slug = name.rstrip("!").replace(" ", "-")
    print(f"PATINA_CODENAME={name}")
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(name + "\n")
    if args.github_output:
        with args.github_output.open("a") as out:
            out.write(f"name={name}\nslug={slug}\n")


if __name__ == "__main__":
    main()
