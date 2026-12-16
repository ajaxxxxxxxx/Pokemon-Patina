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

## Remaining changed headers

caps.h, contest.h, fishing.h, general.h, overworld.h, save.h, species_enabled.h, summary_screen.h, text.h, wild_encounter.h. Macro audit pending. No engine edits. Full patch-level dependency audit pending. See upstream-compatibility-ledger.md.
