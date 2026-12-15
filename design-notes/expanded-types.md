# Patina Expanded Types (Mega Patina)

Status: engine baseline 4d8351f passed the full regression suite. Implemented mechanics and pending design proposals are distinguished below. Branch: PatinaExpandedTypes, based on main. Preserve base Patina and demo separately. Unlisted matchups involving expanded types are neutral in the implemented chart.

## Design direction

Add Magic, Cosmic, Crystal and Sound alongside the existing Acid type (23 ordinary types; Stellar remains special-case). Unlike Acid, retroactively reclassify existing species and selected moves where conceptually appropriate. Keep vanilla-versus-vanilla interactions and current Acid engine baseline unless explicitly revisited. Offense and defense are independent; asymmetric matchups are desirable. Magic is a utility and coverage specialist like Psychic/Fairy, Cosmic a primarily special Dragon-like type, Crystal an alternative to Rock, Sound a low-interaction type with acoustic move diversity.

## Implemented chart v1.2 (Sound rebalance)

The engine implements the following chart in `engine/src/data/types_info.h`. All omitted relationships are neutral. Vanilla-versus-vanilla relationships and special-case types remain unchanged. This supersedes v0.3 and all earlier matchup proposals, but not unrelated field, move or species design work.

| Type | Deals 2x | Deals 0.5x | Deals 0x | Receives 2x | Receives 0.5x | Receives 0x |
|---|---|---|---|---|---|---|
| Acid | Grass, Bug, Rock, Steel | Normal, Water, Ground, Dragon, Ghost, Cosmic, Poison | Acid | Water, Ground | Rock, Steel, Poison, Fighting | Acid |
| Sound | Crystal, Ice, Rock, Psychic | Sound, Cosmic, Flying, Dragon, Dark, Poison, Bug | Ghost | Fairy, Flying | Fighting, Sound | None |
| Crystal | Magic, Dark, Ghost, Psychic | Fire, Water, Grass, Steel | None | Magic, Dark, Ghost, Psychic, Sound | Fire, Flying, Bug, Ice, Normal | Poison |
| Cosmic | Cosmic, Dragon | Normal, Steel | None | Cosmic, Bug, Poison | Normal, Fire, Electric, Ice, Sound, Acid | None |
| Magic | Crystal, Dragon | Normal, Psychic, Ghost, Dark, Fairy, Steel | None | Crystal | Normal, Psychic, Ghost, Dark, Fairy | None |

Magic and Poison are neutral in both directions. Magic Hidden Power triggers Anticipation against Dragon or Crystal, not Poison. Sound and Ground are mutually neutral. Ghost attacks Sound neutrally; Sound attacks Ghost for zero damage. Fairy and Flying attacks are super effective against Sound. Acid and Fire, Acid and Fairy, Crystal and Electric, and Fighting attacking Cosmic are neutral in the relevant revised directions.

Historical v1.1 modern-generation 23x23 matrix totals: 74 super effective, 105 resisted, 11 immune, 339 neutral (529 cells). Engine commit: 89743ec346db9f9cc9057c135275c94cfb17f15f.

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

Curse is a precedent: a move may behave differently depending on its user's current type. The implemented Spell flag is independent of move typing, as is the existing soundMove flag. Magic and Sound users may unlock individually defined alternate or enhanced effects, including selected Z-Move effects inherited from the base move. Preserve elemental coverage types; flags do not automatically grant STAB or alter typing. Do not assume every flagged move receives a bonus. Favor technical utility over blanket damage multipliers; Boomburst already strong. Consider Magic/Ghost Curse precedence, Magic/Sound overlap, type changes, Z-Move base identity, ability interactions, AI evaluation, descriptions and testing. Implemented specializations and pending proposals are distinguished below.

## Existing terrain inventory

