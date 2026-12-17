# Upstream reconciliation — Batch 11: abilities, items and statuses

Base: `4033dbecca30a6b5693957c5f6b04ec9c70bdac6`. Only the integration branch is changed.

| Upstream revision | Disposition |
| --- | --- |
| [Rework and Bugfix Truant to match the official games functionality (#10719)](https://github.com/rh-hideout/pokeemerald-expansion/commit/c083c422428cb92d7510c29826a81d2433e4584c) | Already integrated: Truant state and official behavior. |
| [Fix Truant volatile usage (#10769)](https://github.com/rh-hideout/pokeemerald-expansion/commit/0b53ecfae418d6c37bae545d550fba0fa23ebec0) | Already integrated: Truant volatile handling. |
| [Faster Item Popups + Bug Fixes (#10759)](https://github.com/rh-hideout/pokeemerald-expansion/commit/e2dcade9bae56e345a036734f73721d0723c6673) | Already integrated: item popup scripts and related infrastructure. |
| [Clean up after Truant PR (#10813)](https://github.com/rh-hideout/pokeemerald-expansion/commit/7d8165f68f68052c80230f379a17cefc0573bdbd) | Already integrated: shared ability lookup cleanup. |
| [Fix Mimicry activating with no terrain active (#11053)](https://github.com/rh-hideout/pokeemerald-expansion/commit/302a8fba247da8e2b0d65fdcee51219195ca4618) | Already integrated: no-terrain guard; retain Patina terrain mappings. |
| [Fix Cud Chew activating without consuming a Berry (#11059)](https://github.com/rh-hideout/pokeemerald-expansion/commit/05b5f173df8f0fa800e43a5510e6c61cca163c5d) | Already integrated: positive Cud Chew timer guard. |
| [Fix freeze when a mon tries to switch (#11087)](https://github.com/rh-hideout/pokeemerald-expansion/commit/dc9d6a9f69286529732f285cec3dec82c8656edd) | Already integrated: valid replacement slot before switch action. |
| [Fix Pressure increasing allies’ PP usage (#11091)](https://github.com/rh-hideout/pokeemerald-expansion/commit/cd0d3074b8b78b73447487bf94c9c80d3ad02eb8) | Already integrated: ally Pressure generation gate. |
| [Fix newly inflicted freeze that thaws immediately (#11095)](https://github.com/rh-hideout/pokeemerald-expansion/commit/fdb68c192b53a6d64295b60f075729fe0dc3d413) | Not adopted: Patina Frozen is paralysis-like, not a thawing immobilization status. |
| [Fix ability pop up on wrong battler (#11120)](https://github.com/rh-hideout/pokeemerald-expansion/commit/2aaac32e612c2f3bdc4333af1bc6fab958b8c079) | Already integrated via GetRestFailureScript: correct ability popup owner. |
| [Fixes to (I believe) incorrect berry bonuses in all configs, fix to mutations' berry string (#10944)](https://github.com/rh-hideout/pokeemerald-expansion/commit/c9a7ce3b25d9211ebac83549d00db1d73cc81989) | Already integrated: berry tree bonuses and watering. |
| [Fixes ateBerry inconsistency (#11141)](https://github.com/rh-hideout/pokeemerald-expansion/commit/0c7181b2620105133e6ff6f3520ff59c23466f20) | Already integrated: persistent belchActive and per-activation ateBerry. |
| [Fix Skill Swap activating switch-in abilities twice (#11185)](https://github.com/rh-hideout/pokeemerald-expansion/commit/01abcebe1054d2846f0d2af2d1b18cd1697ab964) | Already integrated: Skill Swap switch-in script sequencing. |
| [Fix status items curing volatiles (#11200)](https://github.com/rh-hideout/pokeemerald-expansion/commit/50f49e4ff950db9aec72fad03e221cbbccbe42f4) | Adopted: only all-status cures remove confusion and infatuation. |
| [Fixes Protean/Libero being unable to activate when reobtained (#11215)](https://github.com/rh-hideout/pokeemerald-expansion/commit/9a5599366db206a23cf8ad6a0003c4e728d55f40) | Adopted: reset Protean/Libero when ability flags are cleared. |
| [Fixes Meloetta and Gigantamax mons overwriting ability on form change (#11213)](https://github.com/rh-hideout/pokeemerald-expansion/commit/13c368fea3e206e66ad9d56faf6218de455d5f45) | Adopted: preserve overwritten ability through same-native-ability non-Mega form changes. |
| [Add Accuracy/Evasion Ability and Item Popups (#11219)](https://github.com/rh-hideout/pokeemerald-expansion/commit/0261de6479ea9e54213c9e68f76f25c68c6d6d43) | Adopted: shared AccuracyCalc, miss reason enum, popup scripts, AI consumer and tests. |
| [Accuracy/Evasion Ability and Item Popup loose ends (#11240)](https://github.com/rh-hideout/pokeemerald-expansion/commit/72c24c67e3dcdba7b3ef096acf8dd7ae479b202e) | Adopted: upstream naming cleanup. |

## Patina-specific reconciliation

- Accuracy stages, Magic Terrain +10% Magic/Spell modifier, Burning Brightly +10% user/ally and evasion-item bypass, 90% Rock Slide, and existing weather/item modifier ordering remain unchanged.
- The shared engine returns numeric accuracy and attribution thresholds; AI reads totalAccuracy rather than duplicating the calculation.
- Use an inclusive 0–99 roll (not upstream 0–100) to maintain exact percentage probabilities, clamp attribution thresholds before subtraction, and retain OHKO and bypass behavior. Test-runner forced outcomes use actual range endpoints.
- Preserve generation settings, inverse encounter behavior and custom types/statuses. Dynamax remains disabled; existing test fixture correction does not enable it. Full build and regression validation pending the consolidated validation stage.
