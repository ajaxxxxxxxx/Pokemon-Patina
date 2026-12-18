# Patina Expanded Types

## Design direction

Add Magic, Cosmic, Crystal and Sound alongside the existing Acid type (23 types). Unlike Acid, retroactively reclassify existing species and selected moves where conceptually appropriate. Keep vanilla-versus-vanilla interactions and current Acid engine baseline unless explicitly revisited. Offense and defense are independent; asymmetric matchups are desirable. Magic is a utility and coverage specialist like Psychic/Fairy, Cosmic a primarily special Dragon-like type, Crystal an alternative to Rock, Sound a low-interaction type with acoustic move diversity.

## Implemented chart v1.2 (Sound rebalance)

The engine implements the following chart in `engine/src/data/types_info.h`. All omitted relationships are neutral. Vanilla-versus-vanilla relationships and special-case types remain unchanged. This supersedes v0.3 and all earlier matchup proposals, but not unrelated field, move or species design work.

| Type | Deals 2x | Deals 0.5x | Deals 0x | Receives 2x | Receives 0.5x | Receives 0x |
|---|---|---|---|---|---|---|
| Acid | Grass, Bug, Rock, Steel | Normal, Water, Ground, Dragon, Ghost, Cosmic, Poison | Acid | Water, Ground | Rock, Steel, Poison, Fighting | Acid |
| Sound | Crystal, Ice, Rock, Psychic | Sound, Cosmic, Flying, Dragon, Dark, Poison, Bug | Ghost | Fairy, Flying | Fighting, Sound | None |
| Crystal | Magic, Dark, Ghost, Psychic | Fire, Water, Grass, Steel | None | Magic, Dark, Ghost, Psychic, Sound | Fire, Flying, Bug, Ice, Normal | Poison |
| Cosmic | Cosmic, Dragon | Normal, Steel | None | Cosmic, Bug, Poison | Normal, Fire, Electric, Ice, Sound, Acid | None |
| Magic | Crystal, Dragon | Normal, Psychic, Ghost, Dark, Fairy, Steel | None | Crystal | Normal, Psychic, Ghost, Dark, Fairy | None |

### Conceptual identities

- Acid: natural corrosive forces, industrial pollution, erosion and decay.
- Sound: instructive, destructive, beneficial and harmful noise, including communication and structure-shattering vibration.
- Crystal: gems and naturally ordered crystalline structures, distinct from sedimentary Rock and industrial Steel.
- Cosmic: space, other dimensions, other times and guardians of natural law.
- Magic: supernatural forces not adequately represented by Fairy, Ghost, Dark or Psychic.

These identities do not prescribe offensive or defensive roles. Species, move and field-mechanic changes require separate approval.

## Type-dependent move specialization

Curse is a precedent: a move may behave differently depending on its user's current type. The implemented Spell flag is independent of move typing, as is the existing soundMove flag. Magic and Sound users may unlock individually defined alternate or enhanced effects, including selected Z-Move effects inherited from the base move. Preserve elemental coverage types; flags do not automatically grant STAB or alter typing. Do not assume every flagged move receives a bonus. Mega Zirceon's Spell Prism grants only the existing Magic-user bonuses on Spell-flagged moves, respecting ability suppression and Ghost-first Curse precedence; it is not Magic typing or STAB and does not qualify for type-dependent field or held-item effects. Favor technical utility over blanket damage multipliers; Boomburst already strong. Consider Magic/Ghost Curse precedence, Magic/Sound overlap, type changes, Z-Move base identity, ability interactions, AI evaluation, descriptions and testing. Implemented specializations and pending proposals are distinguished below.

## Existing terrain inventory

The four original terrains (Grassy, Misty, Electric, Psychic), alongside the implemented Enchanted, Corrosive and Spooky terrains, each supports temporary/permanent battle starting conditions. Modern effects: Grassy boosts Grass and heals grounded Pokemon, reduces Earthquake/Bulldoze/Magnitude; Electric boosts Electric and prevents sleep; Psychic boosts Psychic and blocks opposing priority against grounded targets; Misty prevents status/confusion and halves Dragon damage to grounded targets (no general Fairy boost). Ordinary duration 5 turns, Terrain Extender 8. Review Persistent/Insistent for any new terrain. Rooms and weather are distinct.

## Implemented Spell membership

22 flagged moves: Confuse Ray, Curse, Will-O-Wisp, Aromatherapy, Magical Leaf, Ominous Wind, Hex, Mystical Fire, Dazzling Gleam, Spirit Shackle, Magic Powder, Sparkle, Sorcery, Arcane Blast, Spellstorm, Wand Strike, Hex Strike, Charm Strike, Arcane Impact, Quick Spell, Incantation, Prismatic Burst.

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
- Sound-type damage is multiplied by 0.9 in ordinary rain, heavy rain, Sandstorm and Strong Winds, but not Acid Rain. Uses move type, not soundMove flag.

