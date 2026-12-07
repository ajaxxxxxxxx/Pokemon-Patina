# Patina Expanded Types (Mega Patina)

Status: exploratory design only. No engine changes authorized by this document. Branch: PatinaExpandedTypes, based on main. Preserve base Patina and demo separately. Unmentioned matchups are not approved or rejected.

## Design direction

Add Magic, Cosmic, Crystal and Sound alongside the existing Acid type (23 ordinary types; Stellar remains special-case). Unlike Acid, retroactively reclassify existing species and selected moves where conceptually appropriate. Keep vanilla-versus-vanilla interactions and current Acid engine baseline unless explicitly revisited. Offense and defense are independent; asymmetric matchups are desirable. Magic is a utility and coverage specialist like Psychic/Fairy, Cosmic a primarily special Dragon-like type, Crystal an alternative to Rock, Sound a low-interaction type with acoustic move diversity.

## Working chart v0.3 (draft, not final)

Each row describes attacks by that type and attacks received. All omitted interactions are neutral; no added immunities. Existing Acid data verified in engine/src/data/types_info.h, including Fighting resistance (older acid-type.md is stale on that detail).

| Type | Deals 2x | Deals 0.5x | Receives 2x | Receives 0.5x | Immunity |
|---|---|---|---|---|---|
| Acid | Grass, Rock, Bug, Steel, Crystal | Normal, Fire, Water, Poison, Ground, Dragon, Cosmic | Water, Ground | Fighting, Poison, Grass, Bug, Rock, Steel | Acid both directions |
| Magic | Poison, Dragon, Crystal | Normal, Steel, Ground, Rock, Ghost, Dark, Psychic, Fairy, Magic | Normal, Cosmic | Ghost, Dark, Psychic, Fairy, Magic | None |
| Cosmic | Magic, Psychic, Dark | Ice, Crystal, Cosmic | Ghost, Bug, Poison, Crystal | Fire, Water, Electric, Grass, Acid, Sound, Cosmic | None |
| Crystal | Flying, Fairy, Cosmic | Ice, Rock, Steel | Grass, Fighting, Acid, Magic, Sound | Normal, Fire, Electric, Flying, Cosmic | None |
| Sound | Rock, Ice, Crystal | Steel, Ghost, Dark, Ground, Sound, Cosmic | None | Sound | None |

User-directed revisions: Magic and Acid mutually neutral; Magic and elemental attacks neutral (coverage via learnsets rather than chart); mutual Magic resistance with Ghost/Dark/Psychic/Fairy; Normal resists and beats Magic; Steel/Ground/Rock resist Magic; Magic beats Poison/Dragon/Crystal. Cosmic beats Magic/Psychic/Dark, weak to Ghost/Bug/Poison, resists five elements and Sound. Crystal attacks Fire neutrally, resists Electric. Sound neutral to incoming Psychic/Flying, resists itself. Other entries are provisional, notably Crystal vs Cosmic/Fairy/Grass, Ice resistance to Cosmic/Crystal, Cosmic self-resistance, Sound's zero weaknesses and Magic's nine offensive obstacles.

## Species reclassification candidates (not approved individually)

Magic: Braixen/Delphox, Misdreavus/Mismagius, Hatterene family, Hoopa, Alakazam, Mr. Mime, Jynx, Grimmsnarl family. Cosmic: Cleffa family, Deoxys, Staryu family, Lunatone, Solrock, Minior, Elgyem family, Jirachi, Celebi, Dialga, Palkia, Cosmog family, Necrozma, Eternatus. Consider meteor-associated evolution stones; not every stone evolution or time-displaced Pokemon automatically qualifies. Crystal: Gigalith family, Carbink, Diancie, Glimmora family, Cryogonal, Regice, Aurorus, Terapagos, Mega Sableye, Mega Steelix. Sound: Whismur family, Noibat family (Sound/Dragon), Zubat family (Poison/Sound), Woobat family, Chatot, Kricketune, Chimecho family, Jigglypuff family, Toxtricity, Meloetta, Primarina, Rillaboom, Skeledirge, Audino.

## Type-dependent move specialization

Curse is a precedent: a move may behave differently depending on its user's current type. Consider a new Spell flag independent of move typing, and reuse the existing soundMove flag. Magic and Sound users may unlock individually defined alternate or enhanced effects, including selected Z-Move effects inherited from the base move. Preserve elemental coverage types; flags do not automatically grant STAB or alter typing. Do not assume every flagged move receives a bonus. Favor technical utility over blanket damage multipliers; Boomburst already strong. Consider Magic/Ghost Curse precedence, Magic/Sound overlap, type changes, Z-Move base identity, ability interactions, AI evaluation, descriptions and testing. Specific bonuses are undecided.

