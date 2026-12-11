# Patina Expanded Types (Mega Patina)

Status: type chart v1.1 implemented; other proposals remain exploratory unless separately approved. Branch: PatinaExpandedTypes, based on main. Preserve base Patina and demo separately. Unmentioned matchups are not approved or rejected.

## Design direction

Add Magic, Cosmic, Crystal and Sound alongside the existing Acid type (23 ordinary types; Stellar remains special-case). Unlike Acid, retroactively reclassify existing species and selected moves where conceptually appropriate. Keep vanilla-versus-vanilla interactions and current Acid engine baseline unless explicitly revisited. Offense and defense are independent; asymmetric matchups are desirable. Magic is a utility and coverage specialist like Psychic/Fairy, Cosmic a primarily special Dragon-like type, Crystal an alternative to Rock, Sound a low-interaction type with acoustic move diversity.

## Implemented chart v1.1 (approved for playtesting)

The engine implements the following chart in `engine/src/data/types_info.h`. All omitted relationships are neutral. Vanilla-versus-vanilla relationships and special-case types remain unchanged. This supersedes v0.3 and all earlier matchup proposals, but not unrelated field, move or species design work.

| Type | Deals 2x | Deals 0.5x | Deals 0x | Receives 2x | Receives 0.5x | Receives 0x |
|---|---|---|---|---|---|---|
| Acid | Grass, Bug, Rock, Steel | Normal, Water, Ground, Dragon, Ghost, Cosmic, Poison | Acid | Water, Ground | Rock, Steel, Poison, Fighting | Acid |
| Sound | Crystal, Ice, Rock, Psychic | Sound, Cosmic, Dark, Bug, Ground | Ghost | None | Fighting, Sound, Ground | None |
| Crystal | Magic, Dark, Ghost, Psychic | Fire, Water, Grass, Steel | None | Magic, Dark, Ghost, Psychic, Sound | Fire, Flying, Bug, Ice, Normal | Poison |
| Cosmic | Cosmic, Dragon | Normal, Steel | None | Cosmic, Bug, Poison | Normal, Fire, Electric, Ice, Sound, Acid | None |
| Magic | Crystal, Dragon | Normal, Psychic, Ghost, Dark, Fairy, Steel | None | Crystal | Normal, Psychic, Ghost, Dark, Fairy | None |

Sound and Ground mutually resist. Ghost attacks Sound neutrally; Sound attacks Ghost for zero damage. Sound has no natural weaknesses. Acid and Fire, Acid and Fairy, Crystal and Electric, and Fighting attacking Cosmic are neutral in the relevant revised directions.

Modern-generation 23x23 matrix totals: 74 super effective, 105 resisted, 11 immune, 339 neutral (529 cells). Engine commit: 89743ec346db9f9cc9057c135275c94cfb17f15f.

### Conceptual identities

- Acid: natural corrosive forces, industrial pollution, erosion and decay.
- Sound: instructive, destructive, beneficial and harmful noise, including communication and structure-shattering vibration.
- Crystal: gems and naturally ordered crystalline structures, distinct from sedimentary Rock and industrial Steel.
- Cosmic: space, other dimensions, other times and guardians of natural law.
- Magic: supernatural forces not adequately represented by Fairy, Ghost, Dark or Psychic.

These identities do not prescribe offensive or defensive roles. Species, move and field-mechanic changes require separate approval.

## Species reclassification candidates (not approved individually)

Magic: Braixen/Delphox, Misdreavus/Mismagius, Hatterene family, Hoopa, Alakazam, Mr. Mime, Jynx, Grimmsnarl family. Cosmic: Cleffa family, Deoxys, Staryu family, Lunatone, Solrock, Minior, Elgyem family, Jirachi, Celebi, Dialga, Palkia, Cosmog family, Necrozma, Eternatus. Consider meteor-associated evolution stones; not every stone evolution or time-displaced Pokemon automatically qualifies. Crystal: Gigalith family, Carbink, Diancie, Glimmora family, Cryogonal, Regice, Aurorus, Terapagos, Mega Sableye, Mega Steelix. Sound: Whismur family, Noibat family (Sound/Dragon), Zubat family (Poison/Sound), Woobat family, Chatot, Kricketune, Chimecho family, Jigglypuff family, Toxtricity, Meloetta, Primarina, Rillaboom, Skeledirge, Audino.

## Type-dependent move specialization

