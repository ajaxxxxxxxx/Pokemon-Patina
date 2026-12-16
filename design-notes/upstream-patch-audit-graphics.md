# Batch 1 patch-level audit — graphics and sprite infrastructure

Recovery commit: 7c89a66ef2f3ed7ba7f47dfcc9c4363764367dda. See upstream-tree-audit.md for complete tree comparison. This report compares actual upstream commit file postimages, target blobs, and selected changed lines in divergent Patina files. Target blob match is not by itself proof of an intermediate change's semantic equivalence. Line presence is evidence, not a full context or runtime test.

| Upstream | Changed paths | Evidence | Disposition |
|---|---:|---|---|
| [#11007](https://github.com/rh-hideout/pokeemerald-expansion/commit/14a2136c8d7f1907fa0dc87d184800f799e6c899) | 3 | All three exact commit postimages | Already present; no replay |
| [#11188](https://github.com/rh-hideout/pokeemerald-expansion/commit/3790e9d2444363ae64cd84358abac5fbb744444d) | 20 | 16 match master, four divergent retain old call sites | Partial/missing; Batch 2 |
| [#10783](https://github.com/rh-hideout/pokeemerald-expansion/commit/b43c496c7e8eb186a0418f1aaaa0580cb3cfda04) | 34 | 17 exact postimages, five upcoming, three master, nine divergent; eight divergent text patches checked | Infrastructure substantially present; graphics header still requires inspection |
| [#11147](https://github.com/rh-hideout/pokeemerald-expansion/commit/a80943b1be81c5e10978ca6a7900db6cac294736) | 1 | All added assertion/return lines present in divergent battle_interface.c | Present by line evidence; verify context and custom indicators |
| [#11241](https://github.com/rh-hideout/pokeemerald-expansion/commit/8a4b07c325b9dc50dd57be04c857c779db2e5ea8) | 2 | Old call remains in battle_main.c; new call absent in battle_controller_player.c | Missing; adapt Batch 12 |
| [#11218](https://github.com/rh-hideout/pokeemerald-expansion/commit/30a6554705182d29adc72c95ae1733ffe6f56de7) | 1 | Old .4bpp Mega Staraptor icon declaration present, .4bpp.rlfast replacement absent | Missing; Batch 2 |
| [#11194](https://github.com/rh-hideout/pokeemerald-expansion/commit/5a69f89eadfd02bc8261debef14a0e7d4acf0e18) | 8 | Four exact postimages; four divergent: data/battle_scripts_1.s, src/battle_anim.c, src/battle_move_resolution.c, src/battle_script_commands.c | Recorded adapted backport; regression verification still required |

## Concrete remaining changes

Palette enforcement: src/field_specials.c retains both address-of-array LoadPalette calls for sDeoxysRockPalettes; src/main_menu.c retains both unindexed sBirchSpeechBgPals calls; src/pokedex_plus_hgss.c retains two u32 colors and separate LoadPalette calls rather than u16 color[3]; src/pokemon_summary_screen.c retains &gPPTextPalette. Adapt only the relevant call sites, verify LoadPalette declaration and all consumers, preserve custom graphics.

Compression: all meaningful added lines and no meaningful removed lines found in eight divergent paths (.gitignore, Makefile, include/config/overworld.h, include/config/wild_encounter.h, src/battle_anim.c, src/battle_script_commands.c, src/data/pokemon/species_info.h, src/pokemon_storage_system.c). Ninth divergent path src/data/graphics/pokemon.h lacked a textual patch in commit metadata; inspect declaration families and custom icons before asserting full parity. Mega Staraptor correction independently missing. Do not replay entire compression series.

Weather popup: retain custom indicator assets and weather mapping; move call only after confirming controller and battle action timing. Missing-GFX assertion already present by line evidence; test valid and unsupported weather paths.

## Next steps

This is seven commit checks, not an exhaustive audit of the 303-entry ledger. Other graphics patches and all remaining architecture and bugfix patches still need review. No engine edits or tests in this preparation commit.
