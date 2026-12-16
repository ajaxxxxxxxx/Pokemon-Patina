# Upstream reconciliation — Batch 4C1: shared calculations and charge-turn metadata

2026-12-16. Branch baseline `0dad79a83a217844cebbca5c3293ec94ad708429`. Upstream pin master `8a4b07c325b9dc50dd57be04c857c779db2e5ea8`, upcoming `b53cd9fafbce919ca5d46471bc2310e08d78f407`. Scope: ledger rows 50, 53, 59, 61, 119, 292. Do not run CI in this gate.

## Read-only evidence
The six patches touch 56 distinct paths. Fetched all existing 55 and compared against pinned master; 27 are exact master blob matches. One absent path is explained below. Substantive added-line and targeted function-block checks were made; this is not exhaustive semantic equivalence or runtime validation.

| Row | PR | Disposition |
| --- | --- | --- |
| 50 | #10304 random generation cleanup | Already integrated. Random generator implementation and header match master; _SFC32_Next matches master at function level. No RNG-sequence or seed changes. |
| 53 | #10803 shared two-turn activation | Existing CancelerCharging and IsTwoTurnNotSemiInvulnerableMove matched master before this commit. GetTwoTurnMoveActivation differs by approved Solar Prism instant charge during Meteor Shower. Preserve it. Remaining sampled differences include the explicit Patina Dynamax-off guard. |
| 59 | #10820 AI calculation efficiency | Shared modifier infrastructure, DoMoveDamageCalcVars, HandleKOThroughBerryReduction and associated functions present. Preserve Familial Bond, Sound weather damage and Prismatic Burst AI/type-category custom logic. The thinking-time test is an exact master blob; historical frame thresholds superseded. No frame-time measured. |
| 61 | #10815 on-demand HP percentage | Substantive added lines present; GetHealthPercentage matches master. Retain, do not reintroduce cached HP percentages. |
| 119 | #10970 end-turn calculation context | BattleCalcValues context present. HandleEndTurnFutureSight matches master (later code uses current live ability/hold effect in the on-field branch). Weather handler differs for Patina Acid Rain and Meteor Shower; retain. |
| 292 | #11014 later two-turn move refactor | Not present at master or integration baseline. Split safely across 4C1 and 4C2 rather than replaying the entire patch and changing AI policy and effect IDs simultaneously. |

## 4C1 implementation
- Add per-move `twoTurn` bit in an existing padding bit of Patina MoveInfo, retaining `spellMove` and all other members and their bit counts. Unlike upstream, Patina already consumes an extra flag bit. Do not blindly rearrange the flag words.
- Provide IsTwoTurnMove and IsTwoTurnSemiInvulnerableMove; migrate the move argument getters and shared engine consumers in battle_move_resolution.c, battle_script_commands.c, battle_set_effect.c and the shared IsTwoTurnNotSemiInvulnerableMove AI utility.
- Mark all 17 upstream charging moves and Patina's Solar Prism (18 total), including Geomancy and Sky Drop. No move data other than the 18 boolean initializers changed. Preserve all charge strings, charge weather and semi-invulnerable states.
- Keep the legacy effect IDs, effect-level twoTurnEffect/semiInvulnerableEffect flags, and their remaining AI/test consumers temporarily. This is a deliberate compatibility bridge: do not renumber effect/string IDs or reassign Geomancy before its AI handling and tests have been reconciled. All currently marked moves remain equivalent to the old effect flag classification. No default charge string change in this stage; all marked moves carry explicit strings.

Static validation: scanned 1,037 move initializers; zero discrepancies between old two-turn effect categories and new per-move flag; zero discrepancies for semi-invulnerable classification among tagged entries. Removing the 18 new initializer lines reproduces the original moves_info.h text exactly. STATE_NONE is enum value zero. The four migrated core source files have no remaining direct legacy two-turn effect flag reads. No compile or regression run.

## Smack Down test
The new path test/battle/move_effect/smack_down.c in #11014 contains seven named cases, all already present in test/battle/move_effect_secondary/smack_down.c (12 cases total, including four additional mechanics checks and repeated-animation coverage). The latter is an exact pinned master blob. Avoid importing a duplicate file. Migrate its legacy Fly assumption when updating test consumers in 4C2.

## Outstanding 4C2 work
Review #11014's remaining AI consumers and effect-case branches together with rows 6, 24, 68, 154, 165. Migrate the test assumptions and effect-based move-animation / Sheer Force parameterized test loops; preserve Patina Spell-only additional-effect handling and test exclusions. Only remove the legacy metadata, semi-invulnerable effect ID / Geomancy classification where safe, and consider the empty/default charge string after all references are reconciled, retaining existing custom semantics. Review AI timing threshold changes, but do not claim performance until a requested test run. No regression request or workflow paths touched.
