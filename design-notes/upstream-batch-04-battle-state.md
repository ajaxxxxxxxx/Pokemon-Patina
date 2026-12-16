# Upstream reconciliation — Batch 4A: battle-state index interfaces

## Checkpoint and scope

2026-12-16. Integration baseline: `a8f5bb1acfe457271d0f17d8eae44fd33deb88f2` (Batch 3 checkpoint).
Upstream comparison pins remain master `8a4b07c325b9dc50dd57be04c857c779db2e5ea8` and upcoming `b53cd9fafbce919ca5d46471bc2310e08d78f407`, as enumerated in the Batch 1 ledger.

This is a static initial checkpoint, not a build, regression result, or Batch 4 completion. No engine, test, or workflow files have been changed for this checkpoint. Do not replay historical patches merely because their intermediate postimages differ.

## Batch 4 inventory

39 ledger rows, touching 224 distinct paths. Relative to the last Batch 4 postimage for each path, 109 have matching blob IDs and 115 differ (including absent paths). Later upstream patches, project customization, and directory structure changes may explain differences; blob mismatch is not a diagnosis.

First gate: rows 4, 10, 12, 14, 43, 102, 124, 126, 135, 167. These touch 120 distinct paths; 61 match the last applicable 4A postimage and 59 differ. The 59 divergent files were read for targeted interface and patch evidence; this is not exhaustive function-by-function equivalence checking.

| Row | Upstream | Static evidence / disposition |
| --- | --- | --- |
| 4 | #10684 battle order indices | Current branch uses gBattlerOrderIndex and typed gBattlerByTurnOrder. Save/RestoreBattlerOrderIndex and corresponding battle-script functions agree with pinned master at the sampled call sites. Obsolete GetTargetFromSlotId is also absent in sampled master utility source. Retain current implementation; deeper script sequencing belongs in subsequent audit. |
| 10 | #10705 MoveSlot | Current gCurrMovePos, item APIs and AI test logging use enum MoveSlot; subsequent signatures supersede intermediate patch contexts. Retain. |
| 12 | #10734 remove gEnemyParty globals | No legacy gEnemyParty or gEnemyPartyCount in the two affected paths; patch additions present. Retain. |
| 14, 43, 102 | #10670, #10784, #10945 party indexes | Current packed enum PartySlot, PartyBattleOrder, PARTY_SLOT_NONE and PARTY_SLOT_CANCEL (both PARTY_SIZE), PC_MON_CHOSEN, typed party and switching indexes are consistent with later naming. Do not reintroduce intermediate PartyMon naming. |
| 124, 126 | #10856, #10712 multi-battle cleanup and configurable party layout | Six function-block comparisons matched pinned master: TrySwitchInPokemon, GetPartyLayoutFromBattleType, CB2_ReturnToPartyMenuFromSummaryScreen, CB2_ShowPokemonSummaryScreen, SetMultiPartnerMenuParty, ChangeSummaryPokemon. Current half-team predicate is a later upstream implementation. Retain. |
| 135 | #11005 slot loop bounds | Added-line checks found patch additions across the 11 affected paths; sampled divergent paths contain no less-than / less-than-or-equal PARTY_SLOT_NONE bounds. PARTY_SIZE is the iteration bound; sentinel is not an array index. Retain. |
| 167 | #11063 living/valid party checks | Added-line checks found patch additions in divergent affected paths, including IsMonValidAndAliveForBattle/IsMonValidForBattle and their callers. Retain; do not replace Patina XP logic wholesale. |

No occurrences of the following legacy forms were found in the 59 divergent 4A files: enum PartyMon, enum PartyBattleSlot, PARTY_MON_NONE/CANCEL/0–5, PARTY_NOTHING_CHOSEN, gEnemyParty/gEnemyPartyCount, < or <= PARTY_SLOT_NONE, gBattleTurnOrder, GetTargetFromSlotId. This scan is limited to those files.

**4A decision:** no concrete residual migration identified by these static checks. Preserve the integration baseline. Runtime verification remains deferred.

## Proposed remaining gates (not yet approved as complete)

- 4B: switch selection, controller, partner and battle-flag APIs — rows 11, 20, 105, 121, 123, 134, 137, 148, 173. Begin with flag and context interfaces before changing callers. #10914 is a broad cross-cutting refactor; review Patina's custom flag and switching logic rather than replaying it.
- 4C: shared RNG, calculation, two-turn and AI interfaces — rows 50, 53, 59, 61, 119, 292; then targeted AI rows 6, 24, 68, 154, 165. Inspect sequencing dependencies before any edits. The missing `test/battle/move_effect/smack_down.c` is from row 292 (#11014); determine whether its test was relocated, superseded or omitted before adding it.
- 4D: move-end and outcome state — rows 8, 19, 80, 81, 184, 191, 242, 246, 271. Review scripting and move-result dependencies before changing mechanics. Eject-item cleanup (#11144) is coupled to secondary-effect timing (#11070, later batch): do not delete the existing bookkeeping in isolation. Preserve Spell effects, Patina status/type mechanics, AI policies and custom EXP. Review chosen-move storage cleanup (#11209) with all callers before removing state.

Sequence is provisional and may be adjusted as concrete dependencies emerge. The main ledger is unchanged. No compilation, CI dispatch or regression test was requested for this checkpoint.
