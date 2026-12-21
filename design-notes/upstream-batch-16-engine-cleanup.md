# Batch 16 — Engine cleanup and redundancy review

Integration baseline 7e445662e80e0ae8122de497154996a08b6adcd5. Upstream comparison b53cd9fafbce919ca5d46471bc2310e08d78f407. This cross-cutting batch has no separate patch rows in the Batch 1 ledger.

## Changes

- Share lasting Acid Rain, sandstorm and hail protections between end-turn damage and AI field, switch and survival predictions. Crystal was missing from sandstorm checks in the switch and residual damage paths and the opposing battler check in field evaluation. Preserve the separation between AI knowledge and actual Magic Guard disclosure, temporary diving/digging, Ice Body healing and weather suppression.
- Remove the second weather KO check in risky scoring because secondary damage already includes weather. Keep the separate weather-only queries for two-turn moves.
- Use GetBattlerMoveSelectionTargetType for Curse, Tera Starstorm and ordinary AI selection. Terrain spread still uses the AI's estimated ability and item. Combine multi-type checks to share GetBattlerTypes results.
- Use the current battler for affection. When pre-Gen 5 Uproar wakes another battler, send the awakened battler's status to its controller. No generation settings changed.
- Store Hidden Power candidates as packed enum Type entries. The local array payload drops from 104 to 26 bytes, with no change to eligible types or ordering. This is not a measured whole-frame or ROM size change.

## Audit and retained behavior

Targeted scans covered 151 engine files including 78 C files, all six battle AI modules, battle state and controller paths, animations, relevant headers, type data, battle scripts and macros. This is a source audit, not a whole-ROM reachability analysis.

- All 26 type chart rows have 26 entries. There are 22 Hidden Power choices. The remaining IDs include reserved or ineligible types. No fixed vanilla type ceiling was needed in the inspected paths.
- Host compilation of the actual enumerations gave NUM_SPECIES 1737, MOVES_COUNT 945, MOVES_COUNT_ALL 1037 and ABILITIES_COUNT 335. Keep 11-bit stored species and moves, 5-bit types and the two-byte ability enum. Preserve the existing BoxPokemon fit checks, save layout and special move sentinels.
- Battle resources including AiPartyData use allocation by pointee size and matching cleanup. The four trainer records use MAX_BATTLE_TRAINERS by PARTY_SIZE. No persistent allocation or structure layout change. Target memory headroom remains a build-time check.
- No gActiveBattler or gChosenMoveByBattler dependency found in the scanned battle paths. Keep script context writes, Future Sight redirection and the [selection snapshot](upstream-batch-04d2-move-identity.md) for overwritten slots. Confirmed Ally Switch swaps both the slot and snapshot and recorded play updates the snapshot. Preserve Appraisal and custom Spell mechanics.
- Compared 245 opcode names, 326 assembly macro names and 427 Cmd_/BS_ definitions with the upstream pin. No Patina-only names in those sets. Corroded and Spooky Terrain script labels have active C callers. No basis for deleting script commands solely from call counts.

## Verification

Isolated GCC harnesses with stubbed battle state compared the original and updated end-turn routines and checked AI damage against the updated routine for 356,928 combinations of weather, two types, ability, item and temporary state. Switch predictions were checked without temporary state. All matched. Target selection matched in 832 cases and Hidden Power matched across all 64 IV parity patterns. These harnesses do not simulate the full battle engine.

Added a Crystal and neutral control regression in test/battle/patina/ai_regressions.c. The target build, execution of the regression suite and runtime memory checks remain for consolidated validation.
