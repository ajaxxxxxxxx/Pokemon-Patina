# Patina CAP developer importer

Not part of the game build or release. Source downloads and previews live in ignored .work/. The script imports one approved species at a time; run base stages first. It repairs existing entries without allocating a new ID. Use Python 3.12 and install requirements.txt.

    python tools/cap_import/import_cap.py protowatt
    python tools/cap_import/import_cap.py protowatt --apply
    python tools/cap_import/check_assets.py protowatt

Review previews, report, palette reduction, unsupported moves and git diff before committing. Then repeat for krilowatt. Pushes validate the tracked assets. The manual GitHub Actions import runs this family, checks the files and pushes individual commits only after both pass. A non-fast-forward push fails rather than overwriting other work.

Scope: static battle sprites, shared normal/shiny index mapping, upstream species stats/types/abilities/egg groups/size, current level-up schedule and supported historical tutor/TM/egg moves. Existing engine placeholders remain for icons, overworld, footprints, cries, dex prose and other metadata not present upstream; individual attribution needs manual research. Mega Crucibelle and its stone are not handled by this version. Breezi, Fidgit, Flox and Shox are excluded from the approved roster. No ROM build is performed by this workflow. A palette reduction warning requires visual review. Source revisions are pinned. Do not publish raw downloads or previews. Final game graphics and credits remain tracked.

## Mandatory contributor attribution
Before importing any CAP species or form, complete attribution.json with independently verified design, stats, movepool, Pokédex, battle sprite (exact revision), shiny palette and competitive analysis credits, plus source URLs. If a role truly does not apply, document why and cite the source. Set reviewed=true only after verification. The importer fails closed when attribution is incomplete; no assets or species changes are applied. Other online assets also require owner approval and verified contributor credits in design-notes/credits.txt before import.
