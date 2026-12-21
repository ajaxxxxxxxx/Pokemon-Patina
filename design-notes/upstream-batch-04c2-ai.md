# Batch 4 — upstream AI reconciliation

Base: 63bbc6f9484a16d67f27ffe0faf52e997bbfd9d6. Upstream comparison pins: master 8a4b07c325b9dc50dd57be04c857c779db2e5ea8; upcoming b53cd9fafbce919ca5d46471bc2310e08d78f407.

## Reviewed patches
- #10544: crit rate scoring already present, including category-aware helper, Focus Energy/Laser Focus, Dragon Cheer and crit-boost additional effects. Patina Appraisal retains target-specific handling; Hidden Power uses stat-dependent categories.
- #10751: reliable single-target KO coordination in doubles already present; retain current Truant volatile and custom policies.
- #10841: Psych Up stat-copy evaluation already present.
- #10041: deep partner prediction flag and implementation already present. No new AI flags enabled, no Round-specific tests reintroduced.
- #11069: speed reduction scoring already present.
- #11080: split Focus Energy/Laser Focus and proper volatile checks already present.
- #11014: complete remaining AI consumer migration to IsTwoTurnSemiInvulnerableMove in bad-move scoring, effect scoring, doubles target coordination, switch evaluation, Truant vulnerability and negative-effect classification. Shared non-semi-invulnerable helper was migrated earlier. Match the pre-existing incoming-move fallback in the viability bonus rather than restricting it to a new prediction; both incoming and predicted are identical when prediction is enabled. Preserve other move-specific scoring and the Geomancy/Power Herb logic. Legacy engine effects and gimmick mappings remain until their owning batches.
- #11058: terrain evaluation already uses terrain-specific APIs, including Patina's additional detrimental-field handling. Engine/test remainder remains in the effect batch.
- #11071: generalized type-overwrite AI and effectiveness simulation already present, including Patina type-changing moves. Preserve existing custom checks.
- #11081: Spite AI already present. Guard invalid PP slot in singles and doubles and prevent unsigned subtraction underflow when Spite would exhaust an ally's Trump Card. No score-policy changes otherwise.

## Validation
Static source and patch-context review; no builds, workflow dispatches or regression tests. Retain existing Patina AI flags, RNG and scoring policies. Tests and full gimmick/effect reconciliation remain later work.
