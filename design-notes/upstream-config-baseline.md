# Batch 1 configuration audit — pinned recovery baseline

Patina recovery: 7c89a66ef2f3ed7ba7f47dfcc9c4363764367dda
Original upstream: 79dd436920845ebc145577649de624f65298c209
Master: 8a4b07c325b9dc50dd57be04c857c779db2e5ea8
Upcoming: b53cd9fafbce919ca5d46471bc2310e08d78f407

All 27 headers under engine/include/config compared by Git blob identity across four pinned refs. 14 match upcoming; 13 differ. Five formerly changed/new headers match both targets: ai.h, auto_update.h, battle_info.h, bxpy.h, mining_minigame.h. Nine other headers match all four refs. This proves file identity, not implementation parity.

## Exact macro inventory, first three headers

Values below are extracted from pinned source, not design assumptions. Preserve current values unless explicitly approved otherwise. Columns: macro | Patina | original | upcoming. Absent means no matching object-like definition detected. Conditional definitions and implementation semantics still require review.

| Macro | Patina | Original | Upcoming |
|---|---|---|---|
| B_PARALYSIS_CHANCE | GEN_9 | GEN_LATEST | GEN_LATEST |
| B_TRAINER_EXP_MULTIPLIER | GEN_6 | GEN_LATEST | GEN_LATEST |
| B_SPLIT_EXP | GEN_5 | GEN_LATEST | GEN_LATEST |
| B_SLEEP_TURNS | GEN_4 | GEN_LATEST | GEN_LATEST |
| B_MINIMIZE_EVASION | GEN_4 | GEN_LATEST | GEN_LATEST |
| B_PROTEAN_LIBERO | GEN_8 | GEN_LATEST | GEN_LATEST |
| B_DISGUISE_HP_LOSS | GEN_7 | GEN_LATEST | GEN_LATEST |
| B_FLAG_INVERSE_BATTLE | FLAG_TEMP_10 | 0 | 0 |
| B_ANIMATE_MON_AFTER_FAILED_POKEBALL | FALSE | TRUE | TRUE |
| B_CATCH_SWAP_INTO_PARTY | GEN_6 | GEN_LATEST | GEN_LATEST |
| B_TRAINER_MON_RANDOM_ABILITY | 2 | 0 | 0 |
| B_SHOW_TYPES | SHOW_TYPES_ALWAYS | SHOW_TYPES_NEVER | SHOW_TYPES_NEVER |
| B_POOL_RULE_SPECIES_CLAUSE | TRUE | FALSE | FALSE |
| B_POOL_RULE_EXCLUDE_FORMS | TRUE | FALSE | FALSE |
| B_POOL_RULE_ITEM_CLAUSE | TRUE | FALSE | FALSE |
| B_POOL_RULES_USE_ITEM_EXCLUSIONS | TRUE | FALSE | FALSE |
| B_POOL_RULE_MEGA_STONE_CLAUSE | TRUE | FALSE | FALSE |
| B_POOL_RULE_Z_CRYSTAL_CLAUSE | TRUE | FALSE | FALSE |
| I_SHINY_CHARM_ADDITIONAL_ROLLS | 4 | 2 | 2 |
| I_GRISEOUS_ORB_FORM_CHANGE | GEN_8 | GEN_LATEST | GEN_LATEST |
| I_USE_EVO_HELD_ITEMS_FROM_BAG | TRUE | FALSE | FALSE |
| I_REUSABLE_TMS | TRUE | FALSE | FALSE |
| I_EXP_SHARE_FLAG | FLAG_PATINA_EXP_SHARE | 0 | 0 |
| I_EXP_SHARE_ITEM | GEN_6 | GEN_5 | GEN_5 |
| P_EVOLUTION_LEVEL_1_LEARN | GEN_7 | GEN_LATEST | GEN_LATEST |
| P_FOOTPRINTS | FALSE | TRUE | TRUE |
| P_CAN_FORGET_HIDDEN_MOVE | TRUE | FALSE | FALSE |
| P_MODIFIED_MEGA_CRIES | FALSE | P_MEGA_EVOLUTIONS | P_MEGA_EVOLUTIONS |

Already matching upcoming and absent originally: B_HP_RESTORATION_ROUNDING, B_SHEER_FORCE_TIMING, B_QUEUED_SWITCH_TIMINGS, B_TRUANT, B_PRESSURE_ALLIES, B_RUN_AWAY, B_EMERGENCY_EXIT, B_FAINTING_KEEPS_FORM (all GEN_LATEST); B_SHOW_WEATHER_INDICATOR TRUE, B_INSTANT_WEATHER_INDICATORS FALSE, B_BATTLE_INFO_BUTTON L_BUTTON; I_VAR_LAST_REPEL_LURE_USED 0 (replaces original VAR_LAST_REPEL_LURE_USED 0).
Absent in both Patina and upcoming, originally GEN_LATEST: B_MEGA_EVO_SPEED_SWAP, B_SHEER_FORCE_AGAINST_ABILITIES, B_SPORT_BALL_MODIFIER, B_SAFARI_BALL_MODIFIER. Do not restore obsolete macros blindly.
New upcoming only, GEN_LATEST: B_HEALER, B_FLASH_FIRE_PERSISTS, B_STALWART_SUBSTITUTE, B_TOXIC_BOOST, B_COMMANDER, B_SELECT_NO_EFFECT_ITEMS. New upcoming only, TRUE: B_MEGA, B_Z_MOVE, B_DYNAMAX, B_TERASTAL. Preserve existing actual feature availability rather than blindly enabling all four.

