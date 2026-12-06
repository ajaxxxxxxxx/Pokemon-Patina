# Developer-only asset library

Start with [CATALOG.md](CATALOG.md) for descriptions and [catalog.json](catalog.json) for searchable records, tags, usage status, source coordinates and checksums. [PROVENANCE.md](PROVENANCE.md) records source terms and AI disclosures. Search by ID, role, appearance, source, category or status before requesting new artwork.

- `trainer_library/converted/`: converted trainer candidates, one directory per ID.
- `item_library/converted/`: Openmon icons and Mangrove laboratory props.
- `contact_sheets/`: visual indexes for trainers and items.
- `patina-regional-sprites.png`: regional Pokémon visual reference.

All these files are outside the engine graphics tree and do not constitute active ROM registrations. Mangrove is assigned but pending registration. Individual catalog paths are relative to the repository root. Use the conversion tool at `tools/trainer_sprites/sheet_converter.py` with the original archives locally; do not redistribute the unchanged Mad Professor pack. See repository licensing and source notices before reuse.