Curse is a precedent: a move may behave differently depending on its user's current type. Consider a new Spell flag independent of move typing, and reuse the existing soundMove flag. Magic and Sound users may unlock individually defined alternate or enhanced effects, including selected Z-Move effects inherited from the base move. Preserve elemental coverage types; flags do not automatically grant STAB or alter typing. Do not assume every flagged move receives a bonus. Favor technical utility over blanket damage multipliers; Boomburst already strong. Consider Magic/Ghost Curse precedence, Magic/Sound overlap, type changes, Z-Move base identity, ability interactions, AI evaluation, descriptions and testing. Specific bonuses are undecided.

## Existing terrain inventory

Engine enum BattleTerrain: NONE, GRASSY, MISTY, ELECTRIC, PSYCHIC. Four actual terrains, each supports temporary/permanent battle starting conditions. Modern effects: Grassy boosts Grass and heals grounded Pokemon, reduces Earthquake/Bulldoze/Magnitude; Electric boosts Electric and prevents sleep; Psychic boosts Psychic and blocks opposing priority against grounded targets; Misty prevents status/confusion and halves Dragon damage to grounded targets (no general Fairy boost). Ordinary duration 5 turns, Terrain Extender 8. Review Persistent/Insistent for any new terrain. Rooms and weather are distinct.

## Prospective Spell inventory (review required)

Core: Mystical Fire, Magical Leaf, Mystical Power, Curse, Hex, Magic Powder, Magic Coat, Magic Room, Trick Room, Wonder Room, Trick, Switcheroo, Imprison, Wish, Healing Wish, Lunar Dance, Heal Block, Destiny Bond, Grudge, Nightmare, Spite, Will-O-Wisp, Ominous Wind, Ancient Power, Future Sight, Doom Desire, Teleport, Ally Switch, Skill Swap, Role Play, Entrainment, Power Swap, Guard Swap, Speed Swap, Power Split, Guard Split, Topsy-Turvy, Disable, Encore, Hypnosis, Confuse Ray, Miracle Eye, Foresight, Odor Sleuth (borderline), Reflect, Light Screen, Safeguard, Lucky Chant, Crafty Shield, Mat Block (borderline), Aromatherapy, Purify, Life Dew, Lunar Blessing, Moonlight, Morning Sun, Synthesis, Recover (borderline), Strength Sap, Ingrain (borderline), Forest's Curse, Trick-or-Treat, Conversion, Conversion 2, Reflect Type, Gravity, Telekinesis, Magnet Rise, Embargo, Recycle, Instruct, After You, Quash, Follow Me, Rage Powder (borderline), Helping Hand (borderline), Heal Pulse.
Elemental/offensive candidates: Weather Ball, Terrain Pulse, Nature Power, Secret Power, Hidden Power, Tri Attack, Energy Ball, Shadow Ball, Dark Pulse, Psychic, Psyshock, Psybeam, Extrasensory, Stored Power, Power Trip (borderline), Dazzling Gleam, Moonblast, Draining Kiss, Aura Sphere, Focus Blast, Power Gem, Mystical Fire, Magical Leaf, Fire Blast, Blizzard, Thunder, Earth Power, Solar Beam, Solar Blade (borderline), Scald (borderline), Ice Beam, Thunderbolt, Flamethrower, Surf (borderline), Hydro Pump (borderline), Discharge (borderline), Eerie Spell, Spirit Shackle (borderline), Astral Barrage, Glacial Lance (borderline), Expanding Force, Psystrike, Photon Geyser, Prismatic Laser, Judgment, Multi-Attack (borderline), Revelation Dance, Relic Song, Sparkly Swirl. Prefer narrower core list first; generic elemental attacks are optional and need a reason beyond learnset coverage. Spell classification does not change move type.

## Existing Sound flags (verified engine/src/data/moves_info.h)

32 entries: Growl, Roar, Sing, Supersonic, Screech, Snore, Perish Song, Heal Bell, Uproar, Hyper Voice, Metal Sound, Grass Whistle, Bug Buzz, Chatter, Round, Echoed Voice, Relic Song, Snarl, Noble Roar, Disarming Voice, Parting Shot, Boomburst, Confide, Sparkling Aria, Clanging Scales, Clangorous Soul, Overdrive, Eerie Spell, Torch Song, Alluring Voice, Psychic Noise, Clangorous Soulblaze (Z-Move).
Prospective additional sound flags (not currently flagged): Howl, Yawn, Chilling Water (not recommended unless acoustic justification), Coaching, Helping Hand, Instruct, Encore, Taunt, Torment, Quash, Noble Roar already flagged. Prefer Howl and explicit vocal/communication moves only after checking Soundproof implications; do not automatically flag generic support moves. Sound moves can retain elemental types (Bug Buzz, Overdrive, Torch Song, Sparkling Aria, Snarl, etc.). Distinguish flag membership, move retyping and special effects as separate decisions.