## Existing terrain inventory

Engine enum BattleTerrain: NONE, GRASSY, MISTY, ELECTRIC, PSYCHIC. Four actual terrains, each supports temporary/permanent battle starting conditions. Modern effects: Grassy boosts Grass and heals grounded Pokemon, reduces Earthquake/Bulldoze/Magnitude; Electric boosts Electric and prevents sleep; Psychic boosts Psychic and blocks opposing priority against grounded targets; Misty prevents status/confusion and halves Dragon damage to grounded targets (no general Fairy boost). Ordinary duration 5 turns, Terrain Extender 8. Review Persistent/Insistent for any new terrain. Rooms and weather are distinct.

## Prospective Spell inventory (review required)

Core: Mystical Fire, Magical Leaf, Mystical Power, Curse, Hex, Magic Powder, Magic Coat, Magic Room, Trick Room, Wonder Room, Trick, Switcheroo, Imprison, Wish, Healing Wish, Lunar Dance, Heal Block, Destiny Bond, Grudge, Nightmare, Spite, Will-O-Wisp, Ominous Wind, Ancient Power, Future Sight, Doom Desire, Teleport, Ally Switch, Skill Swap, Role Play, Entrainment, Power Swap, Guard Swap, Speed Swap, Power Split, Guard Split, Topsy-Turvy, Disable, Encore, Hypnosis, Confuse Ray, Miracle Eye, Foresight, Odor Sleuth (borderline), Reflect, Light Screen, Safeguard, Lucky Chant, Crafty Shield, Mat Block (borderline), Aromatherapy, Purify, Life Dew, Lunar Blessing, Moonlight, Morning Sun, Synthesis, Recover (borderline), Strength Sap, Ingrain (borderline), Forest's Curse, Trick-or-Treat, Conversion, Conversion 2, Reflect Type, Gravity, Telekinesis, Magnet Rise, Embargo, Recycle, Instruct, After You, Quash, Follow Me, Rage Powder (borderline), Helping Hand (borderline), Healing Pulse.
Elemental/offensive candidates: Weather Ball, Terrain Pulse, Nature Power, Secret Power, Hidden Power, Tri Attack, Energy Ball, Shadow Ball, Dark Pulse, Psychic, Psyshock, Psybeam, Extrasensory, Stored Power, Power Trip (borderline), Dazzling Gleam, Moonblast, Draining Kiss, Aura Sphere, Focus Blast, Power Gem, Mystical Fire, Magical Leaf, Fire Blast, Blizzard, Thunder, Earth Power, Solar Beam, Solar Blade (borderline), Scald (borderline), Ice Beam, Thunderbolt, Flamethrower, Surf (borderline), Hydro Pump (borderline), Discharge (borderline), Eerie Spell, Spirit Shackle (borderline), Astral Barrage, Glacial Lance (borderline), Expanding Force, Psystrike, Photon Geyser, Prismatic Laser, Judgment, Multi-Attack (borderline), Revelation Dance, Relic Song, Sparkly Swirl. Prefer narrower core list first; generic elemental attacks are optional and need a reason beyond learnset coverage. Spell classification does not change move type.

## Existing Sound flags (verified engine/src/data/moves_info.h)

32 entries: Growl, Roar, Sing, Supersonic, Screech, Snore, Perish Song, Heal Bell, Uproar, Hyper Voice, Metal Sound, Grass Whistle, Bug Buzz, Chatter, Round, Echoed Voice, Relic Song, Snarl, Noble Roar, Disarming Voice, Parting Shot, Boomburst, Confide, Sparkling Aria, Clanging Scales, Clangorous Soul, Overdrive, Eerie Spell, Torch Song, Alluring Voice, Psychic Noise, Clangorous Soulblaze (Z-Move).
Prospective additional sound flags (not currently flagged): Howl, Yawn, Chilling Water (not recommended unless acoustic justification), Coaching, Helping Hand, Instruct, Encore, Taunt, Torment, Quash, Noble Roar already flagged. Prefer Howl and explicit vocal/communication moves only after checking Soundproof implications; do not automatically flag generic support moves. Sound moves can retain elemental types (Bug Buzz, Overdrive, Torch Song, Sparkling Aria, Snarl, etc.). Distinguish flag membership, move retyping and special effects as separate decisions.

## Next decisions

- Approve/refine spell inventory and sound flag additions.
- Decide terrain additions, if any.
- Resolve remaining matchups and produce a single validated 23x23 matrix, explicit neutral entries and matchup counts.
- Approve species reclassification and move retyping separately.
- Define individual enhanced move/Z-Move effects and tests before engine changes.
