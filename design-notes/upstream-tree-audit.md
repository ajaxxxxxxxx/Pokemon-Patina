# Batch 1 — upstream tree identity audit

Pinned Patina engine tree 4832a8852b332b51162fb4276251570ffb54c85a (recovery commit 7c89a66ef2f3ed7ba7f47dfcc9c4363764367dda); upstream original 79dd436920845ebc145577649de624f65298c209, upcoming b53cd9fafbce919ca5d46471bc2310e08d78f407, master 8a4b07c325b9dc50dd57be04c857c779db2e5ea8. All four recursive Git trees returned untruncated. File paths are relative to engine/ in Patina. Comparison includes additions/deletions; absent is a state, not a blob. Scope: paths changed from original in either target. Identical blobs establish exact file state, not proof every intermediate patch is present. Divergence includes local customization, later changes, and missing patches; do not overwrite blindly.

Counts: {"both-targets":611,"divergent":132,"master-only":216,"original":73}. Total 1032 upstream-changed paths. Tree blob counts: 30940, 30216, 30419, 30414 (Patina, original, upcoming, master).

## Classification by top-level directory

| Directory | Both targets | Upcoming only | Master only | Original | Divergent |
|---|---:|---:|---:|---:|---:|
| (root) | 5 | 0 | 0 | 0 | 3 |
| .github | 6 | 0 | 0 | 0 | 0 |
| asm | 3 | 0 | 2 | 0 | 0 |
| data | 44 | 0 | 44 | 1 | 7 |
| dev_scripts | 1 | 0 | 0 | 0 | 0 |
| docs | 49 | 0 | 0 | 0 | 0 |
| graphics | 179 | 0 | 4 | 57 | 0 |
| include | 67 | 0 | 21 | 0 | 24 |
| migration_scripts | 0 | 0 | 2 | 0 | 0 |
| src | 115 | 0 | 64 | 0 | 54 |
| test | 134 | 0 | 78 | 15 | 43 |
| tools | 8 | 0 | 1 | 0 | 1 |

## Non-graphics changed paths requiring reconciliation

Exact upstream matches omitted here; full tree query can reproduce them. Original = unchanged from original including missing new files; divergent = neither original nor target. Do not assume original implies missing all related mechanics.