## Expanded field mechanics — user design pass

### Enchanted Terrain (implemented, testing pending)
- Grounded users gain 1.1x accuracy for Magic-type or Spell-flagged moves (once), and double intrinsic secondary chances except flinch, item or independent ability triggers; no stacking with other doubling effects, cap 100%.

### Meteor Shower (registered weather, replaces Astral Terrain concept)
- Cosmic and Magic Pokémon receive a temporary 1.5x Special Defense modifier and Cosmic alone receives 1.125x HP healing (rounded down, capped at missing HP). Dual eligible types qualify once. No physical Defense boost, actual stat-stage changes, residual damage or automatic recovery.
- Five turns; Persistent extends to seven. No dedicated weather rock or automatic setter ability yet. Ordinary weather replacement, primordial weather restrictions and weather suppression apply. No grounding requirement.
- Cosmic status move Meteor Shower (5 PP) sets weather; learnset distribution deferred. Weather Ball becomes Cosmic and doubles in power. Moonlight receives a separate 1.125x recovery multiplier; Synthesis and Morning Sun retain neutral-weather recovery.
- Moonlight-derived animation; existing moon and sparkle assets, three diagonal stars, no additional scripted delays. Battle information menu describes the weather.

### Crystal and Sandstorm
- No Crystalline Terrain planned. Crystal gains both Sandstorm residual-damage immunity and the same 1.5x Sp. Def modifier as Rock. Rock/Crystal qualifies once; no double benefit.

### Sound and weather
- Sound-type damage is multiplied by 0.9 in ordinary rain, heavy rain, Sandstorm and Strong Winds, but not Acid Rain. Uses resolved move type, not soundMove flag.

### Corrosive Terrain (implemented, testing pending)
- Grounded Acid Pokemon heal 1/16 max HP each turn. Grounded Pokemon on both sides cannot gain stat stages, including Contrary-adjusted increases; existing stages remain. Airborne Pokemon are unaffected. No status immunity or healing multiplier.

### Shared implementation considerations (not approved implementation)
Use normal terrain/weather duration and replacement rules as initial defaults; consider Terrain Extender, weather rocks, Persistent, Insistent, grounding, Terrain Pulse, Nature Power, Weather Ball, AI, UI, and battle messages. Avoid changes to engine until approved. No new field setters, items, names beyond those above, or numerical values beyond user proposals are finalized.

## Spell candidate secondary-effect audit

Source: engine/src/data/moves_info.h on PatinaExpandedTypes. Modern-generation values assumed; generation-dependent entries noted. Initial Spell membership is approved in the section below; other candidates remain unapproved.

Chance-based effects: Ancient Power and Ominous Wind (10% all five combat stats +1); Tri Attack (20% random burn/paralysis/freeze); Energy Ball, Psychic, Focus Blast, Earth Power (10% target Sp. Def -1); Shadow Ball (20% target Sp. Def -1); Psybeam (10% confusion); Moonblast (30% target Sp. Atk -1, 10% in GEN_CHAMPIONS); Fire Blast and Flamethrower (10% burn); Scald (30% burn); Blizzard (10% freeze); Ice Beam (10% Frostbite, Patina-specific); Thunder and Discharge (30% paralysis); Thunderbolt (10% paralysis); Relic Song (10% sleep, plus species form mechanic). Dark Pulse (20% flinch) and Extrasensory (10% flinch) explicitly excluded from Enchanted doubling. Secret Power is context-dependent and needs separate resolver review.

Guaranteed additional effects: Mystical Fire (target Sp. Atk -1), Mystical Power (user Sp. Atk +1), Eerie Spell (last move PP reduction), Spirit Shackle (trap), Sparkly Swirl (party status cure), Draining Kiss (75% damage recovery), Prismatic Laser (recharge). No chance increase applicable.

Other damaging candidates have no random secondary effect; conditional power/type/targeting, delayed damage, charging, perfect accuracy and defense-selection are primary mechanics. Status candidates have primary effects rather than chance-based damaging-move secondary effects; accuracy is separate. Heal Pulse is the correct name (not Healing Pulse). No changes to flags or move definitions.

## Approved Spell flags and expanded move retyping

