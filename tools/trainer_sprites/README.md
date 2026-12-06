# Trainer sprite library
Developer-only staging, not ROM registration. Based on CAP's preview/apply and attribution gate, and regional palette's index-preserving preview. Keep originals immutable; variants are separate. Do not import an entire resource pack without checking each sprite's authorship and terms.

Use Python 3.12 and requirements.txt. Prepare source PNGs locally in trainer-input/ (do not commit unreviewed downloads). Record the exact source URL, original artist(s), curator(s) and evidence in each asset record, including why a curator is absent. If original art is not already GBA-ready, retain original source hash and attribution in the research notes; prepare the indexed crop manually and record its hash in the manifest. No automatic resizing or palette reduction. The SHA256 in the manifest pins the supplied PNG. Permission must explicitly allow redistribution; derivatives need separate approval. Owner approval and reviewed attribution are required for intake. Existing credits are appended, never regenerated.

Example config (placeholders, not approved):
```json
{"id":"example","assets":{"front":{"file":"example.png","frame":[64,64],"grid":[1,1],"sha256":"REPLACE","source_url":"https://example.org/art","terms_url":"https://example.org/terms","artists":["REPLACE"],"curators":["REPLACE"],"artist_note":"Exact artist evidence","curator_note":"Thread author evidence, or reason none applies","permission":"unverified","reviewed":false,"owner_approved":false,"allow_derivatives":false}}}
```
Use back and overworld keys independently. Back frames 64x64; overworld frame dimensions and grid explicit, multiples of 8; animation order must be reviewed against target engine before registration. Missing kinds stay missing. Index zero must be transparent. All PNGs must be indexed <=16 colors. 
```sh
python tools/trainer_sprites/library.py import config.json --inputs trainer-input --output /tmp/trainer-preview
python tools/trainer_sprites/library.py import config.json --inputs trainer-input --output /tmp/trainer-apply --apply
```
Apply creates assets/trainer_library/originals/<id> and appends design-notes/credits.txt. Commit together after review.

Variant example:
```json
{"id":"example-patina","base":"example","edits":{"front":{"palette":{"3":[160,96,48]},"protect":[1,2],"pixels":[[10,12,4,5]]}},"approved":false}
```
Palette mappings explicit per sprite type, so unrelated skin/hair colors are not changed automatically. Pixel edits are x,y,expected old index,new index; no silhouette or transparency changes. All existing sprite types are copied, even unchanged ones. Preview, review each frame, set approved=true and approved_hashes to a mapping of kind to SHA256 of each approved PNG. Apply with fresh output directory. Original artists and curators inherited, edits recorded.
```sh
python tools/trainer_sprites/library.py variant variant.json --output /tmp/variant-preview
python tools/trainer_sprites/library.py variant variant.json --output /tmp/variant-apply --apply
```
The library is outside engine to avoid consuming trainer IDs/ROM space. A later registration step must follow engine-specific front/back/object event tables, frame ordering and palette tags, and compile/playtest. No automatic engine registration yet. GitHub workflows validate and preview only, never auto-commit. For CI previews put already approved input PNGs and configs in tracked staging paths only when redistribution is verified; use local preview for unapproved assets.
