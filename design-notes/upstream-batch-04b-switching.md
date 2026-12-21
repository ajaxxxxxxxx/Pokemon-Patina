# Upstream reconciliation — Batch 4B: battle flags, switching and controllers

2026-12-16. Baseline: PatinaUpstreamIntegration `864b8f85229aafe6c360d4889374bb05c0190b1b`. Compare with pinned upstream master `8a4b07c325b9dc50dd57be04c857c779db2e5ea8` and Batch 1 ledger upcoming pin `b53cd9fafbce919ca5d46471bc2310e08d78f407`. See [4A checkpoint](upstream-batch-04-battle-state.md).

## Static reconciliation

Scope: nine ledger rows (11, 20, 105, 121, 123, 134, 137, 148, 173), 86 distinct paths, 31 exact last applicable 4B postimage blob matches and 55 divergent files, all present and read. This method distinguishes historical patch presence from final interface compatibility; later revisions can legitimately supersede an intermediate patch. Added substantive lines and changed function contexts were examined in divergent paths, followed by targeted function-block comparisons with pinned master. Of 46 selected function names, 41 had matching complete source blocks, three differed (explained below), and two obsolete names were absent in both. This is targeted static evidence, not exhaustive equivalence or test execution.

| Row | Upstream | Evidence and disposition |
| --- | --- | --- |
| 123 | #10914 battle flag helper abstraction | All 11 selected flag helpers in include/battle.h match master verbatim, including HasAnyBattleFlags, HasAllBattleFlags, IsTrainerBattle, IsMultiBattle, IsMultiVsOneOpponentBattle, IsDoubleBattle and BattleTypeHasAi. Checks of the 55 divergent files found direct bitwise flag reads only in include/battle.h and battle_main.c, matching master (two helper implementations, ghost/scope check and recorded battle check); the remaining &= is a state write, not a check. Later half-team helpers, first-battle handling and multi-battle tests of flags agree with master at sampled sites. Patina's trainer EXP condition uses < GEN_7 rather than master's <= GEN_6; no EXP logic was imported. |
| 11 | #10715 Ally Switch, Baton Pass and Teleport refactor | CancelerMoveAllySwitch, CancelerMoveFailure, CanPartingShotTrigger, MoveEndMoveSwitchUser, BS_AllySwitchSwapBattler and Cmd_forcerandomswitch match master. Intermediate script labels BattleScript_EffectGeneralMove and BattleScript_MoveSwitchOut are absent in both versions; sampled effect-table references match final master. BS_JumpIfRoarFails is absent in both. Retain final call paths, not the intermediate scripts. |
| 20 | #10755 CanBattlerSwitch adjustments | CanBattlerSwitch, HasBattlerViablePartyMonsForSwitch, Cmd_jumpifcantswitch, TryRedCard, TryEjectButton, TryEjectPack, EmergencyExitCanBeTriggered and TrySwitchInEjectPack match master. Do not alter coupled later move-end/eject-item bookkeeping in this gate. |
| 105 | #10853 dynamic mon selection | include/battle_ai_switch.h and the dynamic AI function tutorial match the last applicable postimages; current event/AI script callback lines match master and GetBestMonDynFuncExample, GetBestMonIntegrated and GetBestMonVanilla match complete master function blocks. |
| 121 | #10969 SwitchAiContext | GetSwitchinCandidate, GetValidSwitchinCandidate, GetBestMonIntegrated, GetBestMonVanilla, GetMostSuitableMonToSwitchInto and GetShouldSwitchPartyMonEligibility match master. The older IsValidForBattle checks were superseded by the newer validity helpers (4A). Retain deliberate Patina changes in ShouldSwitch and GetShouldSwitchMoveData. |
| 134 | #10867 miscellaneous cleanup | Applicable substantive additions in divergent paths present; other paths match their last 4B postimages. Preserve custom text and UI. |
| 137 | #11010 skip ally calculations during switch-in evaluation | InitializeSwitchinCandidate skips self, allies and fainted battlers; entire master function matches apart from a trailing space in a comment. The thinking-time test file matches upstream blob. Do not run it at this checkpoint. |
| 148 | #11052 controller checker savings/fix | IsAiVsAiBattle, InitBtlControllersInternal, BtlController_HandleLoadMonSprite, BtlController_HandleHealthBarUpdate, BtlController_HandleSwitchInShowSubstitute, BattlerIsPartner and GetBattlerTrainer match master. IsValidForBattleButDead is absent in both as superseded. |
| 173 | #10854 partner cleanup | Partner header, implementation and frontier utility match last 4B postimages; substantive additions in remaining divergent paths present. |

## Preserve Patina behavior

- ShouldSwitch invokes ShouldSwitchIfRelevantStatsLowered instead of upstream ShouldSwitchIfAttackingStatsLowered. This is an intentional custom policy covering viable physical/special attacks, defensive stat loss, meaningful speed loss, support moves, and relevant coverage. Do not regress to the upstream policy.
- GetShouldSwitchMoveData additionally recognizes MOVE_EFFECT_FREEZE, MOVE_EFFECT_FROSTBITE and MOVE_EFFECT_CORRODED. Retain the Patina status rules.
- InitializeSwitchinCandidate differs only in comment whitespace. No remedial edit needed.
- Do not replace Patina EXP calculations, battle-type configuration, custom status handling, or timing expectations to force blob equality.

**4B disposition:** no concrete outstanding interface migration identified. No code, test, or workflow file changed. No build, regression dispatch, or test execution. This does not certify runtime correctness.

Next gate 4C: shared RNG and two-turn move interfaces (rows 50, 53, 59, 61, 119, 292), then targeted AI changes (rows 6, 24, 68, 154, 165). Start with call-site audit and the absent Smack Down test from row 292. Keep move-end sequencing and eject-item cleanup in the later coupled gate.
