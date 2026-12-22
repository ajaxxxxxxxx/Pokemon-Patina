# Player progression and competitive access

## Dynamic badge-based soft level cap

| Badges held | Next challenge | Gym ace target level | Soft cap |
|---:|---|---:|---:|
| 0 | Gym 1 | 15 | 20 |
| 1 | Gym 2 | 25 | 30 |
| 2 | Gym 3 | 35 | 40 |
| 3 | Gym 4 | 45 | 50 |
| 4 | Gym 5 | 55 | 60 |
| 5 | Gym 6 | 65 | 70 |
| 6 | Gym 7 | 75 | 80 |
| 7 | Gym 8 | 85 | 90 |
| 8 | League | 100 | 90 |
| League cleared | Postgame | — | 100 |

There is no hard badge-based level cap. Pokémon can gain levels above the soft cap, up to the ordinary maximum of 100. Rare Candies and Exp. Candies are not restricted by badge progression. Badge acquisition immediately updates the soft cap (the eighth badge retains 90); the League clear flag unlocks 100. No XP overflow is discarded because of badge progression, and ordinary level-up evolutions remain available. This replaces the earlier hard-cap and tiered catch-up proposals.

Use these bands to plan route encounters, trainer levels, gym teams and resource availability. Suggested common wild encounters per gym: 3–12, then 13–22, 23–32, 33–42, 43–52, 53–62, 63–72, 73–82; ordinary trainer ranges 5–13, then 15–23, 25–33, 35–43, 45–53, 55–63, 65–73, 75–83. These are guidelines, not mandatory restrictions.

## Early weather gym access — Hemlock's research assignment

