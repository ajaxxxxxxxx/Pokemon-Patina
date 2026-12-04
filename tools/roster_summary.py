#!/usr/bin/env python3
"""Report new species and changes to existing species' battle summaries."""
import argparse
import json
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASELINE = "f25c8104e519c43d494251205e3f296fdc785df6"
DIR = "engine/src/data/pokemon/species_info"
STATS = ("HP", "Attack", "Defense", "SpAttack", "SpDefense", "Speed")
# Planned relationships not yet expressed by engine evolution metadata.
FAMILIES = """
CAUSTLOOM CORROSTORM
SULFLET SULFURMANDER
RADION ISOTORE
FILAMITE INCANDENT
WISPY WISPUR WISPFUL
VOLTACID PLUMBOLT ACCUMULACID
DRUMUCK BARROTTEN VATOXIC
INCHID ACIDCOIL CORROSAUR
HELIOSNORE SOLARCENY
CHARMITE CHARMOTH
VIALIT FLASKOR RETORTOX
CUCORROSIVE PICKLEVAT
VITRIOL VITRIOL_PRIMAL
CORSOLA_PATINA CAUSTOLA
""".strip().splitlines()

def git(*args):
    return subprocess.check_output(["git", "-C", str(ROOT), *args], text=True)

def sources(ref):
    if ref:
        paths = git("ls-tree", "-r", "--name-only", ref, DIR).splitlines()
        return [git("show", f"{ref}:{p}") for p in paths if p.endswith("_families.h")]
    return [p.read_text(encoding="utf-8") for p in sorted((ROOT / DIR).glob("*_families.h"))]

def preprocess(source, cc, generation):
    # Enable all species/form families, regardless of demo availability.
    flags = set(re.findall(r"\bP_[A-Z0-9_]+\b", source))
    defs = {k: 1 for k in flags}
    defs.update({k: generation for k in flags if k.startswith("P_UPDATED_")})
    defs.update({f"GEN_{n}": n for n in range(1, 10)})
    defs.update(GEN_LATEST=generation, GEN_CHAMPIONS=10, TRUE=1, FALSE=0)
    return subprocess.check_output(
        [cc, "-E", "-P", "-x", "c", *[f"-D{k}={v}" for k,v in sorted(defs.items())], "-"],
        input=source, text=True)

def balanced_arguments(source, pattern):
    match = re.search(pattern, source)
    if not match:
        return None
    start = match.end()
    depth = 0
    args = []
    for i in range(start, len(source)):
        char = source[i]
        if char == "(":
            depth += 1
        elif char == ")":
            if depth == 0:
                args.append(source[start:i].strip())
                return args
            depth -= 1
        elif char == "," and depth == 0:
            args.append(source[start:i].strip())
            start = i + 1
    raise ValueError("Unclosed argument list: " + source[match.start():match.start()+100])

def fields(source):
    # CPP expands local species macros and picks the generation-specific branches.
    parts = re.split(r"(?m)^\s*\[SPECIES_(\w+)\]\s*=\s*", source)
    result = {}
    for i in range(1, len(parts), 2):
        sid, body = parts[i:i+2]
        def field(key):
            m = re.search(r"\." + key + r"\s*=\s*([^,\n]+)", body)
            return m.group(1).strip() if m else None
        stats = [field("base"+k) for k in STATS]
        types = balanced_arguments(body, r"\.types\s*=\s*MON_TYPES\(")
        abilities = re.search(r"\.abilities\s*=\s*\{([^}]*)\}", body)
        if not all(stats) or not types or not abilities:
            # Do not silently omit a changed/new entry with an unsupported initializer.
            result[sid] = None
            continue
        name = re.search(r'\.speciesName\s*=\s*_\("([^"]+)"\)', body)
        evos = re.search(r"\.evolutions\s*=\s*EVOLUTION\((.*?)\)\s*,", body, re.S)
        result[sid] = dict(id=sid, name=name.group(1) if name else sid.title(),
            stats=stats, types=types,
            abilities=abilities.group(1).split(","), dex=field("natDexNum"),
            evos=re.findall(r"SPECIES_(\w+)", evos.group(1)) if evos else [])
    return result

def load(ref, cc, generation):
    out = {}
    for source in sources(ref):
        for sid, row in fields(preprocess(source, cc, generation)).items():
            if sid in out:
                raise ValueError(f"Duplicate species initializer: {sid}")
            out[sid] = row
    return out

def evaluate(rows, cc):
    # A host C compiler resolves ternaries and C integer expressions correctly.
    # Use symbolic enum values rather than engine numeric IDs, which may move.
    valid = [r for r in rows.values() if r is not None]
    expressions = [x for r in valid for x in r["stats"] + r["types"] + r["abilities"]]
    symbols = sorted(set(re.findall(r"\b(?:ABILITY|TYPE)_[A-Z0-9_]+\b", " ".join(expressions))))
    lines = ["#include <stdio.h>", "enum { " + ", ".join(symbols) + " };", "int main(void) {"]
    for r in valid:
        expr = r["stats"] + r["types"] + r["abilities"]
        lines.append('printf("' + " ".join(["%d"]*len(expr)) + '\\n", ' + ", ".join(expr) + ");")
    lines.append("return 0;}")
    with tempfile.TemporaryDirectory() as tmp:
        src, exe = Path(tmp)/"summary.c", Path(tmp)/"summary"
        src.write_text("\n".join(lines))
        subprocess.run([cc, str(src), "-o", str(exe)], check=True)
        data = subprocess.check_output([str(exe)], text=True).splitlines()
    if len(data) != len(valid):
        raise ValueError("Compiler evaluation row count mismatch")
    for r, line in zip(valid, data):
        nums = list(map(int, line.split()))
        n = len(r["types"])
        r["stats"] = nums[:6]
        r["types"] = [symbols[x] for x in nums[6:6+n]]
        r["abilities"] = [symbols[x] for x in nums[6+n:]]
        r["bst"] = sum(r["stats"])
    return rows

