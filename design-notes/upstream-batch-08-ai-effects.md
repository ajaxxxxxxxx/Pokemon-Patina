# Batch 8 — AI and effect interactions

Base: e2cea2bd43ac30203843652ac92a79f70dcbe47d

## Upstream ledger verification

- #11058: Terrain-clearing AI uses the actual terrain enum and groundedness-aware Grassy Terrain damage checks. Already integrated; no duplicate patch.
- #11071: Type-overwrite coverage prediction already integrated. Reconciled the existing helper with Patina's actual multi-type overwrite results and Magic Powder's caster typing.
- #11081: Spite uses the upstream dedicated RNG, valid slot checks, and saturating PP reduction. Already integrated; no duplicate patch.

## Patina follow-through

- Battle resolution and AI both use a single type projection; Harmonize preserves secondary/third types, Neutralize replaces only Acid/Poison, and Magic Powder uses Magic only for Magic users. Actual type locking and field timers remain in the engine handler.
- AI screen removal uses the same post-hit predicate as the resolver and the existing doubles effect group. Strip Coating and Magic-user Mystical Fire still remove screens after damage, not before.
- Enchanted Terrain ignores ineligible spell secondary effects and those suppressed by Sheer Force; accuracy benefits remain separate. Custom terrain additional effects share the standard terrain grouping.
- Removed a redundant break after Ice Spinner scoring.
- Added regression definitions for shared overwrite projection, Magic Powder and screen removal eligibility.

## Verification

Static source reconciliation only. Build and regression execution pending the consolidated validation batch. No changes to selected-generation configuration, custom field mechanics, Appraisal design, or gMoveAtSelection.
