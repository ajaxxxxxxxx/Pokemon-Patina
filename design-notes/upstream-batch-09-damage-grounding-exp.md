# Batch 9 — Damage, grounding, EXP and defensive corrections

Integration base: 67cfd391517ab258f605391a9accfcb87b0ec19d

## Source reconciliation

| Ledger item | Source | Disposition |
|---|---|---|
| 97 / #10919 | 01c13a2dee8f5b8c9ac4b4c5c16de583158dd2da | Existing configuration, healing code and Absorb/Roost tests. GEN_LATEST remains. |
| 108 / #10953 | 7e33db242a775924aec62738320d7eb6f9db8bb2 | Superseded by Batch 7B metadata-based IsTwoTurnMove assertion; weather regression already present. |
| 110 / #10960 | 1e58353a3b2f1ffa66854e1f84076a54b04860fd | Existing stat-swap initializer. |
| 188 / #11085 | 3b9fda14c5d89dccca6b9817e9c68eb62bd8c4e6 | Widened damage fields and trainer-slide corrections already present; use final #11132 accumulated field, not transient helper. |
| 194 / #11108 | 8d71cfb026ee4946a5e155c613378d3c256d0947 | Existing absent-battler notOnField guard. |
| 211 / #11132 | 09cda899d0475ae47c6aa66a8164c364d517040c | Existing final accumulated-damage architecture; correct fall-through after saturation and avoid overflow during recoil percentage multiplication. |
| 243 / #11158 | 36d10277063731f3d5ff0d8781093a64d814be4f | Existing Tera Shell whole-move type override and tests. |
| 270 / #11222 | bb82bea98616809b0cc3b21c5dae878d0439000b | Adopt per-battler Substitute check and upstream Poison Gas test. |
| 273 / #11207 | f3c5e63fa6357f428cec92499804163f7abdd84e | Adopt minimum Substitute HP cost and upstream relevant Shedinja, pass, item, status, recoil and pivot tests. Do not expand Sturdy tests to obsolete GEN_4 behavior. |
| 281 / #11225 | 92a1f51b585607c429314b6e85a0a31c334aa87a | Use final <= GEN_6 trainer check; prior < GEN_7 equivalent; keep Patina GEN_6, 1.5x trainer-only, pool splitting, personal bonuses and cap scaling. Do not replay intermediate change. |
| 285 / #11149 | c479937d0aa6699d4857d868a13c7bcd92f705e0 | Adopt zero-speed guard, minimum revival HP and upstream regression cases. |
| 288 / #11233 | 6c9a89206cb6458a95dfe866831fa10b17d955b1 | Adopt DAMAGE_CATEGORY_NONE for MOVE_NONE. |
| 289 / #11230 | a9e4c931a2c70e06f6276d89eabe2958b60e7738 | Already migrated explicit battler, ability, hold effect in standard and Corrosive Touch callers. |
| 291 / #11217 | c3854a21aaaea4396067d3e3a78c9b57c8180180 | Adopt separation of grounding and type inversion, Iron Ball handling, AI knowledge-aware trapping checks, upstream terrain test. Preserve engine Ghost escape and old-gen Shadow Tag semantics in AI. Add direct Flying/Iron Ball/Air Balloon inverse Ground regression. |

## Preservation

Existing generation selections and Patina type chart unchanged. Inverse terrain participation remains physical grounding; inverse type effectiveness does not invert ability/item immunities. Spooky terrain and other Patina type modifiers remain intact. Iron Ball documentation reflects upstream neutral Ground behavior. No gameplay changes to EXP split/share or personal progression cap.

Static source comparison only. Full compilation and test execution remain pending the consolidated validation batch. No test execution or workflow dispatch in this batch.

Clarification for future batches: inverse battles are recurring encounter-specific battles, not Patina's default format. Batch 9's inverse corrections apply when such a battle is selected.