def signature(r):
    return (r["stats"], list(dict.fromkeys(r["types"])),
            (r["abilities"] + ["ABILITY_NONE"]*3)[:3])

def label(r):
    sid, name = r["id"], r["name"]
    if sid.endswith("_MEGA"):
        name = "Mega " + name
    if "_PATINA" in sid:
        name = name.replace("Mega ", "Mega Patinian ", 1) if name.startswith("Mega ") else "Patinian " + name
    if sid.endswith("_PRIMAL"):
        name = "Primal " + name
    if sid == "CELEBI_PATINA":
        name = "Corrupted Celebi"
    # Disambiguate other regional/alternate forms by species identifier.
    if "_PATINA" not in sid and not sid.endswith(("_MEGA", "_PRIMAL")):
        suffix = sid.removeprefix(name.upper().replace(" ", "_") + "_")
        if suffix != sid:
            name += " (" + suffix.replace("_", " ").title() + ")"
    return name

def group(rows):
    parent = {sid:sid for sid in rows}
    def find(s):
        while parent[s] != s:
            parent[s] = parent[parent[s]]
            s = parent[s]
        return s
    def join(a,b):
        if a in parent and b in parent:
            parent[find(b)] = find(a)
    for sid, r in rows.items():
        for evo in r["evos"]:
            join(sid,evo)
        for suffix in ("_MEGA","_PRIMAL"):
            if sid.endswith(suffix):
                join(sid,sid[:-len(suffix)])
    for family in FAMILIES:
        members = family.split()
        for sid in members[1:]:
            join(members[0],sid)
    groups = {}
    for sid,r in rows.items():
        groups.setdefault(find(sid),[]).append(r)
    return sorted((sorted(g,key=lambda r:(r["bst"],r["id"])) for g in groups.values()),
                  key=lambda g:(max(r["bst"] for r in g),g[0]["id"]))

def markdown(groups, spread):
    lines = ["| Species name | Type | Ability(s) | " + ("Base stats (BST)" if spread else "BST") + " |",
             "|---|---|---|---:|"]
    for i,g in enumerate(groups):
        if i:
            lines.append("| | | | |")
        for r in g:
            types = "/".join(x.removeprefix("TYPE_").title() for x in dict.fromkeys(r["types"]))
            seen, abilities = set(), []
            for slot,a in enumerate(r["abilities"]):
                if a == "ABILITY_NONE" or a in seen:
                    continue
                seen.add(a)
                abilities.append(("HA " if slot == 2 else "") + a.removeprefix("ABILITY_").replace("_"," ").title())
            stat = str(r["bst"])
            if spread:
                stat = "/".join(map(str,r["stats"])) + f" ({stat})"
            lines.append(f"| {label(r)} | {types} | {', '.join(abilities)} | {stat} |")
    return "\n".join(lines)+"\n"

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--baseline", default=BASELINE, help="Git revision of original engine")
    p.add_argument("--ref", help="Compare a Git revision instead of the working tree")
    p.add_argument("--generation", type=int, default=9, choices=range(1,10))
    p.add_argument("--cc", default="cc", help="Host C compiler (not ARM cross compiler)")
    p.add_argument("--spread", action="store_true", help="Include six stats in HP/Atk/Def/SpA/SpD/Spe order")
    p.add_argument("--format", choices=["markdown","json"], default="markdown")
    p.add_argument("--output", type=Path)
    args = p.parse_args()
    before, after = [load(ref,args.cc,args.generation) for ref in (args.baseline,args.ref)]
    # Ignore identical unsupported upstream entries, but fail on new unsupported entries.
    unsupported = [sid for sid,r in after.items() if r is None and sid not in before]
    if unsupported:
        p.error("Unsupported new species initializer(s): " + ", ".join(unsupported))
    before,after = evaluate(before,args.cc),evaluate(after,args.cc)
    changes = {}
    for sid,r in after.items():
        if r is None:
            if before.get(sid) is not None:
                p.error("Unsupported changed initializer: "+sid)
            continue
        if sid in before and before[sid] is None:
            p.error("Cannot compare upstream initializer: "+sid)
        if sid not in before or signature(r) != signature(before[sid]):
            r["change"] = "new" if sid not in before else "changed"
            changes[sid] = r
    groups = group(changes)
    output = markdown(groups,args.spread) if args.format == "markdown" else json.dumps(groups,indent=2)+"\n"
    if args.output:
        args.output.write_text(output,encoding="utf-8")
    else:
        print(output,end="")

if __name__ == "__main__":
    main()
