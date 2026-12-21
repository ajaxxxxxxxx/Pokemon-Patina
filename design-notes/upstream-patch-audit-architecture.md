# Batch 1 — architecture and dependency source audit

Recovery: 7c89a66ef2f3ed7ba7f47dfcc9c4363764367dda. Upstream patches retrieved individually from the SHAs in upstream-compatibility-ledger.md. Selected added symbols checked against pinned Patina source. These are partial source checks, not full patch equivalence or runtime validation.

| Ledger row / PR | Recovery evidence | Disposition |
|---|---|---|
| 8 / #10567 | include/battle.h resultMessagePrinted present | Framework marker present |
| 21 / #10719 | B_TRUANT GEN_LATEST, VOLATILE_TRUANT_TOGGLE, UpdateTruantToggle and suppression helper present | Reconcile existing implementation |
| 25 / #10769 | src/battle_ai_main.c partner volatiles.truantToggle expression present | Corrected line present |
| 58 / #10813 | src/battle_util.c GetBattlerAbilityInternal callers present | Partial marker |
| 74 / #10637 | statusMoveFailed present | Framework marker |
| 77 / #10754 | MoveHasAdditionalEffectOnSide declared | Partial marker |
| 78 / #10877 | enum FaintedEffectsBlock faintedEffects field present | Partial marker |
| 82 / #10900 | CanTransformBattler and TryTransformBattler declarations present; implementation of latter present | Partial marker |
| 83 / #10903 | MOVE_EFFECT_OVERWRITE_ABILITY handler registered | Partial marker |
| 118 / #10937 | CancelerCharging and SetValuesForTwoTurnMoveFire present; additionalEffectsCounter present | Partial marker |
| 145 / #11047 | SetGastroAcid and ResetTruantToggleOnAbilitySuppression call present | Partial marker |
| 246 / #11144 | substituteBlocked still u16; upstream adds u32 field | Adapt with moveend; inspect removal hunks |
| 260 / #11205 | B_MEGA, B_Z_MOVE, B_DYNAMAX, B_TERASTAL config macros absent | Missing interface |
| 268 / #11154 | IF_EMPTY1/2, EXPECT_STR_EQ, MAYBE_COMPOUND_STRING in test header absent | Missing interface |
| 275 and 281 / #11225 | Both upstream patches add identical <= GEN_6 condition; recovery uses < GEN_7; config GEN_6 | Check enum ordering; preserve multiplier; no duplicate replay |
| 280 / #11070 | CANCELER_BEFORE_ATTACK_MOVE_EFFECT, MOVEEND_FIRST_MOVE_BLOCK, MOVEEND_SECOND_MOVE_BLOCK, HasAnyBattlerQueuedSwitch absent | Missing framework markers |
| 286 / #11219 | struct AccuracyCalc and ACCURACY_POPUP_MOVE_LANDS absent | Missing interface |
| 297 / #11240 | UpdateAccuracyCalcValues absent | Missing follow-up |

## Dependency gates

- #10719 precedes #10769 and #10813; #11047 explicitly consumes ResetTruantToggleOnAbilitySuppression introduced by #10719. Helper is already present, so no need to move the whole Truant batch ahead solely for this dependency.
- #10567, #10637, #10900, #10903, #10754, #10877 and #10937 are earlier framework migration gates for #11070. Their selected markers exist; exact dependency edges and full context still need review. #11070 introduces resolution stages absent from Patina. Preserve custom Spell and status timing.
- #11144 removes Eject Item workaround and changes substituteBlocked storage. Review alongside moveend rather than deleting workaround in isolation.
- #11219 precedes #11240: latter consumes struct AccuracyCalc and GetTotalAccuracy interface from former. Both missing markers; migrate together, preserving custom accuracy/evasion.
- #11154 requires metaprogramming, string utilities and test headers together; reconcile intermediate EXPECT changes with consolidated patch. Preserve parameterized test split.
- #11205 adds gimmick gates; reconcile after gimmick architecture. Preserve Mega/Z and existing feature enablement decisions; do not adopt all TRUE defaults blindly.
- #11225 and intermediate row 275 share identical condition change; verify enum ordering before declaring equivalence. Preserve GEN_6 and 1.5x trainer EXP.
- Graphics dependency gates remain in upstream-patch-audit-graphics.md.

## Status

19 ledger commits examined at selected symbol/hunk level here, in addition to seven in graphics report. The remainder of the 303-entry ledger, full patch context, merge-only resolutions, dependency closure and regression verification remain outstanding. Batch 1 is not complete. No engine edits or tests in this commit.
