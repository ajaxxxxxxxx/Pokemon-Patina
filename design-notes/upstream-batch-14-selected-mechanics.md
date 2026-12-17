# Batch 14 — Selected battle mechanics

Base `3a3a8888256e30e8d2d7ba929357aed44b13ebb1`. Reviewed ledger rows 44, 60, 66, 261 and 296.

## Enabled for Patina

- Run Away bypasses trapping moves and abilities. Use the shared escape checks in trainer AI. Battle Arena and Commander restrictions remain in place.
- Milk Drink restores half of the user's or ally's maximum HP. Use the same targeting in tests and gameplay. The AI scores self recovery in opponent slots, which SetFinalChosenTarget resolves to the user. Ally choices use the existing Heal Pulse logic.
- Sheer Force keeps its boost and suppression of eligible move effects. Resume at MOVEEND_COLOR_CHANGE instead of upstream's later MOVEEND_CARD_BUTTON so that Color Change, Berserk, Anger Shell and target berries get their normal checks alongside Red Card, Eject Button, Emergency Exit and Pickpocket. Preserve the attacker's Life Orb and Shell Bell exceptions, form-change guard and Patina's existing Spell eligibility.

## Unchanged

- GEN_LATEST remains GEN_9. Healer stays at 30%. Independent pivot timing, simultaneous Emergency Exit, revival forms, Flash Fire persistence, Toxic Boost, Stalwart and Commander rules remain unchanged.
- Existing battle messages, Aura Guard, Mega Sol weather checks and the Skill Swap target correction are retained. Special Order was integrated in Batch 13. Other Champions-specific changes were outside this selection.

## Validation

Updated tests use Patina defaults for the selected behavior. Verify the player and AI healing choices, trapped switches, the target reactions above and the existing Sheer Force damage, Spell and attacker item tests at consolidated validation. Static source review only.