The environmental-control gym is Gym 1 or Gym 2 (exact placement TBD). Professor Hemlock sends the player to investigate the district's persistent weather anomalies as a research assistant. Recovering and delivering all three Weather Goggles components is required to reopen the gym: scientists assemble them for safe access to a hazardous section of their facility. The gym reopening is presented as the apparent quest conclusion. Only after defeating its leader does the player learn of Team Gild's second break-in and theft of Castform; Catalyst Labs does not request its return. The theft does not revoke access. Rescue and returning to neutralize the weather-control device with Castform wearing the assembled Weather Goggles are optional parallel objectives, never mandatory gates for League progression. The assembled goggles must remain accessible to unsponsored players after the mandatory delivery. Full environmental restoration is a hidden prerequisite for persuading Suicune much later, not a badge gate. See [Castform narrative arc](narrative-outline.md#early-environmental-plot--castform-and-the-weather-gym).

## Experience distribution and adaptive Exp. Share

The Exp. Share is a toggleable key item, off by default. Wild battles use the normal base XP pool; trainer battles multiply it by 1.5. With Exp. Share off, split the pool evenly among eligible participants. With it on, divide half among participants and half among eligible party members, including participants. A participant receives both allocations.

Combine each recipient's allocations, apply the existing individual XP bonuses and opponent-relative level scaling, then apply the soft-cap modifier once, using that recipient's own level before the award:

| Recipient level | XP multiplier |
|---|---:|
| Strictly below half the current soft cap | 1.5x |
| At least half the soft cap, up to and including the soft cap | 1x |
| Strictly above the soft cap | 0.5x |

Integer arithmetic truncates fractions. A lead Pokémon's level never changes the soft-cap multiplier of another recipient. The postgame cap of 100 retains catch-up XP below level 50. Capture XP and ordinary individual bonuses remain enabled. Fainted Pokémon and eggs remain ineligible under the existing battle rules.

## Competitive access milestone — before Gym 6

Mandatory availability deadline: when the player first becomes eligible to challenge Gym 6 (five badges, cap 70), all seven requirements below must be met. Availability is not automatic ownership; costs, challenges, quests and exploration can still gate acquisition.

1. Competitive held items: repeatable Battle Tree-like random trainer battle facility with rewards exchange or equivalent reward system. Use player-owned Pokemon normalized to level 50, or rental teams. Facility battles should not require grinding to the current campaign cap; exact modes, rental rules, reward economy and opponent pools TBD.
2. All Mega Stones: an obtainable path to every planned stone by this milestone, including difficult or lengthy quests; possession is not guaranteed. Existing special requirements such as Eeveeite collection quest remain relevant. Mega activation access must be consistent with this goal.
3. Move tutor and move relearner: both services accessible.
4. EV management: means to reset and deliberately influence/train EVs.
5. Substantial Safari, Friend Safari and other limited-access encounter areas available, potentially with sponsorship-dependent access. Preserve the optional sponsorship model; exact access tiers TBD. Specialized type-focused Safari habitats have increased hidden ability encounter rates and serve as alternative environmental evolution locations; see the Safari habitat section below and [abandoned Eeveelutions](sidequests.md#abandoned-eeveelutions). Existing evolution routes must remain available without relying on post-Eeveeite encounters.
6. All environment types, weather conditions and locations necessary for special-condition evolutions accessible, including Acid Rain and other relevant location-based evolutions. Do not require a later badge just to reach a required environment.
7. TMs accessible by this milestone; exact distribution, acquisition cost and whether every individual TM must be obtainable at this point remain to be specified.

Before finalizing maps and quests, verify availability routes against the five-badge milestone, including sponsorship restrictions and dependencies. Early access is permitted. No requirement to give everything away for free.

## Specialized Safari habitats

Eden Reserve operates compact, approximately single-screen, type-focused Safari habitats. Each has a square central encounter area (grass or equivalent), a surrounding encounter-free walking ring, and optionally a central 3x3-tile body of water where appropriate. Wild encounter pools emphasize the habitat's type and have increased hidden ability rates; exact rates and species pools TBD.

| Planned habitat | Type | Environmental Eevee evolution |
|---|---|---|
| Toxic Marsh | Poison | Noxeon |
| Dust Basin | Ground | Loameon |
| Crystal Cavern | Rock | Litheon |
| Butterfly Sanctuary | Bug | Papileon |
| Twilight Grove | Ghost | Spectreon |
| Caustic Wetlands | Acid | Erodeon |

Each habitat provides an alternative high-friendship level-up evolution trigger, comparable to Moss Rock or Ice Rock. Names may be refined during map development.

| Visit rule | Unsponsored | Eden-sponsored |
|---|---|---|
| Entry fee | 500 | Free |
| Step limit | 100 | Unlimited |
| Wild battle limit | 10 | Unlimited |

Unsponsored visits end at whichever limit is reached first; both counters reset on entry. Proposed implementation: count movement steps throughout the habitat, including the safe perimeter, and completed wild battles including captures, fleeing and defeats; if a limit is reached during a battle, eject after battle resolution. Sponsored visits disable both limits. Normal battle/capture mechanics are intended rather than traditional Safari Ball-only encounters, consistent with training and evolution in these habitats. Exact counter integration, exit behavior, encounter rates and special encounter retry handling require implementation/testing. The abandoned Eeveelution quest is separate from the access rules; see [sidequests](sidequests.md#abandoned-eeveelutions).

## Main Safari — abandoned breeding Pokemon

The region's one large Safari Zone, comparable in scale to Emerald's Safari Zone, houses Pokemon released en masse as unwanted products of competitive breeding. Use normal wild battles and ordinary Poke Balls, not bait, rocks or Safari Balls. All Pokemon caught here start at zero friendship, reflecting their previous treatment. Wild encounters provide access to egg moves. NPCs scattered throughout the reserve lament releasing the wrong Pokemon, neglecting to check shininess, or releasing a Pokemon carrying an important item. Free overworld pickups include discarded special grasses (herbs), EV training items and staple TMs. Exact item placement, species pools, egg move distribution, IV/shiny/hidden ability rates, admission and visit limits are TBD. Second Chance Reserve is the location name; joint Eden/Pedigree involvement is a proposal. This large reserve is distinct from the six compact specialized Safari habitats.

The mandatory pre-Gym-6 road-closure investigation requires entering Second Chance Reserve and finding the fugitive former Gym Leader. Either surrendering him or submitting false evidence of his departure reopens the roads; only surrender preserves eligibility for sponsorship after Gym 6. See [narrative outline](narrative-outline.md#pre-gym-6-road-closure--fugitive-former-gym-leader). Reserve admission must permit unsponsored story progression; the investigation must not delay the competitive access milestone beyond eligibility for Gym 6.

## Postgame gym progression

After defeating Grand Champion Enigma and entering the Hall of Fame, the player is Champion. Enigma explains the League needs a few days to reorganize and directs the player to visit all eight gyms once reopened. The Elite Four reinstates former leaders with successful petitions; incumbents otherwise remain. All gyms reopen with revamped subordinate and leader battles regardless of sponsorship and quest outcomes. The player certifies each gym by defeating its new/postgame leader. Track eight persistent certification flags independently of original badge progression and historical badge inventory. Defeating a reinstated leader awards their historical badge again, permitting delayed legendary prerequisites.

All eight certifications unlock repeatable Elite Four challenges/title defenses against former Champion Enigma, who promises "I plan on making you work to keep your title. See you again soon." Losing a rematch should not revoke the title, certifications or content access. Exact rematch difficulty, teams, rewards, reopening trigger and timing relative to Mewtwo gauntlet TBD. Prefer a story milestone over a mandatory real-world RTC wait; the few days are narrative timing, not a fixed clock requirement. Keep the Mewtwo plot and ordinary postgame access independent unless a later design decision specifies otherwise. See [Champion handover](narrative-outline.md#champion-handover--eight-individual-gym-assessments).

### Battle Facility special encounters

The three recurring Hemlock recruits and Magician Enigma are special facility opponents. Their facility teams may differ from campaign rosters; the Opportunist eventually uses an all-fossil team including Patina-original fossils and signature Archeops. Post-League eligibility for these special encounters is proposed, not a restriction on the existing pre-Gym-6 competitive facility access milestone. Exact unlocks, frequency, team sizes under facility rules, sets and rewards TBD. See [rival designs](narrative-outline.md#recurring-rivals--hemlocks-recruits-and-magician-enigma-locked-design).

## Sponsored traversal and fishing equipment

The highest-quality fishing rod and fastest bicycle are exclusive sponsorship benefits. Lower-quality fishing rods and a standard bicycle remain available without sponsorship. Proposed assignments: Eden Reserve provides the Super Rod; Catalyst Industries provides the High-speed Bike. Exact item names, speeds, fishing encounter differences, acquisition timing and handling on loss of sponsorship remain TBD. Unsponsored equipment must permit all mandatory story traversal.

## Poké Tools

The demo gives the player one reusable Key Item in the starting sequence. Use
`giveitem ITEM_POKE_TOOLS, 1` when placing it in the campaign. The kit uses
the same badge checks as the field moves. No party compatibility, move slots,
HM discs or additional save flags are required. Learned moves still work.

| Badge | Tool | Control |
| --- | --- | --- |
| 1 | Shears | A at a cuttable tree |
| 2 | Lamp | Use Poké Tools in a dark cave |
| 3 | Drill | A at a breakable rock |
| 4 | Power gloves | A at a boulder, then push |
| 5 | Surfboard | A facing surfable water |
| 6 | Flight | Use Poké Tools outside and choose a Fly destination |
| 7 | Dive gear | A over a dive spot, B to surface |
| 8 | Jet drive | A while surfing north into a waterfall |

Use the kit in the correct puzzle positions in Desert Ruins and Ancient Tomb.
The drill gets normal rock drops without a party ability bonus. Optional grass
cutting from the party menu remains a learned move feature.

For a field check, use a party with no HMs. Cancel each prompt, repeat and
accept, then confirm movement resumes. Check the Fly map from the bag and
registered shortcut, both on cancel and after landing. Test a complete dive
and surface cycle, a waterfall, and a rock encounter. Repeat without the
relevant badge to verify the obstacle stays locked.