The four original terrains (Grassy, Misty, Electric, Psychic), alongside the implemented Enchanted, Corrosive and Spooky terrains, each supports temporary/permanent battle starting conditions. Modern effects: Grassy boosts Grass and heals grounded Pokemon, reduces Earthquake/Bulldoze/Magnitude; Electric boosts Electric and prevents sleep; Psychic boosts Psychic and blocks opposing priority against grounded targets; Misty prevents status/confusion and halves Dragon damage to grounded targets (no general Fairy boost). Ordinary duration 5 turns, Terrain Extender 8. Review Persistent/Insistent for any new terrain. Rooms and weather are distinct.

## Implemented Spell membership

21 flagged moves: Confuse Ray, Curse, Will-O-Wisp, Aromatherapy, Magical Leaf, Ominous Wind, Hex, Mystical Fire, Dazzling Gleam, Spirit Shackle, Magic Powder, Sparkle, Sorcery, Arcane Blast, Spellstorm, Wand Strike, Hex Strike, Charm Strike, Arcane Impact, Quick Spell, Incantation.

Destiny Bond, Sing and Heal Bell are not Spell-flagged in this baseline. Forest's Curse, Hypnosis and Trick remain unflagged. Additional flags require a separate decision.

## Implemented Sound flags

37 entries explicitly flagged TRUE in moves_info.h: Growl, Roar, Sing, Supersonic, Screech, Snore, Perish Song, Heal Bell, Uproar, Hyper Voice, Metal Sound, Grass Whistle, Bug Buzz, Chatter, Round, Echoed Voice, Relic Song, Snarl, Noble Roar, Disarming Voice, Parting Shot, Boomburst, Confide, Sparkling Aria, Clanging Scales, Clangorous Soul, Overdrive, Eerie Spell, Torch Song, Alluring Voice, Psychic Noise, Clangorous Soulblaze, Ear Splitter, Power Chord, Sonic Wave, Sonic Cutter, Shout. Generation-conditional flags, if any, remain governed by the source.

Sound typing alone does not imply Soundproof interaction; the flag controls that behavior. Hyper Voice remains Normal. Encore is Normal and unflagged.

## Expanded field mechanics — user design pass

### Enchanted Terrain (implemented)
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

### Corrosive Terrain (implemented)
- Grounded Acid Pokemon heal 1/16 max HP each turn. Grounded Pokemon on both sides cannot gain stat stages, including Contrary-adjusted increases; existing stages remain. Airborne Pokemon are unaffected. No status immunity or healing multiplier.

### Shared implementation considerations (not approved implementation)
Use normal terrain/weather duration and replacement rules as initial defaults; consider Terrain Extender, weather rocks, Persistent, Insistent, grounding, Terrain Pulse, Nature Power, Weather Ball, AI, UI, and battle messages. Avoid changes to engine until approved. No new field setters, items, names beyond those above, or numerical values beyond user proposals are finalized.

## Implemented move retyping and Spell flags

Current engine selections at the passing baseline. Spell membership, move typing and special effects are independent. Other candidates remain undecided, not automatically rejected. Retyping alone does not add a Spell or soundMove flag.

| Move | Existing type | Add Spell flag | Approved new type |
|---|---|---|---|
| Mystical Fire | Fire | Yes | Unchanged |
| Ominous Wind | Ghost | Yes | Unchanged |
| Spirit Shackle | Ghost | Yes | Unchanged |
| Magical Leaf | Grass | Yes | Unchanged |
| Hex | Ghost | Yes | Unchanged |
| Dazzling Gleam | Fairy | Yes | Unchanged |
| Curse | Ghost | Yes | Unchanged |
| Destiny Bond | Ghost | No | Unchanged |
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
| Wish | Normal | No | Magic |
| Safeguard | Normal | No | Magic |
| Lucky Chant | Normal | No | Magic |
| Gravity | Psychic | No | Cosmic |
| Future Sight | Psychic | No | Cosmic |
| Doom Desire | Steel | No | Cosmic |
| Healing Wish | Psychic | No | Cosmic |
| Lunar Dance | Psychic | No | Cosmic |
| Lunar Blessing | Psychic | No | Cosmic |
| Moonlight | Fairy | No | Cosmic |
| Encore | Normal | No | Unchanged |
| Instruct | Psychic | No | Sound |
| After You | Normal | No | Sound |
| Follow Me | Normal | No | Sound |

