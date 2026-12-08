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

### Enchanted Terrain (proposed)
- Grounded Magic-type Pokemon gain 10% accuracy. Consider extending all type-specific benefits to Crystal Pokemon; Magic/Crystal must qualify only once.
- Double chance-based secondary effects intrinsic to moves only (e.g. burns, paralysis, frostbite/freeze, stat changes, confusion). Exclude flinch entirely and exclude King's Rock/Razor Fang item effects and independent ability triggers such as Static, Flame Body, Poison Touch and Corrosive Touch. Do not stack with other secondary-chance doubling systems (Serene Grace, Precision Sting, etc.); apply at most one 2x multiplier, capped at 100%. Scope of eligible grounded users (all vs Magic/Crystal only) remains open. Accuracy multiplier versus percentage-point addition remains to be confirmed.
- Optional: Magic attacks treat the Normal defensive type as neutral rather than resistant while the Normal target is grounded. Preserve other type factors and Normal's neutral offensive matchup against Magic. No blanket Magic damage boost proposed.
- Grounding required; no duplicate benefits for dual eligible types.

### Meteor Shower (proposed weather, replaces Astral Terrain concept)
- Cosmic Pokemon receive +1 stage-equivalent Defense and Special Defense while active. Recommended implementation is a temporary 1.5x modifier to each defense, not actual stat-stage changes, to prevent reentry/reapplication stacking and remove benefits immediately when weather ends. Exact interaction with critical hits, Unaware and other modifiers remains open.
- No residual damage or offensive bonus proposed. Serves as endurance weather and an ordinary weather replacement/disruption tool. Respect existing primordial-weather restrictions and weather suppression. No grounding requirement.

### Crystal and Sandstorm
- No Crystalline Terrain planned. Crystal gains both Sandstorm residual-damage immunity and the same 1.5x Sp. Def modifier as Rock. Rock/Crystal qualifies once; no double benefit.

### Sound and weather
- No Resonant Terrain planned. Sandstorm, heavy rain (primordial), and strong winds should reduce damage from Sound-type attacks, not all moves carrying the soundMove flag. Reduction magnitude remains TBD (suggest 25% for initial testing). Ordinary rain is not included in this proposal. Resolve final move type before checking modifier; test weather suppression and whether any other weather merits inclusion.

### Corrosive Terrain (proposed)
- Grounded Acid Pokemon cannot acquire new nonvolatile status conditions; existing statuses are not cured or suppressed. Clarify volatile confusion and other volatile effects separately. Non-Acid Pokemon receive no special punishment or benefit.
- Grounded Acid Pokemon receive 1.25x healing from Leftovers, healing berries, Wish and comparable healing moves/items. Check recipient eligibility at heal resolution, including delayed Wish. Exact source whitelist remains open (Toxic Beaker, draining, passive recovery, etc.). Do not increase HP costs or revival effects. Rest fails for protected grounded Acid Pokemon because new sleep is prevented; do not grant free full healing.
- Defensive home turf rather than offensive damage terrain. May coexist with Acid Rain under ordinary weather/terrain rules.

### Shared implementation considerations (not approved implementation)
Use normal terrain/weather duration and replacement rules as initial defaults; consider Terrain Extender, weather rocks, Persistent, Insistent, grounding, Terrain Pulse, Nature Power, Weather Ball, AI, UI, and battle messages. Avoid changes to engine until approved. No new field setters, items, names beyond those above, or numerical values beyond user proposals are finalized.

## Spell candidate secondary-effect audit

Source: engine/src/data/moves_info.h on PatinaExpandedTypes. Modern-generation values assumed; generation-dependent entries noted. Initial Spell membership is approved in the section below; other candidates remain unapproved.

Chance-based effects: Ancient Power and Ominous Wind (10% all five combat stats +1); Tri Attack (20% random burn/paralysis/freeze); Energy Ball, Psychic, Focus Blast, Earth Power (10% target Sp. Def -1); Shadow Ball (20% target Sp. Def -1); Psybeam (10% confusion); Moonblast (30% target Sp. Atk -1, 10% in GEN_CHAMPIONS); Fire Blast and Flamethrower (10% burn); Scald (30% burn); Blizzard (10% freeze); Ice Beam (10% Frostbite, Patina-specific); Thunder and Discharge (30% paralysis); Thunderbolt (10% paralysis); Relic Song (10% sleep, plus species form mechanic). Dark Pulse (20% flinch) and Extrasensory (10% flinch) explicitly excluded from Enchanted doubling. Secret Power is context-dependent and needs separate resolver review.

Guaranteed additional effects: Mystical Fire (target Sp. Atk -1), Mystical Power (user Sp. Atk +1), Eerie Spell (last move PP reduction), Spirit Shackle (trap), Sparkly Swirl (party status cure), Draining Kiss (75% damage recovery), Prismatic Laser (recharge). No chance increase applicable.

