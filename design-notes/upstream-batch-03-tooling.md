# Batch 3 — Build, tooling, strings and developer consistency

Static reconciliation complete; compile and regression validation pending. Branch PatinaUpstreamIntegration, pre-batch head `ab8da5abddabffaa68ac7110883f7d4f71e24035`, source migration `77f675cf6ca213b2c4fdef31c38f4a0a71c733e8`. Pinned upstream master `8a4b07c325b9dc50dd57be04c857c779db2e5ea8`. No new workflow requested.

## Scope and method

All 26 Batch 3 ledger entries reviewed, covering 126 distinct paths. Initially 65 paths matched their latest Batch 3 source postimage; after migration 76 do. Divergent source files were checked against upstream hunk contexts rather than replaced wholesale. The consolidated String Builder merge's first-parent diff was applied once, not replaying its intermediates. Preserve custom configs, mechanics, artwork, test exclusions, and project policy.

## Imported changes

- #11154 (ledger 268, `0202ad1857ede52b1ed3de88402c5a19d7a01765`): all 12 changes applied atomically. Eleven resulting files match upstream blob SHAs exactly, including the new 464-line test/string_util.c, string utility implementation, headers, preprocessor, and test runner. Only main_menu.c differs due to surrounding Patina changes; its save-time formatting hunk is exact. The merge-only candidate (main_menu.c, different blob from both parents) was checked in context. Includes %i / %u mGBA logging (entry 224), MAYBE_COMPOUND_STRING, IF_EMPTY macros, function-test PARAMETRIZE_AUTOLABEL, EXPECT diagnostics and EXPECT_STR_EQ, shared CountDigits and StringBuilder APIs, compatibility conversion wrappers, TV helper relocation, and time display migration. Battle PARAMETRIZE remains its dedicated runner override; existing Patina tests and exclusions untouched. Source tests imported but not executed.
- #11202 (ledger 287, `e5b228acce17b770bedcdad4933f46ff7f3d474a`): mining_minigame.d now depends on objects.h, while mining_minigame.o depends on .d, enums.h and tile_data.h. Preserved adjacent custom pokemon.o dependency on patina_regional_level_up.h. No other Makefile edits.

## Retained source and policy

- #10632: -Wimplicit-fallthrough already enabled, relevant annotations present. Context variations in battle_ai_main.c, battle_main.c, battle_script_commands.c and battle_util.c reflect newer APIs / custom surrounding code. The wireless setup case now explicitly breaks, matching pinned master; do not restore obsolete fallthrough.
- #10875: unified Emerald/FRLG variable preprocessing present. Two safari variable differences are superseded by later layout: both current vars headers match pinned master byte-for-byte. Patina variable configuration preserved.
- Other documentation, consistency, compiler, font height and developer tooling patches: latest postimages or full hunk contexts already present; no replay. Preserve current project-specific issue templates, policy and terminology. FONT_SMALL_NARROW remains at the existing 13-pixel glyph height.
- No asset, game configuration, AI scoring, weather mechanic, learnset or workflow request changes in the migration commit.

## Per-entry disposition