### Corrosive Terrain
- Grounded Acid Pokemon heal 1/16 max HP each turn. Grounded Pokemon on both sides cannot gain stat stages, including Contrary-adjusted increases; existing stages remain. Airborne Pokemon are unaffected.

### Retyped move global changes

- Magic Room: Magic-type Pokemon are immune to the room's held-item suppression, regardless of who establishes it. Non-Magic Pokemon retain ordinary Magic Room behavior. Check current typing when evaluating held-item effects. Does not imply immunity to other held-item suppression mechanics.

### Focusing Lens
- Crystal status move, 10 PP, self-targeting. Default +1 Defense and Sp. Def; sun (ordinary or primal) +1 Sp. Atk and Speed; Meteor Shower +1 Sp. Def and cures the user's nonvolatile status.

### Spooky Terrain (implemented)
- Ghost status setter, 10 PP. Standard terrain duration and replacement. Grounded sleeping or Comatose Pokemon on either side lose 1/8 maximum HP per turn (minimum 1), independently of Bad Dreams, Nightmare and weather; Magic Guard prevents damage, Overcoat and Safety Goggles do not. Rest remains usable. Grounded Normal defensive type component is neutral against Ghost, including inverse battles; other type factors are preserved. No blanket Ghost damage boost or Fighting/Normal immunity bypass. Reuses Psychic Terrain visuals; Nature Power becomes Shadow Ball, Terrain Pulse becomes Ghost, Secret Power lowers Sp. Def. No dedicated seed or learnset distribution yet.

### Additional move suite and breeding policy
- Regional offspring inherit the mother's regional form, or the non-Ditto parent's form when breeding with Ditto, including ordinary and Paldean Tauros and Shellos forms. Regional forms and regional-exclusive evolutions retain ancestral Egg Groups. Curated egg moves may recover stronger attacks of the lost typing; do not automatically grant every ancestral attack.
- Crystal: Diamond Edge (Air Cutter analogue), Crystal Edge (Razor Leaf analogue), Gleam (Mud-Slap analogue). Rollout is common early Crystal-family coverage; Twin Beam (unchanged Psychic typing) is midgame coverage around level 35 for suitable Crystal and Magic families.
- Acid and Acid Spray become Acid; retain existing Poison-family access. Tar Pit is an Acid Sand Tomb analogue.
- Comet Punch becomes Cosmic; preserve existing compatibility.

## Approved Generation II roster audit

Feraligatr Water/Dark (Totodile and Croconaw remain Water; Mega remains Water/Dragon); Noctowl Magic/Flying (Hoothoot unchanged); Raikou Electric/Sound; Entei Fire/Ground; Suicune Water/Cosmic. Preserve existing species stats, abilities, egg groups and all other typings. Ledian retains Bug/Flying with comprehensive punches, priority and setup. Lugia gains Cosmic coverage; Ho-Oh gains Magic and Cosmic coverage.

## Approved Generation V roster audit and Parasect revisit

Elgyem and Beheeyem become Cosmic/Psychic; Woobat and Swoobat Psychic/Sound with Flying coverage retained; Cryogonal Ice/Crystal with Levitate unchanged. No other Gen V retypes. Zebstrika and Klinklang Sound moves Preserve mono-Ice identity; Crystal is reserved for compelling crystalline designs rather than generic ice bodies.

Parasect replaces hidden Damp with Wonder Guard; Paras retains its existing abilities. Both gain Leech Seed, Spikes, Toxic Spikes and Sticky Web, not Stealth Rock. No stat changes or additional recovery expansion.

## Generation VI roster audit — approved implementation

Skiddo becomes Grass/Normal; Gogoat Grass/Ground. Litleo and Pyroar retain Fire/Normal; Mega Pyroar becomes Fire/Sound. Amaura and Aurorus retain Rock/Ice with Crystal coverage. Delphox becomes Fire/Magic, Noivern becomes Sound/Dragon, Carbink becomes Crystal/Fairy, Diancie becomes Crystal/Fairy, and Hoopa's forms have become Cosmic/X. Dedenne gains field support while retaining Nuzzle as its core utility; Clauncher and Clawitzer receive a better move pool to use their ability.

## Approved Generation VII roster audit

Toucannon (Sound/Flying) and Nihilego (Crystal/Poison), and Minior (Rock/Cosmic) are retyped. Toucannon gains physical Sound STAB and Uproar, Nihilego gains Crystal progression and Focusing Lens plus Twin Beam.