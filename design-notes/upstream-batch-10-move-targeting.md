# Batch 10 — Move behavior and targeting

Base: 237e9c2e385c6db88a61350b5bdc34119af2ec94

## User clarification

Inverse battles are a recurring, deliberately selected encounter format in Patina, not the default ordinary battle rule. Preserve the existing encounter-specific flag mechanism. This supersedes the earlier "inverse default on" wording in the ledger. No battle-format or generation setting is changed in this batch.

## Upstream dispositions

| Ledger item | Upstream SHA | Reconciliation |
|---|---|---|
| 17 / #10724 | f648edbe750f8793e92d6d797fcc12a1d932a229 | Already migrated to HandleSetEffectDisable, including generation-specific RNG/timers, zero-duration handling and tests; preserve Magic-user Confuse Ray eligibility. Standardize invalid-move guard. |
| 27 / Fillet Away | 3a1feb13dc5fd959e643b4c9f698c180c1f576ac | MoveEndSetValues resets resolution and stat-change battler. Already present. |
| 94 / #10926 | fa8f65444d16e3b967f42a345463235c35b8b2ae | Jaw Lock own volatile and clearing on switch/faint, Shield Dust/Cloak tests, metadata and replacement tests already present. Reuse CanBattlerEscape for AI switching instead of duplicated partial checks; assert both battlers locked in existing test. |
| 95 / #10912 | 9703730bd6db08bc18e6137442cc9dfb59c31d51 | Future Sight target fallback and target failure flags already present, tests already present. Adapt immunity regression to Normalize + Ghost because Patina Future Sight is Cosmic. |
| 111 / #10952 | 3267b497af7de6332419d2086e81a7dd5f2cbcff | Saved-message script, Spite/Sketch/Recycle and related controller ordering already present. |
| 138 / #11009 | 580bd4be4c0d08b6a537d7354303f42cd0138819 | Recharge config and tests already present; retain selected generation. |
| 146 / #11046 | d7ee392a2ca13fb708258940614a48b32a90992c | IsMoveValid framework and selection script fixes largely present or superseded by newer handlers. Convert remaining equivalent sentinel checks in effect/last-move/custom AI paths. Do not remove gMoveAtSelection without equivalent selection-time semantics. |
| 147 / #11040 | e7ec9ea94469b57dbc96e8c61841e24e3a31b382 | Multi-stat animation already present. |
| 151 / #11042 | 8b10030b4c42f2b481567bcf43eb46eb64679d93 | Party-aware alive count and forced-switch slot selection already implemented with current PartySlot helpers. |
| 182 / #11096 | 99044bce67356d817aa54f991d7011162819f6f1 | MoveEndNaturalGiftItemRemoval already guards original battler party slot; tests present. |
| 189 / #11109 | 234fe1c7bcb4fd8a362ee03d28f92fe281b390a9 | Acupressure stat selection and tests present. |
| 192 / #11088 | e037034fa28a3437c38ba0d015b1911a837c4a66 | Correct sides for Defog; unified Smack Down regression tests present (including metadata-based Fly assumptions). Do not restore removed duplicate tests. |
| 195 / #11106 | 5953fb6cbe13bfa165467a536c31fb568570011c | Future Sight source party-slot lookup and animation indexing already present. |
| 205 / #11114 | 607f1d6d593243e996815b82da9088b67feac556 | Gimmick-aware Encore, dynamic category including Hidden Power, semi-invulnerable Magic Bounce, field-target Substitute and current bounce state resets already incorporated/superseded; no legacy targetsDone field. |
| 235 / #11160 | 4a6cb621cced5164604468efd84ab07fe3640f7d | Odor Sleuth data and tests already present. |
| 239 / #11167 | e6541d5764e9f888985f5232adbf3ffb82b3df65 | Substitute fade-once logic and test already present. |
| 241 / #11165 | 49711b3df030bd5b43826eabea211fd44766f2c9 | Correct Curse animation already present. |
| 274 / #11214 | eaf6231d9db766a1b01448e6120cea8a933f12b0 | Adopt shared CanBattlerAvoidContactEffects for Beak Blast; include upstream test. |
| 278 / #11211 | 09d6f02a79781a882522aec5ada97637093f9806 | Adopt user base-species check for Reflect Type, regression updates plus Arceus target copy test. |
| 282 / #11227 | ff2e9030a2172b88cbe6a74c41b0818c744ddc51 | Adopt healthy-user animation vs cure path for Take Heart, explicit battler status clear. Retain Focusing Lens Meteor Shower gate, Frozen as paralysis-like and Corroded, add/retain applicable tests. |
| 290 / #11229 | 2091da0452687d8d51b2ac6b65f1e16d0b232d02 | Adopt selected Snatch move history and existing test assertion; no modification to availability. |

## Preservation and validation

No move balance, learnset, battle-format flag defaults, generation settings or custom mechanic changes beyond reconciliation. Retain Focusing Lens weather-gated status cure, Cosmic Future Sight, custom type and Spell design. No temporary compatibility layer. Added/adapted regression definitions, no tests run. Source comparison and commit verification only; compilation and consolidated testing pending.