User-approved design selections; implementation deferred. Spell membership, move typing and special effects are independent. Other candidates remain undecided, not automatically rejected. Retyping alone does not add a Spell or soundMove flag.

| Move | Existing type | Add Spell flag | Approved new type |
|---|---|---|---|
| Mystical Fire | Fire | Yes | Unchanged |
| Ominous Wind | Ghost | Yes | Unchanged |
| Spirit Shackle | Ghost | Yes | Unchanged |
| Magical Leaf | Grass | Yes | Unchanged |
| Hex | Ghost | Yes | Unchanged |
| Dazzling Gleam | Fairy | Yes | Unchanged |
| Curse | Ghost | Yes | Unchanged |
| Destiny Bond | Ghost | Yes | Unchanged |
| Will-O-Wisp | Fire | Yes | Unchanged |
| Confuse Ray | Ghost | Yes | Unchanged |
| Magic Powder | Psychic | Yes | Unchanged |
| Aromatherapy | Grass | Yes | Unchanged |
| Hypnosis | Psychic | No | Unchanged |
| Forest's Curse | Grass | No | Unchanged |
| Trick | Psychic | No | Magic |
| Eerie Spell | Psychic | No | Magic |
| Magic Room | Psychic | No | Magic |
| Trick Room | Psychic | No | Magic |
| Wonder Room | Psychic | No | Magic |
| Magic Coat | Psychic | No | Magic |
| Reflect | Psychic | No | Magic |
| Light Screen | Psychic | No | Magic |
| Power Split | Psychic | No | Magic |
| Guard Split | Psychic | No | Magic |
| Wish | Normal | Not decided | Magic |
| Safeguard | Normal | Not decided | Magic |
| Lucky Chant | Normal | Not decided | Magic |
| Gravity | Psychic | No | Cosmic |
| Future Sight | Psychic | No | Cosmic |
| Doom Desire | Steel | No | Cosmic |
| Healing Wish | Psychic | Not decided | Cosmic |
| Lunar Dance | Psychic | Not decided | Cosmic |
| Lunar Blessing | Psychic | Not decided | Cosmic |
| Moonlight | Fairy | Not decided | Cosmic |
| Encore | Normal | Not decided | Sound |
| Instruct | Psychic | Not decided | Sound |
| After You | Normal | Not decided | Sound |
| Follow Me | Normal | Not decided | Sound |

Totals: 12 approved Spell flags (6 damaging, 6 status), 13 Magic retypes, 7 Cosmic retypes, 4 Sound retypes. Eerie Spell retains its existing soundMove flag. Explicitly removed Spell flags: Forest's Curse, Hypnosis, Trick. Their former Spell-specific effects are withdrawn from the active Spell plan; Trick's previously proposed trapping effect is explicitly rejected; retain ordinary held-item swapping with no Magic-user specialization. Forest's Curse grounding is no longer an active Spell specialization. No new flag approvals are inferred from retyping.

## Initial Magic-user Spell specializations

These are user-directed design rules for the approved Spell moves. Unless specified otherwise, ordinary users retain their normal effects, and Magic-user additions supplement those effects. The user's current Magic typing qualifies; unresolved cases are not implementation authorization.

| Move | Magic-user behavior | Status |
|---|---|---|
| Mystical Fire | Removes opposing screens like Brick Break, retaining the normal Sp. Atk drop. | Specified |
| Ominous Wind | Retains the original 10% self-omniboost and gains a 10% chance to lower a random target stat. | Specified; independent rolls and five combat stats recommended, pending confirmation. |
| Spirit Shackle | Retains trapping; against Fairy, Ghost, Dark, Psychic or Magic targets, resets Speed boosts and prevents further Speed raises. | Specified; whether negative Speed stages also reset, duration, and interaction with Ghost trapping immunity remain open. |
| Magical Leaf | Retains 60 BP, perfect accuracy and single-target targeting in all formats. Magic users bypass Protect and ignore positive target Sp. Def stages (negative stages still apply). | Specified; supersedes proposed spread targeting and spread penalty bypass. |
| Hex | After damage, checks whether target is unstatused and has a 20% chance to inflict a random status. Initial damage cannot benefit from status inflicted by that hit. | Specified; eligible status pool and immunity selection remain open. |
| Dazzling Gleam | No spread-damage reduction when used by Magic types. | Specified |
| Curse | Magic Curse replaces target's ability with one of Simple, Insomnia, Damp, Oblivious, Color Change, Tangled Feet, Klutz, Cursed Body or Wimp Out, each with equal probability (1/9). Supersedes earlier defensive stat-drop concept. | Specified; protected abilities, duplicate roll handling, duration, cost and Ghost/Magic precedence open. |
| Destiny Bond | Normal effect when used against an opponent. When targeting an ally, establishes reciprocal bond: if caster faints, ally heals by 50% of caster HP; if ally faints, caster heals by 50% of ally HP. Clears when either participant switches, with Destiny Bond-style clearing. | Specified concept; maximum HP basis recommended, duration/expiry, faint causes and simultaneous fainting open. |
| Will-O-Wisp | Perfect accuracy like Poison-type Toxic. If target is immune to Burn, inflict frostburn instead; fail if immune to both. | Specified; interpret frostburn as existing Patina Frostbite pending confirmation. Existing nonvolatile status rules still apply. |
| Confuse Ray | Confuses and applies Disable to target's last used move. | Specified; independent success/failure of effects remains open. |
| Magic Powder | For Magic users, bypasses Substitute and resets all target stat changes (positive and negative). Base move changes target to pure Magic instead of Psychic for every user. | Specified; existing powder immunities and whether reset requires successful type change remain open. |

