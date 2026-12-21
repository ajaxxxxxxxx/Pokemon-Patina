# Batch 1 — postimage audit rows 1–6

Pinned recovery engine tree 4832a8852b332b51162fb4276251570ffb54c85a. Exact blob identity or removed-path absence only; differences require context/supersession review. First page of each commit; 100 files requires pagination. Merge commits require merge-only resolution analysis.

## 1. Synchronize and Poison Puppeteer activations into a single block (#10693)
5b82cdee0da234134ac852b4ff9886ae2e15e151
Parents: bb624f6a8bb3d59479e03951365334310b51b777

- DIFF modified asm/macros/battle_script.inc
- DIFF modified data/battle_scripts_1.s
- DIFF modified include/battle.h
- DIFF modified include/constants/battle_script_commands.h
- DIFF modified include/constants/battle_util.h
- DIFF modified src/battle_script_commands.c
- DIFF modified src/battle_util.c
- DIFF modified test/battle/ability/poison_puppeteer.c
- DIFF modified test/battle/ability/synchronize.c
- MATCH modified test/battle/move_effect/psycho_shift.c

## 2. Merge branch 'master' into some-merge
3e3216e0f5f57c9a8a0c1b0144c5f9b278a660d6
Parents: 5b82cdee0da234134ac852b4ff9886ae2e15e151, 9cdf6ee40f7f69082e88e1f68a4994cee0d7f71e

- DIFF modified .github/ISSUE_TEMPLATE/01_battle_engine_bugs.yaml
- DIFF modified .github/ISSUE_TEMPLATE/02_battle_ai_issues.yaml
- DIFF modified .github/ISSUE_TEMPLATE/04_other_errors.yaml
- DIFF modified README.md
- DIFF modified docs/SUMMARY.md
- MATCH added docs/changelogs/1.16.x/1.16.4.md
- MATCH added docs/changelogs/1.17.x/1.17.0.md
- DIFF modified include/constants/expansion.h

## 3. Start of 1.18.0 cycle
0df0a21f4017ab383fc9498e2f13646aeeb23313
Parents: 3e3216e0f5f57c9a8a0c1b0144c5f9b278a660d6

- DIFF modified include/constants/expansion.h

## 4. upcoming: Use plain indices for battle ordering (#10684)
e8e8b554226c7f77307ad0e8b00d0fd66a9a3652
Parents: 5b82cdee0da234134ac852b4ff9886ae2e15e151

- DIFF modified asm/macros/battle_script.inc
- DIFF modified data/battle_scripts_1.s
- DIFF modified include/battle.h
- DIFF modified include/battle_util.h
- DIFF modified src/battle_anim_effects_1.c
- DIFF modified src/battle_main.c
- DIFF modified src/battle_move_resolution.c
- DIFF modified src/battle_script_commands.c
- DIFF modified src/battle_util.c
- DIFF modified test/battle/ability/neutralizing_gas.c

## 5. Start of 1.18.0 cycle (#10727)
93a8c2f7570a21eba055cbc2bdb54bbeba751012
Parents: e8e8b554226c7f77307ad0e8b00d0fd66a9a3652, 0df0a21f4017ab383fc9498e2f13646aeeb23313

- DIFF modified .github/ISSUE_TEMPLATE/01_battle_engine_bugs.yaml
- DIFF modified .github/ISSUE_TEMPLATE/02_battle_ai_issues.yaml
- DIFF modified .github/ISSUE_TEMPLATE/04_other_errors.yaml
- DIFF modified README.md
- DIFF modified docs/SUMMARY.md
- MATCH added docs/changelogs/1.16.x/1.16.4.md
- MATCH added docs/changelogs/1.17.x/1.17.0.md
- DIFF modified include/constants/expansion.h

## 6. Crit AI improvement (#10544)
700dd469cc2d04686c16b8e9bb0b1ab7f5a2a267
Parents: 93a8c2f7570a21eba055cbc2bdb54bbeba751012

- DIFF modified include/battle_ai_util.h
- DIFF modified src/battle_ai_main.c
- DIFF modified src/battle_ai_util.c
- MATCH modified test/battle/ai/ai_calc_best_move_score.c