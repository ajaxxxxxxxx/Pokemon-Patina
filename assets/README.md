# Developer-only asset library

Start with [CATALOG.md](CATALOG.md) for descriptions and [catalog.json](catalog.json) for searchable records, tags, usage status, source coordinates and checksums. [PROVENANCE.md](PROVENANCE.md) records source terms and AI disclosures. Search by ID, role, appearance, source, category or status before requesting new artwork.

- `trainer_library/converted/`: converted trainer candidates, one directory per ID.
- `item_library/converted/`: Openmon icons and Mangrove laboratory props.
- `Fusiondex/`: selected third-party Pokémon fusion sprite references; exact variant filenames preserved.
- `contact_sheets/`: visual indexes for trainers, items, and [FusionDex references](contact_sheets/fusiondex-preview.png).
- `patina-regional-sprites.png`: regional Pokémon visual reference.

All these files are outside the engine graphics tree and do not constitute active ROM registrations. Mangrove and the selected Screensmith visuals are tracked in the catalog; see its casting shortlist for reserved or conditional roles. Reference-only sprites are not cleared for in-engine reuse. Individual catalog paths are relative to the repository root. Use the conversion tool at `tools/trainer_sprites/sheet_converter.py` with the original archives locally; do not redistribute the unchanged Mad Professor pack. See repository licensing and source notices before reuse.

- [Tuxemon trainer sheets](trainer_library/tuxemon/README.md) include battle and overworld previews, a separate searchable CSV and source credits.
