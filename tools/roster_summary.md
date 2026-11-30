# Patina roster comparison

Run from the repository root:

```sh
python3 tools/roster_summary.py
python3 tools/roster_summary.py --spread --output patina-roster.md
python3 tools/roster_summary.py --format json --output patina-roster.json
```

Requires Python 3.9+, Git, and a native C compiler (cc/GCC/Clang).
No ROM build, devkitARM, network access, or Python packages are required.
The original Emerald Expansion 1.17.2 import commit is the default comparison baseline; use a full clone or fetch that commit if using a shallow clone.
The comparison includes added species and existing species with differences in the six stats, typing or ability slots. Moveset-only, sprite, cry and other metadata changes are intentionally excluded.
The script reports species data, not unpublished plans or encounter availability. It uses modern generation 9 stats by default and enables all species/form families for reporting. Use --baseline and --ref to compare alternate revisions.
Families are grouped by direct evolution links and Mega/Primal ID suffixes, supplemented by the planned relationships in FAMILIES for custom species not wired into evolution metadata yet.