Other damaging candidates have no random secondary effect; conditional power/type/targeting, delayed damage, charging, perfect accuracy and defense-selection are primary mechanics. Status candidates have primary effects rather than chance-based damaging-move secondary effects; accuracy is separate. Heal Pulse is the correct name (not Healing Pulse). No changes to flags or move definitions.

## Approved initial Spell flags and Magic move retyping

User-approved design selections; implementation deferred. The Spell flag and Magic typing are independent. Only Trick appears in both lists. Other candidates remain undecided, not automatically rejected.

| Move | Existing type | Add Spell flag | Retype to Magic |
|---|---|---|---|
| Mystical Fire | Fire | Yes | No |
| Ominous Wind | Ghost | Yes | No |
| Spirit Shackle | Ghost | Yes | No |
| Magical Leaf | Grass | Yes | No |
| Hex | Ghost | Yes | No |
| Dazzling Gleam | Fairy | Yes | No |
| Curse | Ghost | Yes | No |
| Destiny Bond | Ghost | Yes | No |
| Will-O-Wisp | Fire | Yes | No |
| Confuse Ray | Ghost | Yes | No |
| Hypnosis | Psychic | Yes | No |
| Magic Powder | Psychic | Yes | No |
| Forest's Curse | Grass | Yes | No |
| Trick | Psychic | Yes | Yes |
| Eerie Spell | Psychic | No | Yes |
| Magic Room | Psychic | No | Yes |
| Trick Room | Psychic | No | Yes |
| Wonder Room | Psychic | No | Yes |
| Magic Coat | Psychic | No | Yes |
| Reflect | Psychic | No | Yes |
| Light Screen | Psychic | No | Yes |
| Power Split | Psychic | No | Yes |
| Guard Split | Psychic | No | Yes |

Totals: 14 Spell flags (6 damaging, 8 status); 10 Magic retypes (1 damaging, 9 status); 23 distinct moves. Eerie Spell retains its existing soundMove flag. No changes to effects, accuracy, power, PP, targeting, learnsets, Z-Move behavior, or the effect of Magic Powder are approved by this classification alone. Initial Magic-user specialization effects are recorded below.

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
| Hypnosis | No additional effect. | Specified |
| Magic Powder | For Magic users, bypasses Substitute and resets all target stat changes (positive and negative). Base move changes target to pure Magic instead of Psychic for every user. | Specified; existing powder immunities and whether reset requires successful type change remain open. |
| Forest's Curse | Also grounds target. | Specified; duration and interaction with airborne effects open. |
| Trick | Swaps items and traps target for at most three turns, ending early if caster leaves battle. | Specified; successful swap requirement, turn counting, refresh and normal trapping exceptions open. |

### Retyped move global changes

- Magic Room: Magic-type Pokemon are immune to the room's held-item suppression, regardless of who establishes it. Non-Magic Pokemon retain ordinary Magic Room behavior. Check current typing when evaluating held-item effects. Does not imply immunity to other held-item suppression mechanics.

### Implementation review (recommendations, not additional approvals)

Use normal move-defined secondary-effect probability hooks for Ominous Wind and Hex so Enchanted Terrain/Serene Grace follow established nonstacking rules. Recommend random combat stats only (Attack, Defense, Sp. Atk, Sp. Def, Speed), excluding accuracy/evasion, as in Corroded. Consider status immunity handling without rerolling unless explicitly chosen. Dazzling Gleam bypasses the spread damage multiplier only, not other damage modifiers. Will-O-Wisp perfect accuracy does not bypass Protect or ordinary status immunity; check whether semi-invulnerable targeting should follow Poison-type Toxic precedent. Consider retaining original Ghost Curse behavior for Ghost/Magic until precedence is decided. For Destiny Bond ally healing, recommend fallen partner maximum HP as basis, one resolution then clear, no revival, no healing a fainted partner. For Trick, recommend normal trapping exceptions (Ghost, Shed Shell and permitted pivot moves) and require successful item swap; duration capped at three turns and ends early when caster leaves. Recommend not refreshing an existing trap, to avoid indefinite lock loops. Magical Leaf is verified single-target (TARGET_SELECTED in moves_info.h); retain targeting for all users and formats. Magic users bypass Protect and positive target Sp. Def stages, not negative stages or non-stage defensive modifiers. Protect bypass does not automatically bypass Substitute or other special protections. For Spirit Shackle, recommend clearing positive Speed stages only, preserving existing drops, and tying prevention to the caster's presence; assess separately from normal trapping immunity. Magic Curse's ability pool is uniform; recommend normal ability replacement restrictions and restoration on switching, with no reroll for an unchanged ability. These are recommendations, not finalized rules. Z-Move enhancements and detailed testing remain open.

## Next decisions

- Review additional Spell candidates and sound flag additions; initial Spell and Magic retyping selections recorded above.
- Resolve expanded field mechanics parameters and interactions above.
- Playtest the implemented v1.1 chart and review matchup balance.
- Approve species reclassification and move retyping separately.
- Resolve remaining Spell effects, Z-Move effects, and detailed tests before engine changes.