| Ledger | Source | Description | Disposition |
|---|---|---|---|
| 18 | [be665567c0db](https://github.com/rh-hideout/pokeemerald-expansion/commit/be665567c0db3b4015cbbab7ad41c22193238e83) | Added spaces between StringCopy parameters for consistency (#10739) | Retained; relevant postimages / contexts present |
| 70 | [996935e73cdd](https://github.com/rh-hideout/pokeemerald-expansion/commit/996935e73cdd6a07c278da770b8d99cec8c1b743) | Remove comments at the end of each scrcmd (#10855) | Retained; relevant postimages / contexts present |
| 87 | [fc7c55719d33](https://github.com/rh-hideout/pokeemerald-expansion/commit/fc7c55719d333a7961c21f0a9f0a6766763cd85b) | feat(cflags): add -Wimplicit-fallthrough (#10632) | Retained; relevant postimages / contexts present |
| 98 | [825fcf7ac522](https://github.com/rh-hideout/pokeemerald-expansion/commit/825fcf7ac5227fbddc385437090e8998ce441e12) | Fix old compiler maybe-uninitialized in daycare.c (#10938) | Retained; relevant postimages / contexts present |
| 106 | [4d77efbcf576](https://github.com/rh-hideout/pokeemerald-expansion/commit/4d77efbcf576c83755f3bd02f3f1c3ac723f47e4) | Preprocing variables between Emerald and FRLG (#10875) | Retained; relevant postimages / contexts present |
| 112 | [4e855017fe4f](https://github.com/rh-hideout/pokeemerald-expansion/commit/4e855017fe4f270f7d5751af1ee650ad43291bf0) | remove unused #undef in debug.c (#10961) | Retained; relevant postimages / contexts present |
| 136 | [c460a8661dfa](https://github.com/rh-hideout/pokeemerald-expansion/commit/c460a8661dfa0598ae25d42a968c690ecbf489c6) | how_to_new_move.md Clarification (#10920) | Retained; relevant postimages / contexts present |
| 163 | [a4529f69e541](https://github.com/rh-hideout/pokeemerald-expansion/commit/a4529f69e541bca57e3c715c7d89b7a2063fd46a) | fix make clean when learnset helper is disabled (#11008) | Retained; relevant postimages / contexts present |
| 164 | [a09c828ad192](https://github.com/rh-hideout/pokeemerald-expansion/commit/a09c828ad19246cdb17a065957ca6a203ce2f915) | Handles target when usiang ai logs (#8244) | Retained; relevant postimages / contexts present |
| 166 | [68b33f85c404](https://github.com/rh-hideout/pokeemerald-expansion/commit/68b33f85c404d74150a9e7a66c820870122873f7) | Increase FONT_SMALL_NARROW glyph height to 13 (#11067) | Retained; relevant postimages / contexts present |
| 171 | [473cd451145f](https://github.com/rh-hideout/pokeemerald-expansion/commit/473cd451145f5bf47b6e3049ecf1eb12d392eec9) | Adjust how to move (#11078) | Retained; relevant postimages / contexts present |
| 185 | [12ea58201946](https://github.com/rh-hideout/pokeemerald-expansion/commit/12ea582019465cd83062558d325a956789187669) | Fix compile on older compilers (#11101) | Retained; relevant postimages / contexts present |
| 186 | [9c2c090de9dc](https://github.com/rh-hideout/pokeemerald-expansion/commit/9c2c090de9dccf57d2b16a484005bd729ba2318c) | update LLM / AI policy (#11105) | Retained; relevant postimages / contexts present |
| 206 | [e8320fe81b00](https://github.com/rh-hideout/pokeemerald-expansion/commit/e8320fe81b000fcda7e873d6ffe815eb5765d8a7) | INSTALL.md edits (#10215) | Retained; relevant postimages / contexts present |
| 210 | [4c02ec6ed838](https://github.com/rh-hideout/pokeemerald-expansion/commit/4c02ec6ed83830db5a5f754491707e1ca1688be7) | fix: resolve multiple build failures (#11131) | Retained; relevant postimages / contexts present |
| 222 | [f878591dfb6a](https://github.com/rh-hideout/pokeemerald-expansion/commit/f878591dfb6ae73b1da1eee27115a0461a5c8ffa) | mon -> POKéMON (#11145) | Retained; relevant postimages / contexts present |
| 224 | [cc141202f662](https://github.com/rh-hideout/pokeemerald-expansion/commit/cc141202f66289a4552cf3bb7c908d530c3635b4) | Test_MgbaPrintf: Support %i and %u | Integrated once via #11154 |
| 225 | [7d8ef718de4a](https://github.com/rh-hideout/pokeemerald-expansion/commit/7d8ef718de4ab8f2f3b07bca14b8dd04d6109b43) | preproc: MAYBE_COMPOUND_STRING | Integrated once via #11154 |
| 262 | [0e4181affcf7](https://github.com/rh-hideout/pokeemerald-expansion/commit/0e4181affcf7573b57c8be3ac054fb6e13228526) | IF_EMPTY* | Integrated once via #11154 |
| 263 | [6e0fd7a2492f](https://github.com/rh-hideout/pokeemerald-expansion/commit/6e0fd7a2492f9eb1a949f4de9d891762848c1c61) | PARAMETRIZE_AUTOLABEL | Integrated once via #11154 |
| 264 | [6cd678c7e27e](https://github.com/rh-hideout/pokeemerald-expansion/commit/6cd678c7e27e0fac1188c3d1f6b133d5f7fbee84) | EXPECT_*: Minor fixes | Integrated once via #11154 |
| 265 | [51487e665491](https://github.com/rh-hideout/pokeemerald-expansion/commit/51487e665491f493df0450a2dabba08195684fbd) | EXPECT_STR_EQ | Integrated once via #11154 |
| 266 | [51dd6a722074](https://github.com/rh-hideout/pokeemerald-expansion/commit/51dd6a722074ee519059ad1b560bc3d228f21b2e) | StringBuilder | Integrated once via #11154 |
| 267 | [b846cafb7456](https://github.com/rh-hideout/pokeemerald-expansion/commit/b846cafb7456373991f98229078bac7f07f91718) | migrate main_menu.c to StringBuilder | Integrated once via #11154 |
| 268 | [0202ad1857ed](https://github.com/rh-hideout/pokeemerald-expansion/commit/0202ad1857ede52b1ed3de88402c5a19d7a01765) | String Builder API (#11154) | Integrated once via #11154 |
| 287 | [e5b228acce17](https://github.com/rh-hideout/pokeemerald-expansion/commit/e5b228acce17b770bedcdad4933f46ff7f3d474a) | Force scaninc to occur after mining data files have been generated (#11202) | Applied dependency hunk, preserved custom Makefile |

## Remaining gates

- Compile diagnostics, particularly generic CountDigits consumers, preproc literal handling, test framework macro compatibility and generated mining dependency order.
- Run the new StringBuilder tests and existing Patina regression suite only when requested. No passing result claimed. Main menu time and text rendering require in-game smoke verification.
- Batch 2's pending runtime checks remain open; Batch 3 source migration is not proof of runtime parity.
