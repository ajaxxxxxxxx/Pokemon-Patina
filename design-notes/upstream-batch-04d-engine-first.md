# Upstream reconciliation — engine-first order / Batch 4D1

2026-12-16. Baseline `45d1f230efdbf64e4256895e57de4dce60a652ca`. Pinned master 8a4b07c325b9dc50dd57be04c857c779db2e5ea8; upcoming b53cd9fafbce919ca5d46471bc2310e08d78f407. User directs engine reconciliation before further AI scoring/prediction work.

## Revised sequencing

1. 4D1: audit move-end, target and stat result interfaces; independent engine corrections (#11230 pulled forward; RNG feasibility guard).
2. 4D2: selected move storage #11209, called-move and ordered-action lifetime. Verify all references, including recorded battles, Ally Switch, gimmicks, Hidden Power, Prismatic Burst, and custom Z effects. Do not just remove the array.
3. Batch 5: gimmick state and config preservation; minimal AI caller compatibility as required (no behavioral scoring work).
4. Batch 6: additional-effect timing (#11070) and coupled Eject Item/substitute lifetime (#11144); finish effect framework and move-end dependencies. Reconcile engine portions of #11014 charging metadata, preserve Solar Prism and temporary old effect identifiers until consumers are migrated. Revisit #11080 Appraisal/Laser Focus and ensure custom volatile lifetime. Keep user-approved secondary effect gating.
5. Remaining engine fixes (Batches 7 onward in ledger, including accuracy #11219/#11240, grounding, damage, status/ability, custom moves and generation policy). Preserve explicit configs. Order by actual dependencies; keep AI semantic scoring work deferred until affected engine APIs are stable.
6. Return to 4C2 and any dependent AI patches, test migration and eventual explicit regression run. Minimal AI API adjustments needed to keep engine interfaces coherent may be made with their owner change, but avoid rewriting scoring policy during engine migration.

## Static audit of 4D1

Ten patches reviewed (nine 4D ledger rows and #11230), 50 distinct paths fetched at all three pins. 26 exact master blob matches, 20 exact upcoming matches; path differences are not failures. Targeted comparisons:

- #10567 and #10740: current MoveEndState enum matches pinned master exactly; MoveEndMirrorMove, MoveEndFaintAttacker, MoveEndSubstituteBlock and MoveEndMoveSwitchUser match. Later master still has separate UpdateLastMoves/MirrorMove handlers, so do not replay the historical combined-state patch. MoveEndUpdateLastMoves differs for Patina sound-history and gimmick behavior. Preserve these and custom Shatter/Appraisal/Mystical Fire move-end hooks. Upcoming changes move blocks again in the effect-framework batch.
- #10889/#10902: current MoveResultFlags enum, AddBattlerMoveResultFlag, IsBattlerMoveResultSet, CancelerTargetFailure, CancelerMoveEffectFailureTarget, CancelerSetTargets, CancelerAccuracyCheck, SetTargetMoveFailureFlags and SetAdditionalEffectsOnStatChange match master. Preserve Leach/Redshift actual-result checks and stat queues; do not blindly replace them. Upcoming additional changes remain for owning gates.
- #11080 is primarily AI scoring here; defer its scoring check. Current Appraisal uses its separate custom volatile; do not convert it to Laser Focus.
- #11092: Cmd_switchinanim, ShouldDoTrainerSlide and PopulateArrayWithBattlers match master; intermediate BS_TryTrainerSlideMsgFirstOff name absent in both. Retain.
- #11175: no speedSwap references found in reviewed paths; HandleSetEffectSpeedSwap and RecalcBattlerStats match master. Retain Same Tempo's own average-speed path.
- #11144: existing usedEjectItem bit and four affected functions/cleanup are still present. Treat as coupled with later effect timing rather than delete piecemeal.
- #11209: gChosenMoveByBattler still exists; 27 occurrences across its eight affected files (declaration, writes, reads, swap). GetBattlerChosenMove derives from chosen slot. Audit slot lifetime and Gimmick / called moves before migration.

## Implemented independent engine corrections

- #11230: IsMoveEffectBlockedByTarget now receives explicit battler, ability and hold effect; Shield Dust / Covert Cloak recording uses the actual affected battler instead of gBattlerTarget. All six callers in affected files migrated, including Patina Corrosive Touch in addition to Poison Touch, Toxic Chain, Fling, status removal and additional-effect application. Checked the 50 audited paths and 14 additional core battle source paths for other usages; none identified. Preserve all ability probabilities and effect gating.
- Erosion/Ominous Wind: move the onlyChecking guard before RandomUniform in HandleSetEffectRandomCombatStatMinus. The same five stats and tagged RNG remain for actual execution. No behavioral change to legitimate random selection.

This is a static checkpoint, not 4D completion or runtime validation. Three engine files changed; no AI scoring changes, regression-test files, build requests, workflow files or main ledger changed. No tests or builds triggered.