The table records the original move selections as implemented; additional custom Spell moves are listed above. Encore was reverted to Normal during regression cleanup. Trick retains ordinary held-item swapping and no Magic-user specialization.

## Magic-user Spell specializations and pending proposals

These are user-directed design rules for the approved Spell moves. Unless specified otherwise, ordinary users retain their normal effects, and Magic-user additions supplement those effects. The user's current Magic typing qualifies; unresolved cases are not implementation authorization.

| Move | Magic-user behavior | Status |
|---|---|---|
| Mystical Fire | Removes opposing screens like Brick Break, retaining the normal Sp. Atk drop. | Specified |
| Ominous Wind | Retains the original 10% self-omniboost and gains a 10% chance to lower a random target stat. | Specified; independent rolls and five combat stats recommended, pending confirmation. |
| Spirit Shackle | Retains trapping; against Fairy, Ghost, Dark, Psychic or Magic targets, resets Speed boosts and prevents further Speed raises. | Specified; whether negative Speed stages also reset, duration, and interaction with Ghost trapping immunity remain open. |
| Magical Leaf | Retains 60 BP, perfect accuracy and single-target targeting in all formats. Magic users bypass Protect and ignore positive target Sp. Def stages (negative stages still apply). | Specified; supersedes proposed spread targeting and spread penalty bypass. |
| Hex | After damage, checks whether target is unstatused and has a 20% chance to inflict a random status. Initial damage cannot benefit from status inflicted by that hit. | Specified; eligible status pool and immunity selection remain open. |
| Dazzling Gleam | No spread-damage reduction when used by Magic types. | Specified |
| Curse | Magic Curse replaces target's ability with one of Simple, Insomnia, Damp, Oblivious, Color Change, Tangled Feet, Klutz, Cursed Body or Wimp Out, each with equal probability (1/9). Supersedes earlier defensive stat-drop concept. | Specified; protected abilities, duplicate roll handling, duration, cost and Ghost Curse takes precedence for Ghost/Magic users (regression tested). |
| Destiny Bond (pending proposal, not Spell-flagged) | Normal effect when used against an opponent. When targeting an ally, establishes reciprocal bond: if caster faints, ally heals by 50% of caster HP; if ally faints, caster heals by 50% of ally HP. Clears when either participant switches, with Destiny Bond-style clearing. | Specified concept; maximum HP basis recommended, duration/expiry, faint causes and simultaneous fainting open. |
| Will-O-Wisp | Perfect accuracy like Poison-type Toxic. If target is immune to Burn, inflict frostburn instead; fail if immune to both. | Specified; interpret frostburn as existing Patina Frostbite pending confirmation. Existing nonvolatile status rules still apply. |
| Confuse Ray | Confuses and applies Disable to target's last used move. | Specified; independent success/failure of effects remains open. |
| Magic Powder | For Magic users, bypasses Substitute and resets all target stat changes (positive and negative). The implemented base move changes target to pure Psychic for every user. | Specified; existing powder immunities and whether reset requires successful type change remain open. |

| Aromatherapy | Retains normal party status cure; when used by a Magic-type Pokemon, grants the user's team status immunity for two turns. | Specified; recommend side-wide protection against new nonvolatile statuses including Patina custom statuses, with exact volatile scope, turn counting, refresh and bypass rules to be confirmed. |

### Retyped move global changes

- Magic Room: Magic-type Pokemon are immune to the room's held-item suppression, regardless of who establishes it. Non-Magic Pokemon retain ordinary Magic Room behavior. Check current typing when evaluating held-item effects. Does not imply immunity to other held-item suppression mechanics.

### Implementation review (recommendations, not additional approvals)

