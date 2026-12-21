# Batch 12 — Overworld, trainers, debug tools and items

Base `bc360db946d5b097c2883e55dc8d0a5fbf32e7a9`. Scope follows the 63 Batch 12 entries in the compatibility ledger. Earlier changes were checked against the integration branch and the ledger. Intermediate revisions superseded by later APIs were left in place at their newer equivalents.

## Integration decisions

- Migrated trainer gender constants and enum across C, headers and map scripts. The custom InsideOfTruck intro contains none of the old gender branches. Preserve its demo setup.
- Use trainer data for doubles eligibility. Verified all 40 Patina trainer script calls against trainers.party and cleared the obsolete flag in 18 lab doubles calls. No party composition, inverse settings or encounter formats changed.
- Use upstream B_SELECT_NO_EFFECT_ITEMS at GEN_LATEST. An ineffective eligible item costs an action and is returned to the player. Retain Persistent's duration for Mist, guard player refunds, preserve partner targeting for Dire Hit, and consume Full Restore after HP-only healing. Test coverage includes a successful HP-only use and ineffective items.
- Move weather indicator display to the player action controller. Keep the existing Patina weather mappings.
- Include new-game storage clearing, camera ground-effect suppression, debug party access, Frontier debug tools, text color and Safari transition fixes. No optional gameplay enabled. Keep Patina's breeding inheritance rules.
- Static patch and call-site checks only. Build, runtime and regression results remain pending. Include the lab doubles party-size gate, Safari manual exit, weather menu transitions and item refunds in validation.

## Pinned upstream revisions

