#!/usr/bin/env python3
"""Install checksum-pinned Pory tools for Linux x86-64 and WSL2."""
import argparse
import hashlib
import json
import platform
import shutil
import tempfile
import urllib.request
import zipfile
from pathlib import Path, PurePosixPath

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
LOCK = json.loads((HERE / "versions.json").read_text())

def install(name):
    spec = LOCK[name]
    dest = ROOT / "engine" / "tools" / name
    dest.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        archive = Path(tmp) / "release.zip"
        with urllib.request.urlopen(spec["url"], timeout=120) as response, archive.open("wb") as out:
            shutil.copyfileobj(response, out)
        if hashlib.sha256(archive.read_bytes()).hexdigest() != spec["sha256"]:
            raise RuntimeError(f"{name}: archive checksum mismatch")
        with zipfile.ZipFile(archive) as z:
            wanted = [name] + (["porytiles-legacy"] if name == "porytiles" else [])
            for binary in wanted:
                matches = [f for f in z.infolist() if not f.is_dir() and PurePosixPath(f.filename).name == binary]
                if len(matches) != 1:
                    raise RuntimeError(f"{name}: expected exactly one {binary}, got {len(matches)}")
                target = dest / binary
                with z.open(matches[0]) as source, target.open("wb") as out:
                    shutil.copyfileobj(source, out)
                target.chmod(0o755)
        print(f"Installed {name} {spec['version']} at {dest}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tool", nargs="?", choices=["all", *LOCK], default="all")
    args = parser.parse_args()
    if platform.system() != "Linux" or platform.machine() not in ("x86_64", "AMD64"):
        parser.error("Use Linux x86_64 or WSL2 x86_64; other platforms need upstream binaries.")
    for name in LOCK if args.tool == "all" else [args.tool]:
        install(name)
