# Batch 2 — Sprite management and graphics infrastructure

Branch: PatinaUpstreamIntegration. Pre-batch baseline 1d0a1017273390e512dfaecbc893b940e60d59f8. Recovery 7c89a66ef2f3ed7ba7f47dfcc9c4363764367dda remains untouched.

## Implemented / retained
- #11007 (14a2136c8d7f1907fa0dc87d184800f799e6c899): all three affected files (include/sprite.h, src/sprite.c, src/battle_anim_throw.c) match exact upstream postimages; no replay. Sprite estimated 68 → 72 bytes and SpriteTemplate 28 → 32 on ARM32; gSprites actually has MAX_SPRITES + 1 = 65 entries, so 260 bytes additional array storage (64 usable slots plus sentinel). Confirm compiler layout and memory map before declaring verified memory budget.
- #11188 (3790e9d2444363ae64cd84358abac5fbb744444d): all upstream hunks matched unique old contexts and were applied across 20 files, atomic commit b14bb703bb17f344d1ed308bc9dbac03478b0fd7. No asset replacement. Compiler validation outstanding; custom call sites outside upstream patch may still need corrections.
- #11218 (30a6554705182d29adc72c95ae1733ffe6f56de7): one raw Mega Staraptor icon declaration found, icon renderer sets compressedFast TRUE. Changed extension to .4bpp.rlfast, commit 829398dc1682cc401e64650ad21c0394f7112d74; PNG unchanged. Before change 1881 declarations contained .4bpp.rlfast; regional declarations sampled already compressed. Compression group still needs remaining hunk/consumer verification.
- Patina weather guard commit 9515eaa71f277b5653951e33231f437f8214a32f: Acid Rain shares rain indicator; Meteor Shower has no approved art and is skipped rather than reaching missing-graphics assertion. Unrecognized weather enum NONE also skipped. Other assertion preserved. No new art; distinct indicators pending design. #11241 controller timing deferred to owning batch.
- Custom type sheets PNG IHDR: 8x208 and 8x192, indexed bit depth 4. Sheet 1 = 13 8x16 frames, 832 bytes decompressed; sheet 2 = 12 frames, 768 bytes. Acid/Sound/Crystal offsets 20/22/24 on palette 1, Magic/Cosmic offsets 20/22 on palette 2. gTypesInfo palette selection agrees. Persistent type sprites non-reclaimable by default; B_SHOW_TYPES SHOW_TYPES_ALWAYS retained.
- Healthbox and regional art preservation: pre-batch comparison through 9515eaa reports 22 changed files, none under engine/graphics/. Healthbox source references preserved; visual validation outstanding.

## Upstream artwork review
- #10930: 17 added/modified artwork files match upstream postimage (8 UI assets, 9 weather indicator PNGs); old combined weather_indicators.png absent as in target. battle_interface.c divergent because Patina has custom mappings and other changes; current code uses split indicator files.
- #10766: 21 upstream Tera icon PNGs match target; graphics_file_rules.mk and summary source divergent, preserve custom type sheet. Tera gameplay not enabled by this batch; remaining source compatibility review pending.
- #11043: six battle info asset files match upstream; battle info header/source divergent, retain custom type handling and review remaining hunks.
- Pinned original-to-master graphics path comparison: 179 target matches, 57 original matches. No automatic replacement of 57 original-state paths: inspect asset changes in owning sprite batch (17), preserve approved Patina art.
- Remaining DMA3 IWRAM, compressor intermediate/final hunk, battle info and Tera summary compatibility checks not proven complete; do not replay entire compression group. No claim of runtime equivalence.

## Validation
Full regression requested via c036f8e84cb0119b56aea505639340fb0d988e1d (suite=all). Results not yet verified. Existing test exclusions retained. Need build/compiler diagnostic review, memory map/struct layout confirmation, targeted in-game graphics smoke test (weather including Meteor Shower, type icons, healthbox singles/doubles, regional icons/summary, sprite exhaustion). Batch 2 remains open until these checks and residual infrastructure reconciliation are complete.