| Path | Classification |
|---|---|
| .gitignore | divergent |
| Makefile | divergent |
| data/battle_anim_scripts.s | divergent |
| data/battle_scripts_1.s | divergent |
| data/event_scripts.s | divergent |
| data/maps/InsideOfTruck/scripts.inc | divergent |
| data/maps/Route121_SafariZoneEntrance/scripts.inc | divergent |
| data/maps/SafariZone_South/scripts.inc | divergent |
| data/scripts/obtain_item.inc | original |
| data/specials.inc | divergent |
| graphics_file_rules.mk | divergent |
| include/battle.h | divergent |
| include/battle_ai_util.h | divergent |
| include/battle_move_resolution.h | divergent |
| include/battle_scripts.h | divergent |
| include/battle_stat_change.h | divergent |
| include/battle_util.h | divergent |
| include/config/battle.h | divergent |
| include/config/item.h | divergent |
| include/config/overworld.h | divergent |
| include/config/wild_encounter.h | divergent |
| include/constants/abilities.h | divergent |
| include/constants/battle.h | divergent |
| include/constants/battle_info.h | divergent |
| include/constants/battle_move_effects.h | divergent |
| include/constants/battle_set_effect.h | divergent |
| include/constants/battle_string_ids.h | divergent |
| include/constants/config_changes.h | divergent |
| include/constants/flags.h | divergent |
| include/constants/pokedex.h | divergent |
| include/constants/trainers.h | divergent |
| include/graphics.h | divergent |
| include/move.h | divergent |
| include/pokemon.h | divergent |
| include/random.h | divergent |
| src/battle_ai_field_statuses.c | divergent |
| src/battle_ai_main.c | divergent |
| src/battle_ai_switch.c | divergent |
| src/battle_ai_util.c | divergent |
| src/battle_anim.c | divergent |
| src/battle_anim_effects_1.c | divergent |
| src/battle_controller_opponent.c | divergent |
| src/battle_controller_player.c | divergent |
| src/battle_dynamax.c | divergent |
| src/battle_end_turn.c | divergent |
| src/battle_hold_effects.c | divergent |
| src/battle_info.c | divergent |
| src/battle_interface.c | divergent |
| src/battle_main.c | divergent |
| src/battle_message.c | divergent |
| src/battle_move_resolution.c | divergent |
| src/battle_script_commands.c | divergent |
| src/battle_set_effect.c | divergent |
| src/battle_setup.c | divergent |
| src/battle_stat_change.c | divergent |
| src/battle_util.c | divergent |
| src/battle_z_move.c | divergent |
| src/data/abilities.h | divergent |
| src/data/graphics/pokemon.h | divergent |
| src/data/hold_effects.h | divergent |
| src/data/moves_info.h | divergent |
| src/data/object_events/object_event_pic_tables_followers.h | divergent |
| src/data/pokemon/form_change_tables.h | divergent |
| src/data/pokemon/pokedex_orders.h | divergent |
| src/data/pokemon/species_info.h | divergent |
| src/data/pokemon/species_info/gen_1_families.h | divergent |
| src/data/pokemon/species_info/gen_2_families.h | divergent |
| src/data/pokemon/species_info/gen_3_families.h | divergent |
| src/data/pokemon/species_info/gen_4_families.h | divergent |
| src/data/pokemon/species_info/gen_5_families.h | divergent |
| src/data/pokemon/species_info/gen_6_families.h | divergent |
| src/data/pokemon/species_info/gen_7_families.h | divergent |
| src/data/pokemon/species_info/gen_8_families.h | divergent |
| src/data/pokemon/species_info/gen_9_families.h | divergent |
| src/data/trainers.party | divergent |
| src/daycare.c | divergent |
| src/debug.c | divergent |
| src/field_specials.c | divergent |
| src/graphics.c | divergent |
| src/item_use.c | divergent |
| src/main_menu.c | divergent |
| src/party_menu.c | divergent |
| src/pokedex.c | divergent |
| src/pokedex_plus_hgss.c | divergent |
| src/pokemon.c | divergent |
| src/pokemon_storage_system.c | divergent |
| src/pokemon_summary_screen.c | divergent |
| src/safari_zone.c | divergent |
| src/scrcmd.c | divergent |
| test/battle/ability/anger_point.c | divergent |
| test/battle/ability/anger_shell.c | divergent |
| test/battle/ability/berserk.c | divergent |
| test/battle/ability/color_change.c | divergent |
| test/battle/ability/cud_chew.c | divergent |
| test/battle/ability/disguise.c | divergent |
| test/battle/ability/healer.c | original |
| test/battle/ability/neutralizing_gas.c | divergent |
| test/battle/ability/protean.c | original |
| test/battle/ability/purifying_salt.c | divergent |
| test/battle/ability/sheer_force.c | divergent |
| test/battle/ability/sturdy.c | original |
| test/battle/ability/synchronize.c | divergent |
| test/battle/ability/truant.c | divergent |
| test/battle/ai/ai.c | divergent |
| test/battle/ai/ai_combo_attack.c | divergent |
| test/battle/ai/ai_doubles.c | divergent |
| test/battle/ai/ai_switching.c | divergent |
| test/battle/ai/ai_target_coordination.c | divergent |
| test/battle/ai/check_bad_move.c | divergent |
| test/battle/ai/values_moves_over_splash.c | divergent |
| test/battle/effectiveness.c | divergent |
| test/battle/form_change/battle_after_move.c | original |
| test/battle/form_change/gigantamax.c | original |
| test/battle/gimmick/zmove.c | divergent |
| test/battle/hold_effect/air_balloon.c | divergent |
| test/battle/hold_effect/focus_sash.c | original |
| test/battle/hold_effect/protective_pads.c | divergent |
| test/battle/hold_effect/resist_berry.c | divergent |
| test/battle/hold_effect/restore_hp.c | divergent |
| test/battle/inverse_battle.c | original |
| test/battle/item_effect/cure_status.c | original |
| test/battle/move_animations/all_anims.c | divergent |
| test/battle/move_effect/baton_pass.c | divergent |
| test/battle/move_effect/dark_void.c | divergent |
| test/battle/move_effect/defog.c | divergent |
| test/battle/move_effect/electro_ball.c | original |
| test/battle/move_effect/encore.c | divergent |
| test/battle/move_effect/fling.c | divergent |
| test/battle/move_effect/future_sight.c | divergent |
| test/battle/move_effect/magnet_rise.c | divergent |
| test/battle/move_effect/pain_split.c | original |
| test/battle/move_effect/pledge.c | divergent |
| test/battle/move_effect/reflect_type.c | original |
| test/battle/move_effect/refresh.c | divergent |
| test/battle/move_effect/rest.c | original |
| test/battle/move_effect/revival_blessing.c | divergent |
| test/battle/move_effect/shed_tail.c | divergent |
| test/battle/move_effect/snatch.c | original |
| test/battle/move_effect/struggle.c | original |
| test/battle/move_effect/substitute.c | divergent |
| test/battle/move_effect/take_heart.c | divergent |
| test/battle/move_effect_secondary/aromatherapy.c | original |
| test/battle/move_effect_secondary/paralysis.c | divergent |
| test/battle/sleep_clause.c | divergent |
| test/battle/spread_moves.c | divergent |
| test/battle/status1/freeze.c | divergent |
| test/daycare.c | divergent |
| tools/mapjson/mapjson.cpp | divergent |