Use normal move-defined secondary-effect probability hooks for Ominous Wind and Hex so Enchanted Terrain/Serene Grace follow established nonstacking rules. Recommend random combat stats only (Attack, Defense, Sp. Atk, Sp. Def, Speed), excluding accuracy/evasion, as in Corroded. Consider status immunity handling without rerolling unless explicitly chosen. Dazzling Gleam bypasses the spread damage multiplier only, not other damage modifiers. Will-O-Wisp perfect accuracy does not bypass Protect or ordinary status immunity; check whether semi-invulnerable targeting should follow Poison-type Toxic precedent. Ghost/Magic uses original Ghost Curse behavior. For Destiny Bond ally healing, recommend fallen partner maximum HP as basis, one resolution then clear, no revival, no healing a fainted partner. Magical Leaf is verified single-target (TARGET_SELECTED in moves_info.h); retain targeting for all users and formats. Magic users bypass Protect and positive target Sp. Def stages, not negative stages or non-stage defensive modifiers. Protect bypass does not automatically bypass Substitute or other special protections. For Spirit Shackle, recommend clearing positive Speed stages only, preserving existing drops, and tying prevention to the caster's presence; assess separately from normal trapping immunity. Magic Curse's ability pool is uniform; recommend normal ability replacement restrictions and restoration on switching, with no reroll for an unchanged ability. These are recommendations, not finalized rules. Unimplemented enhancements remain proposals, not current behavior.

## Regression-tested engine rules

- Hidden Power has Cosmic base typing but resolves its actual type from IVs across the expanded type pool. Anticipation and AI evaluation use the resolved type.
- Magic-exclusive secondary effects use the shared battle-engine eligibility helper in AI evaluation. Sheer Force applies to eligible native secondary effects, not spell-only bonuses; native effects are suppressed while Magic Mystical Fire retains screen breaking.
- AI stat-loss switching evaluates relevant effective attacking categories: severe relevant losses can justify switching to an unfavorable matchup; unaffected effective mixed coverage can justify staying.
- The full regression baseline has 5,540 passes, zero unexpected or known failures, nine expected failures and 390 TODO cases. Sleep Clause and excluded legacy/Champions cases are not active coverage. Eight deferred upstream cases (Neutralizing Gas, AI, Cud Chew, Mirror Armor, Embargo) are disabled, not fixed.

## Next decisions

- Review additional Spell candidates and sound flag additions; current Spell and Magic/Cosmic/Sound retyping selections recorded above.
- Resolve expanded field mechanics parameters and interactions above.
- Playtest the implemented v1.1 chart and review matchup balance.
- Approve species reclassification and move retyping separately.
- Review unimplemented Spell and Z-Move proposals separately.

### Focusing Lens
- Crystal status move, 10 PP, self-targeting. Default +1 Defense and Sp. Def; sun (ordinary or primal) +1 Sp. Atk and Speed; Meteor Shower +1 Sp. Def and cures the user's nonvolatile status, including Corroded. Modes replace each other; suppressed weather uses default. Cosmic Power animation reused. AI handles Simple/Contrary, terrain blocking stat boosts and the +4 cutoff; predicts weather only from faster allied weather moves in doubles, not opponent weather or singles predictions. Learnset distribution remains separate.

### Spooky Terrain (implemented)
- Ghost status setter, 10 PP. Standard terrain duration and replacement. Grounded sleeping or Comatose Pokemon on either side lose 1/8 maximum HP per turn (minimum 1), independently of Bad Dreams, Nightmare and weather; Magic Guard prevents damage, Overcoat and Safety Goggles do not. Rest remains usable. Grounded Normal defensive type component is neutral against Ghost, including inverse battles; other type factors are preserved. No blanket Ghost damage boost or Fighting/Normal immunity bypass. Reuses Psychic Terrain visuals; Nature Power becomes Shadow Ball, Terrain Pulse becomes Ghost, Secret Power lowers Sp. Def. No dedicated seed or learnset distribution yet.

### Additional move suite and breeding policy
- Regional offspring inherit the mother's regional form, or the non-Ditto parent's form when breeding with Ditto, including ordinary and Paldean Tauros and Shellos forms. Regional forms and regional-exclusive evolutions retain ancestral Egg Groups. Curated egg moves may recover stronger attacks of the lost typing; do not automatically grant every ancestral attack.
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
