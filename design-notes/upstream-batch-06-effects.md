# Upstream reconciliation — Batch 6: move-effect infrastructure

Branch: PatinaUpstreamIntegration. Baseline: 4f4de47052679a0767e052f5c5ccd1a37f35e1a5.

## Patch disposition

| Upstream | Disposition |
| --- | --- |
| #10693 | Combined status-change ability block already present; retain Patina Synchronize and custom nonvolatile statuses. |
| #10637 | Status-effect refactor already present or superseded. |
| #10754 | Generalized onSide infrastructure already present; reconcile remaining Dynamax-aware fractional recovery calculation. |
| #10877 | Fainted-effects block already present. |
| #10900 | Status-effect cleanup already present or superseded. |
| #10903 | Overwrite Ability consolidation already present or superseded. |
| #10962 | Damaging-move user stat raises handled by existing shared self-stat framework. |
| #10966 | Self-stat classification already present, including Tera Blast and Order Up. |
| #10937 | Charge-turn effects already moved into charge canceler; migrate to timing metadata. |
| #10975 | Fling consumption already in move-end state; migrate associated effects. |
| #10995 | Attacker identity restoration for Poison Touch, Stench and Toxic Chain already present. |
| #11048 | Natural Gift item removal already in move-end state. |
| #11047 | Core Enforcer and Gastro Acid effect consolidation already present. |
| #11070 | Port explicit AdditionalEffect timing stages, associated battle-script and move-resolution interfaces, effect handlers and move metadata. |

The earlier patches were checked against the integration baseline rather than replayed over equivalent or superseding implementations.

## Patina adaptations

- Keep Spell eligibility and Hex-specific status selection in the shared effect check; retain the existing Patina move mechanics.
- Guard missing additional-effect metadata on direct scripted effects and preserve the final-strike behavior of ordinary effects under Parental/Familial Bond.
- Retain Toxic Chain status precedence in the shared nonvolatile handler, including Patina statuses.
- Preserve Persistent's extended side-effect durations and existing Red Card guard.
- Assign Tar Pit the same first-block trapping timing as Sand Tomb.
- Preserve Insistent checks for custom weather and terrain; recognize the new shared terrain-removal effect.
- Keep configured generation settings and custom weather/terrain identifiers unchanged.
- Update affected test definitions for parental bond, Toxic Chain, Ice Spinner and hazard placement following user fainting; add focused Patina Tar Pit and Insistent coverage. Hazard tests follow the active configuration instead of adding a separate Champions-only suite.

## Validation and follow-up

Source-level patch/dependency inspection only; removed interfaces were searched in the touched files and 99 other battle-related source/header files. No build, compilation, ROM execution or regression workflow was requested or run. Runtime effect ordering and test expectations remain unverified. This is not a wholesale import of upstream regression coverage; remaining test reconciliation belongs to the planned testing batch. Custom Z-status effects and later AI reconciliation remain separate work.