| Aromatherapy | Retains normal party status cure; when used by a Magic-type Pokemon, grants the user's team status immunity for two turns. | Specified; recommend side-wide protection against new nonvolatile statuses including Patina custom statuses, with exact volatile scope, turn counting, refresh and bypass rules to be confirmed. |

### Retyped move global changes

- Magic Room: Magic-type Pokemon are immune to the room's held-item suppression, regardless of who establishes it. Non-Magic Pokemon retain ordinary Magic Room behavior. Check current typing when evaluating held-item effects. Does not imply immunity to other held-item suppression mechanics.

### Implementation review (recommendations, not additional approvals)

Use normal move-defined secondary-effect probability hooks for Ominous Wind and Hex so Enchanted Terrain/Serene Grace follow established nonstacking rules. Recommend random combat stats only (Attack, Defense, Sp. Atk, Sp. Def, Speed), excluding accuracy/evasion, as in Corroded. Consider status immunity handling without rerolling unless explicitly chosen. Dazzling Gleam bypasses the spread damage multiplier only, not other damage modifiers. Will-O-Wisp perfect accuracy does not bypass Protect or ordinary status immunity; check whether semi-invulnerable targeting should follow Poison-type Toxic precedent. Consider retaining original Ghost Curse behavior for Ghost/Magic until precedence is decided. For Destiny Bond ally healing, recommend fallen partner maximum HP as basis, one resolution then clear, no revival, no healing a fainted partner. Magical Leaf is verified single-target (TARGET_SELECTED in moves_info.h); retain targeting for all users and formats. Magic users bypass Protect and positive target Sp. Def stages, not negative stages or non-stage defensive modifiers. Protect bypass does not automatically bypass Substitute or other special protections. For Spirit Shackle, recommend clearing positive Speed stages only, preserving existing drops, and tying prevention to the caster's presence; assess separately from normal trapping immunity. Magic Curse's ability pool is uniform; recommend normal ability replacement restrictions and restoration on switching, with no reroll for an unchanged ability. These are recommendations, not finalized rules. Z-Move enhancements and detailed testing remain open.

## Next decisions

- Review additional Spell candidates and sound flag additions; current Spell and Magic/Cosmic/Sound retyping selections recorded above.
- Resolve expanded field mechanics parameters and interactions above.
- Playtest the implemented v1.1 chart and review matchup balance.
- Approve species reclassification and move retyping separately.
- Resolve remaining Spell effects, Z-Move effects, and detailed tests before engine changes.

### Focusing Lens
- Crystal status move, 10 PP, self-targeting. Default +1 Defense and Sp. Def; sun (ordinary or primal) +1 Sp. Atk and Speed; Meteor Shower +1 Sp. Def and cures the user's nonvolatile status, including Corroded. Modes replace each other; suppressed weather uses default. Cosmic Power animation reused. Learnset distribution deferred.

### Spooky Terrain (implemented, testing pending)
- Ghost status setter, 10 PP. Standard terrain duration and replacement. Grounded sleeping or Comatose Pokemon on either side lose 1/8 maximum HP per turn (minimum 1), independently of Bad Dreams, Nightmare and weather; Magic Guard prevents damage, Overcoat and Safety Goggles do not. Rest remains usable. Grounded Normal defensive type component is neutral against Ghost, including inverse battles; other type factors are preserved. No blanket Ghost damage boost or Fighting/Normal immunity bypass. Reuses Psychic Terrain visuals; Nature Power becomes Shadow Ball, Terrain Pulse becomes Ghost, Secret Power lowers Sp. Def. No dedicated seed or learnset distribution yet.