## Remaining ten headers — completed object-like macro comparison

Compared original and pinned upcoming source against the recovery commit. Parsed object-like #define values, joining continuations and removing comments; retained distinct repeated values. All listed local differences have the same original and upcoming value. Preserve Patina values unless explicitly approved otherwise.

| Header | Macro | Patina | Original and upcoming |
|---|---|---|---|
| caps.h | B_EXP_CAP_TYPE | EXP_CAP_SOFT | EXP_CAP_NONE |
| caps.h | B_LEVEL_CAP_TYPE | LEVEL_CAP_FLAG_LIST | LEVEL_CAP_NONE |
| caps.h | B_LEVEL_CAP_EXP_UP | TRUE | FALSE |
| contest.h | C_HIDE_CONTEST_DATA | TRUE | FALSE |
| fishing.h | I_FISHING_CHAIN | TRUE | FALSE |
| fishing.h | I_FISHING_PROXIMITY | TRUE | FALSE |
| general.h | PHONEMES_SHARED | TRUE | FALSE |
| overworld.h | OW_POISON_DAMAGE | GEN_4 | GEN_LATEST |
| overworld.h | OW_PC_HEAL | GEN_7 | GEN_LATEST |
| overworld.h | OW_TIME_OF_DAY_ENCOUNTERS | TRUE | FALSE |
| overworld.h | OW_UNION_DISABLE_CHECK | TRUE | FALSE |
| save.h | SKIP_SAVE_CONFIRMATION | TRUE | FALSE |
| save.h | FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 | TRUE | FALSE |
| save.h | FREE_TRAINER_HILL | TRUE | FALSE |
| save.h | FREE_TRAINER_TOWER | TRUE | FALSE |
| save.h | FREE_MYSTERY_EVENT_BUFFERS | TRUE | FALSE |
| save.h | FREE_UNION_ROOM_CHAT | TRUE | FALSE |
| save.h | FREE_ENIGMA_BERRY | TRUE | FALSE |
| save.h | FREE_LINK_BATTLE_RECORDS | TRUE | FALSE |
| save.h | FREE_MYSTERY_GIFT | TRUE | FALSE |
| species_enabled.h | P_GIGANTAMAX_FORMS | FALSE | TRUE |
| species_enabled.h | P_PIKACHU_EXTRA_FORMS | FALSE | TRUE |
| summary_screen.h | P_SUMMARY_SCREEN_IV_EV_INFO | TRUE | FALSE |
| summary_screen.h | P_SORT_MOVES | TRUE | FALSE |
| summary_screen.h | P_SUMMARY_SCREEN_MOVE_RELEARNER | FALSE | TRUE |
| text.h | TEXT_SPEED_INSTANT | TRUE | FALSE |
| wild_encounter.h | WE_DOUBLE_WILD_REQUIRE_2_MONS | TRUE | FALSE |

### Overworld infrastructure already matching upcoming

| Macro | Patina and upcoming | Original |
|---|---|---|
| OW_ROCK_SMASH_ITEMS | GEN_3 | absent |
| OW_ROCK_SMASH_ITEMS_USE_DEFAULT_CHANCE | 10 | absent |
| OGC_NONE | 0 | absent |
| OGC_FAST | 1 | absent |
| OGC_SMALL | 2 | absent |
| OW_GFX_COMPRESS | OGC_FAST | TRUE |
| OW_ALLOW_SAFARI_SAVING | FALSE | absent |
| OW_DISABLE_POKEFEEDERS | IS_FRLG | absent |
| OW_ALLOW_CRITICAL_CAPTURE_SAFARI | TRUE | absent |
| OW_POKEFEEDER_FORCE_NATURE_CHANCE | 80 | absent |

The compression mode OGC_FAST and associated constants already match upstream; this does not prove all decompression implementation patches are present. Rock Smash and Safari/Pokefeeder configuration also match; do not activate new content by changing settings. Preserve GEN_4 overworld poison damage and GEN_7 PC healing. Preserve save-block reclamation flags; audit save layout before any structural migration. P_GIGANTAMAX_FORMS is FALSE: do not infer Dynamax availability from upstream B_DYNAMAX default alone.

## Completion and limitations

All 13 divergent headers have now been compared for object-like macro values; remaining 14 match upcoming byte-for-byte. 27 additional local overrides in these ten headers, plus ten already-matching overworld definitions. Together with the preceding 27 local overrides this gives 54 identified differing existing macro values. New upstream-only and obsolete macros are separately recorded above. Preserve all current settings by default. This is a configuration-value baseline, not a preprocessor evaluation or semantic audit of conditional definitions, comments, function-like macros, or implementation behavior. Original/master/upcoming blob comparison was completed previously; detailed macro tables compare original and upcoming. Patch-level implementation and dependency verification remain pending. No engine code changed.