| Ledger | Revision | Treatment |
| --- | --- | --- |
| 7 | [Adds Bring X Pick Y functionality (#10370)](https://github.com/rh-hideout/pokeemerald-expansion/commit/4a8e081d619b47241f5ce2e7524297b05eea9952) | Retained existing implementation or successor |
| 9 | [Type checking for functions adjacent to dex numbers (#10703)](https://github.com/rh-hideout/pokeemerald-expansion/commit/f3511a65408223a4411494e398aecb5cc1b217da) | Retained existing implementation or successor |
| 15 | [upcoming: Clamp Battle Frontier entry count to MAX_FRONTIER_PARTY_SIZE (#10677)](https://github.com/rh-hideout/pokeemerald-expansion/commit/20643cb62969ce14b339e2f8b5e88cac490a3c52) | Retained existing implementation or successor |
| 16 | [BXPY: Fixed an issue related to empty trainer parties resulting from non-default difficulty modes (#10737)](https://github.com/rh-hideout/pokeemerald-expansion/commit/88a95a00c0e7859f00e7dd79aad089d099a7878a) | Retained existing implementation or successor |
| 23 | [Fix asymmetrical follower turning when used as object events (#10764)](https://github.com/rh-hideout/pokeemerald-expansion/commit/787d6f6c005b16cc657b46d09cbe632236e5d324) | Retained existing implementation or successor |
| 48 | [Helper function to init BagPockets (#10793)](https://github.com/rh-hideout/pokeemerald-expansion/commit/324e2dd58263fc49d844278f014460a4e324e799) | Retained existing implementation or successor |
| 62 | [Start on party when selecting mon for chooseboxmon (#10832)](https://github.com/rh-hideout/pokeemerald-expansion/commit/92ca82d96893206cdddd482e649a5b3555a1a027) | Retained existing implementation or successor |
| 63 | [minor trainer see refactor (#10827)](https://github.com/rh-hideout/pokeemerald-expansion/commit/5ffcf1d8ebbcdb94d33c8532bfaf94108dfcc941) | Retained existing implementation or successor |
| 64 | [Add new trainer type - single trainer (#10833)](https://github.com/rh-hideout/pokeemerald-expansion/commit/1a2d791b0b3d3c362d878d80d4db98f7798a124d) | Retained existing implementation or successor |
| 67 | [Clearer trainer slide constants and comments (#10840)](https://github.com/rh-hideout/pokeemerald-expansion/commit/51d4d7f27ae0ef5fbba13eab60932000197b84b0) | Retained existing implementation or successor |
| 69 | [Ribbons adjustment for debugging (#10794)](https://github.com/rh-hideout/pokeemerald-expansion/commit/1f470bd923ae3ef4680068f8c93cc8fce5992d9b) | Retained existing implementation or successor |
| 84 | [Adds between and notbetween call and goto script VAR comparisons (#10701)](https://github.com/rh-hideout/pokeemerald-expansion/commit/fb34ae8c7b3162896dd9cad2da5eb41d4f686d19) | Retained existing implementation or successor |
| 85 | [Adds new debug command to fill party with mons that knows field moves (#10450)](https://github.com/rh-hideout/pokeemerald-expansion/commit/ba7a48fdf1f7dd6c1339d269351468c6414bc1a1) | Retained existing implementation or successor |
| 86 | [Fix Softboil and transfrom adjustments (#10904)](https://github.com/rh-hideout/pokeemerald-expansion/commit/90f2b120ea711ea2e4704c46d8a4994369f3de13) | Retained existing implementation or successor |
| 90 | [Instant Lose option in Battle Debug (#10918)](https://github.com/rh-hideout/pokeemerald-expansion/commit/ebf3cc7f852333b258632494d2487e3ed44a35c1) | Retained existing implementation or successor |
| 91 | [Adds Battle Info (#10479)](https://github.com/rh-hideout/pokeemerald-expansion/commit/7c4ef1fec0845b25fd09206fa6e084aa2ac2924f) | Retained existing implementation or successor |
| 92 | [Switch order and rename of debug Win/Lose Battle (#10925)](https://github.com/rh-hideout/pokeemerald-expansion/commit/8b47321cc92b6d5c1cf5b86103637c01d2fc6544) | Retained existing implementation or successor |
| 96 | [Fix soft-lock from cancelling party selection of caught Wild Pokemon (#10933)](https://github.com/rh-hideout/pokeemerald-expansion/commit/2a76d9eb3c536b586d90f7606a8c538c7996d08b) | Retained existing implementation or successor |
| 99 | [Cleanup code related to caught mon nickname and lost item (#10942)](https://github.com/rh-hideout/pokeemerald-expansion/commit/74f726fc3038d0199f6174940c24834b907c7c8e) | Retained existing implementation or successor |
| 100 | [Rock Smash item drops (#10716)](https://github.com/rh-hideout/pokeemerald-expansion/commit/5850797a43cb6bf482c4e035fa52830022f5617e) | Retained existing implementation or successor |
| 104 | [Remove redundant Mythical check in BXPY implementation (#10789)](https://github.com/rh-hideout/pokeemerald-expansion/commit/18f198beb4836e3380e1470dda61f1a4eadb511f) | Retained existing implementation or successor |
| 107 | [upcoming fix (#10956)](https://github.com/rh-hideout/pokeemerald-expansion/commit/e77323a4afa5da89903e8959caaa643d1efaf6a0) | Retained existing implementation or successor |
| 109 | [Fix typo in recent rock smash item PR (#10955)](https://github.com/rh-hideout/pokeemerald-expansion/commit/20147a720f9dc44bc681c944f6d96bf5a5ced41b) | Retained existing implementation or successor |
| 113 | [Refactor mon generation in battle facilities (#10913)](https://github.com/rh-hideout/pokeemerald-expansion/commit/3d5371591a01b6b9fc6f0e7efdfc3c054ce0795f) | Retained existing implementation or successor |
| 115 | [Safari rework (#10446)](https://github.com/rh-hideout/pokeemerald-expansion/commit/58007d347825b83dd16ae2c331b0e9726af3efc4) | Retained existing implementation or successor |
| 116 | [Fix post-merge bug (#10963)](https://github.com/rh-hideout/pokeemerald-expansion/commit/bda26d0a49d6aacca6796045522731b66f7d1568) | Retained existing implementation or successor |
| 131 | [Add missing break to EVO_MODE_SCRIPT_TRIGGER (#11002)](https://github.com/rh-hideout/pokeemerald-expansion/commit/48b1d4ca21119d96a486f5df56fa9f02bfe30774) | Retained existing implementation or successor |
| 141 | [Prevent fused mons from being released (#11036)](https://github.com/rh-hideout/pokeemerald-expansion/commit/3ecef35381e321157c97c3aa0d064438026c7d68) | Retained existing implementation or successor |
| 142 | [fix pyramid trainers counting as battled when they shouldn't (#11035)](https://github.com/rh-hideout/pokeemerald-expansion/commit/0eab12c618e818dd5053ba62885591936dcadff0) | Retained existing implementation or successor |
| 143 | [Fix egg species bugs (#10846)](https://github.com/rh-hideout/pokeemerald-expansion/commit/0e6723c39664dee190ef8f99614282b2fad92911) | Retained existing implementation or successor |
| 150 | [Fix multibattle level up + other instances missing partner trainer check (#11050)](https://github.com/rh-hideout/pokeemerald-expansion/commit/85b917e0cab7054edde0736c69fb3597b739eb60) | Retained existing implementation or successor |
| 156 | [Disables ground effects for TRACKS_NONE (#10880)](https://github.com/rh-hideout/pokeemerald-expansion/commit/6194d5d58b0d47aed949a2b2d56ecc70309c6a95) | Retained existing implementation or successor |
| 159 | [Mining minigame (#6692)](https://github.com/rh-hideout/pokeemerald-expansion/commit/83dc0468d65c6cef958eeca223b1ff4ea4a8c3f8) | Retained existing implementation or successor |
| 160 | [Fix Master Ball failing to guarantee capture of Ultra Beasts (#11060)](https://github.com/rh-hideout/pokeemerald-expansion/commit/11533539eb070825c4df2e1d2eeb758e7de1ec41) | Retained existing implementation or successor |
| 161 | [party menu: handle `gText_XsYWereSwapped` for long combinations of mon + item names (#11012)](https://github.com/rh-hideout/pokeemerald-expansion/commit/31df832cc7fc3aa890bf3cd44f2df4baea369c23) | Retained existing implementation or successor |
| 162 | [Disabled mining minigame debug menu (#11066)](https://github.com/rh-hideout/pokeemerald-expansion/commit/608049fbb0cdcaf147367437c370c351b08f4427) | Retained existing implementation or successor |
| 169 | [Create Follower option in debug menu now let you choose partner id (#11072)](https://github.com/rh-hideout/pokeemerald-expansion/commit/4e5efe96824ebb38fd77d5230bc884226f42271c) | Retained existing implementation or successor |
| 177 | [Mining minigame cleanup (#11064)](https://github.com/rh-hideout/pokeemerald-expansion/commit/46123762a85369cf33c00a0972602213f0b440d2) | Retained existing implementation or successor |
| 178 | [Fix using honey calling escape rope function (#11073)](https://github.com/rh-hideout/pokeemerald-expansion/commit/debb515f8dcc5803f2ffa88e840b4f11a3c052f3) | Retained existing implementation or successor |
| 180 | [fix party reload when catching pokemon with follower partner (#11075)](https://github.com/rh-hideout/pokeemerald-expansion/commit/73ffe21a3448c67e6665cec4a168549e6e31e9c0) | Retained existing implementation or successor |
| 190 | [Fix berry blender bug (#11104)](https://github.com/rh-hideout/pokeemerald-expansion/commit/379c7360f89439ab1f4c4773189e66030aebb671) | Retained existing implementation or successor |
| 196 | [Bug Fix: Reset fire red E4 trainers after whiteout and fix Frontier Trainer Id's being used for Fire Red trainer battles (#11107)](https://github.com/rh-hideout/pokeemerald-expansion/commit/59691d699301874d963a38c86cffd55768cfbaa2) | Retained existing implementation or successor |
| 198 | [Automatic HOENN_DEX_COUNT and KANTO_DEX_COUNT (#11094)](https://github.com/rh-hideout/pokeemerald-expansion/commit/2076516b38fe8dcce047cd9cbbf806642d1c2631) | Retained existing implementation or successor |
| 200 | [Trainer id cleanup (#11113)](https://github.com/rh-hideout/pokeemerald-expansion/commit/1052743ab48e5f8046cf91b2942652daea1de2a7) | Retained existing implementation or successor |
| 202 | [Battle Info Menu: Fix battler positions to match vanilla (#11117)](https://github.com/rh-hideout/pokeemerald-expansion/commit/5314cc08b9c1f18820e311ce4519af84d0efd526) | Retained existing implementation or successor |
| 203 | [Battle Info Menu: Fix icon persisting upon using quick capture (#11033)](https://github.com/rh-hideout/pokeemerald-expansion/commit/9ceee11525e8305dea677278ebca1d4ed4ae91a3) | Retained existing implementation or successor |
| 208 | [Fix applymovementat potentially setting direction overwrite for wrong objects (#10202)](https://github.com/rh-hideout/pokeemerald-expansion/commit/39588ff79f61b51b4a96a34bdcd2855bd6f89b59) | Retained existing implementation or successor |
| 209 | [fix tv bug (#11125)](https://github.com/rh-hideout/pokeemerald-expansion/commit/82a257f9bc16726f9973bb1d515c6ce93f81a419) | Retained existing implementation or successor |
| 216 | [fix(config): add `I_` prefix to VAR_LAST_REPEL_LURE_USED (#11142)](https://github.com/rh-hideout/pokeemerald-expansion/commit/94e3ca6cf46833b4b503f91ef0402c3d6f679b0b) | Retained existing implementation or successor |
| 236 | [no trainer reveal when using trainer battle no intro (#11169)](https://github.com/rh-hideout/pokeemerald-expansion/commit/ebedd04c89b80ff2bcce02fb6c09869917e598d0) | Retained existing implementation or successor |
| 238 | [Fix default text in naming screen (#11170)](https://github.com/rh-hideout/pokeemerald-expansion/commit/871678106ddd4efbf478780a3124cbcb4425d085) | Retained existing implementation or successor |
| 248 | [Fix critical evo in multi battle (#11189)](https://github.com/rh-hideout/pokeemerald-expansion/commit/d6613d7d7547b519f50c6bf31a48944d0f5ed7cc) | Retained existing implementation or successor |
| 251 | [Fix battle info partner name (#11195)](https://github.com/rh-hideout/pokeemerald-expansion/commit/937685e972f3c6d0a215f5deeac8f3221fc37330) | Retained existing implementation or successor |
| 254 | [Fix giving a pokemon through the debug menu not making the pokemon menu function appear (#11190)](https://github.com/rh-hideout/pokeemerald-expansion/commit/5591baff84eb961bd57d77476b7971b8df0a57f3) | Integrated in this batch |
| 257 | [Disable floor ground effects for special spawned camera object (#11198)](https://github.com/rh-hideout/pokeemerald-expansion/commit/61490100a25542e0c0d4a9369a89a97fd76b583c) | Integrated in this batch |
| 259 | [Fully disable EventScript_RestorePrevTextColor (#11180)](https://github.com/rh-hideout/pokeemerald-expansion/commit/d1d730cc978c7bc8b537b7bb8657aeee17353b1a) | Integrated in this batch |
| 277 | [Clear fusion mons alongside PC mons for starting New Game (#11221)](https://github.com/rh-hideout/pokeemerald-expansion/commit/fdae2d1f92ab79d786c4909b5f24788578549073) | Integrated in this batch |
| 283 | [Misc safari zone fixes (#11226)](https://github.com/rh-hideout/pokeemerald-expansion/commit/e14645cb4654774729f1c8d155aea27cf683a30c) | Integrated in this batch |
| 293 | [rename enum Gender to enum TrainerGender (#10859)](https://github.com/rh-hideout/pokeemerald-expansion/commit/6767ef06e7a3ae0c476365164d5d434428159989) | Integrated in this batch |
| 294 | [deprecate isDoubleBattle script (#10834)](https://github.com/rh-hideout/pokeemerald-expansion/commit/058f687c77ac4a008fbf543bb802930716a432ab) | Integrated in this batch |
| 295 | [Add new config for selecting items with no effect (#9632)](https://github.com/rh-hideout/pokeemerald-expansion/commit/e58ddaf0d61d9ad2401c8fdf6935d79cbb9413bb) | Integrated in this batch |
| 302 | [Add new debug menu features related to battle frontier (#10986)](https://github.com/rh-hideout/pokeemerald-expansion/commit/b53cd9fafbce919ca5d46471bc2310e08d78f407) | Integrated in this batch |
| 303 | [fix weather indicator popups by moving ShowWeatherIndicator (#11241)](https://github.com/rh-hideout/pokeemerald-expansion/commit/8a4b07c325b9dc50dd57be04c857c779db2e5ea8) | Integrated in this batch |
