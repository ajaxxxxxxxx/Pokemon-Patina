# Batch 13 — Move and species data

Integration base `90408af32c55c1eaf67ae51563d8b4b3895e712b`. Ledger rows 249 and 253.

## Move data (#11093)

Patina uses GEN_LATEST (GEN_9). The existing Champions branches were inactive. Set Screech, Metal Sound, Steel Wing and Frost Breath to 100 accuracy and Rock Slide to 90 accuracy with a 20% flinch chance. Screech remains Sound. No global generation changes.

## Species data (#11178)

The branch already had Mega Heatran's Water Compaction, the Battle Bond Greninja mega evolution and test, and Special Order in all three Mega Tatsugiri forms. Preserve the existing ability IDs, regional forms and learnsets.

Special Order was labeled unimplemented. Integrated its switch-in case, description, AI rating and two tests from #11118 (ledger row 296) here. Batch 14 should skip these already integrated parts and review the rest of #11118. The shared ability stat-change script grants one Special Attack stage on eligible entry or acquisition through Skill Swap.

## Verification

Checked the five move records, form data, switch-in case and test definitions. Added a data regression and corrected the Burning Brightly accuracy assertions so EXPECT_EQ does not apply typeof to a bit-field. Build and runtime validation remain pending.