### Additional move suite and breeding policy
- Regional forms and regional-exclusive evolutions retain ancestral Egg Groups. Curated egg moves may recover stronger attacks of the lost typing; do not automatically grant every ancestral attack.
- Crystal: Diamond Edge (Air Cutter analogue), Crystal Edge (Razor Leaf analogue), Gleam (Mud-Slap analogue). Rollout is common early Crystal-family coverage; Twin Beam (unchanged Psychic typing) is midgame coverage around level 35 for suitable Crystal and Magic families.
- Acid and Acid Spray become Acid; retain existing Poison-family access. Tar Pit is an Acid Sand Tomb analogue.
- Comet Punch becomes Cosmic; preserve existing compatibility.

## Approved Generation II roster audit

Feraligatr Water/Dark (Totodile and Croconaw remain Water; Mega remains Water/Dragon); Noctowl Magic/Flying (Hoothoot unchanged); Raikou Electric/Sound; Entei Fire/Ground; Suicune Water/Cosmic. Preserve existing species stats, abilities, egg groups and all other typings. Ledian retains Bug/Flying with comprehensive punches, priority and setup. Lugia gains Cosmic coverage; Ho-Oh gains Magic and Cosmic coverage. Sunflora remains Grass pending Sumflarea. Level-up and potential teachable additions are additive; no new Torch Song or Boomburst recipients.


## Approved Generation V roster audit and Parasect revisit

Elgyem and Beheeyem become Cosmic/Psychic; Woobat and Swoobat Psychic/Sound with Flying coverage retained; Cryogonal Ice/Crystal with Levitate unchanged. No other Gen V retypes. Preserve Escavalier coverage limits, Trubbish/Garbodor Poison, existing regional forms, stats, abilities and egg groups. Expand curated coverage including Zebstrika and Klinklang Sound moves; no new Torch Song or Boomburst recipients. Preserve mono-Ice identity; Crystal is reserved for compelling crystalline designs rather than generic ice bodies.

Parasect replaces hidden Damp with Wonder Guard; Paras retains its existing abilities. Both gain Leech Seed, Spikes, Toxic Spikes and Sticky Web, not Stealth Rock. No stat changes or additional recovery expansion. Playtest Wonder Guard redirection and hazard stacking.

## Generation VI roster audit — approved implementation

Skiddo becomes Grass/Normal; Gogoat Grass/Ground. Litleo and Pyroar retain Fire/Normal; Mega Pyroar becomes Fire/Sound and inherits the base learnset, including Uproar. Amaura and Aurorus retain Rock/Ice with Crystal coverage. Existing Delphox, Noivern, Carbink, Diancie and Hoopa retypes are preserved. Dedenne gains field support while retaining Nuzzle as its core utility; Clauncher and Clawitzer receive the non-Origin Pulse Mega Launcher pool. Hyper Voice stays Normal. No stat or ability changes. No Boomburst or Torch Song for Pyroar.

## Approved Generation VII roster audit

Only Toucannon (Sound/Flying) and Nihilego (Crystal/Poison) are retyped. Pikipek and Trumbeak retain Normal/Flying. Preserve all other species typings, stats, abilities, egg groups and existing moves; Minior remains Rock/Cosmic. Toucannon gains physical Sound STAB and Uproar, Nihilego gains Crystal progression and Focusing Lens plus Twin Beam. No new Boomburst or Torch Song recipients. Cosmoem retains level 53 non-night Solgaleo / night Lunala evolution. Expanded Silvally forms remain separate systems work.

### Generation VII coverage pass
Additive Patina learnable overlay: 98 new species/move pairs, deduplicated against the existing universal and Patina pools. Preserve all typings and abilities, existing moves and evolution rules. Focus on physical Sound, Crystal, Acid, spell and doubles support suited to each species. No new Boomburst or Torch Song recipients; Pyukumuku receives no damaging move. Keep Meteor Shower for Minior rather than distributing it to non-Cosmic Ultra Beasts.
Coverage follow-up: 4 additional potential learnable pairs (Minior and Tsareena; corrected canonical keys), plus 22 new level-up entries for natural progression and access independent of TM/tutor availability.
