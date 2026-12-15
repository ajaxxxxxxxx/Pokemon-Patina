# Emerald Expansion configuration reference — Part 2

Generated from Patina's checked-in Emerald Expansion 1.17.2-derived headers on PatinaExpandedTypes at regression baseline `4d8351f`. Values are a snapshot, not proposed changes. Full headers retain upstream comments, dependencies and conditional definitions. See also [Part 1](engine-configuration-reference-1.md).

## overworld

[Source header](../engine/include/config/overworld.h)

```c
#ifndef GUARD_CONFIG_OVERWORLD_H
#define GUARD_CONFIG_OVERWORLD_H

// Movement config
#define OW_RUNNING_INDOORS          GEN_LATEST  // In Gen4+, players are allowed to run indoors.
#define SLOW_MOVEMENT_ON_STAIRS     FALSE       // If enabled, the player will move slower up/down stairs like in FR

// Other settings
#define OW_POISON_DAMAGE                GEN_4 // In Gen4, Pokémon no longer faint from Poison in the overworld. In Gen5+, they no longer take damage at all.
#define OW_DOUBLE_APPROACH_WITH_ONE_MON FALSE      // If enabled, you can be spotted by two trainers at the same time even if you only have one eligible Pokémon in your party.
#define OW_HIDE_REPEAT_MAP_POPUP        FALSE      // If enabled, map popups will not appear if entering a map with the same Map Section Id as the last.
#define OW_WHITEOUT_CUTSCENE            GEN_LATEST // In Gen4+, whiting out shows an additional message and post whiteout event script cutscene with a healing NPC. (While this change was also in FRLG, for the sake of simplicity, setting this to GEN_3 will result in RSE behavior.)
#define OW_DEFOG_FIELD_MOVE             FALSE      // If enabled, Defog can be used as a Field Move as seen in DPPt.
#define OW_ROCK_CLIMB_FIELD_MOVE        FALSE      // If enabled, Rock Climb can be used as a Field Move as seen in DPPt.
#define OW_CHOOSE_FROM_PC_AND_PARTY     TRUE       // If enabled, NPCs like move tutors or trainers asking for trade will let you pick a Pokémon from your PC or party instead of just your party
#define OW_ROCK_SMASH_ITEMS             GEN_3      // From Gen4, using Rock Smash on rocks can yield items. From Gen6, using Rock Smash on rocks yields items with updated mechanics. Configure loot tables in src/data/rock_smash_items.h
#define OW_ROCK_SMASH_ITEMS_USE_DEFAULT_CHANCE    10   // Only used when OW_ROCK_SMASH_ITEMS is set to GEN_4, assume the default value for rock smash item chance (0) means this number instead. Setting this config to 0 means no rock will give items unless given an explicit item chance


// Item Obtain Description Box
#define OW_ITEM_DESCRIPTIONS_OFF        0   // never show descriptions
#define OW_ITEM_DESCRIPTIONS_FIRST_TIME 1   // show first time (** SAVE-BREAKING - see struct SaveBlock3 **)
#define OW_ITEM_DESCRIPTIONS_ALWAYS     2   // always show description
#define OW_SHOW_ITEM_DESCRIPTIONS       OW_ITEM_DESCRIPTIONS_OFF    // If enabled, item descriptions/images will be shown when finding items.

// These generational defines only make a distinction for Berries and the OW_PC_MOVE_ORDER
#define GEN_6_XY GEN_6
#define GEN_6_ORAS GEN_COUNT + 1

// PC settings
#define OW_PC_PRESS_B               GEN_LATEST // In Gen4, pressing B when holding a Pokémon is equivalent to placing it. In Gen3, it gives the "You're holding a Pokémon!" error.
#define OW_PC_JAPAN_WALDA_ICONS     TRUE       // In the US release of Emerald, the Cross, Bolt, and Plusle icons for Walda's wallpapers were left blank from the Japan release. Setting this to TRUE will restore them.
#define OW_PC_HEAL                  GEN_7 // In Gen8+, Pokémon are not healed when deposited in the PC.
#define OW_PC_MOVE_ORDER            GEN_LATEST // Starting in Gen4, the order of options in the PC menu change.
#define OW_PC_RELEASE_ITEM          GEN_LATEST // In Gen8+, Pokémon that get released with a held item return it to the bag.

#define OW_BERRY_MUTATIONS             FALSE      // If enabled, Berry plants can mutate based on berries planted next to them.
#define OW_BERRY_MUTATION_CHANCE       25         // Determines the % chance of a mutation.
#define OW_BERRY_MOISTURE              FALSE      // If enabled, Berry watering is not a matter of watering it once per stage, but rather of keeping the soil moist.
#define OW_BERRY_ALWAYS_WATERABLE      FALSE      // If OW_BERRY_MOISTURE is enabled, this setting allows the player to continuously water soil; dry soil will cause a decrease in Berry Yield (like Gen4). When off, soil can only be watered when dry and watering increases yield (like Gen6).
#define OW_BERRY_MULCH_USAGE           FALSE      // If enabled, Mulch can be used on soil to fertilize it. Otherwise, it is considered unusable. Note that moisture effects only work with OW_BERRY_MOISTURE enabled!
#define OW_BERRY_WEEDS                 FALSE      // If enabled, weeds may grow on Berry plants that the player needs to take care of. Without OW_BERRY_MOISTURE, weeding bonuses are rounded down.
#define OW_BERRY_PESTS                 FALSE      // If enabled, pests may approach Berry plants that the player needs to take care of. Without OW_BERRY_MOISTURE, pest bonuses are rounded down.
#define OW_BERRY_SIX_STAGES            FALSE      // In XY, Berries go through six stages instead of four. This toggle does not affect the time it takes for a tree to be ready for harvest. Without OW_BERRY_MOISTURE, the two extra stages count as BERRY_STAGE_TALLER for watering purposes.

#define OW_BERRY_GROWTH_RATE           GEN_3      // Presets for how long each Berry plant takes to grow.
#define OW_BERRY_YIELD_RATE            GEN_3      // Presets for how many Berries each plant can yield.
#define OW_BERRY_DRAIN_RATE            GEN_6_ORAS // If OW_BERRY_MOISTURE is enabled, this setting changes how fast the soil dries out. GEN_4 uses a Berry-dependent drain rate, GEN_6_XY dries out in 24 hours (4 hours with the relevant Mulch) and GEN_6_ORAS dries out in 4 hours. Other values are illegal.
#define OW_BERRY_IMMORTAL              FALSE      // If enabled, once a Berry tree has grown a Berry, the tree will not disappear until picked by the player.
#define OW_BERRY_COLORS                GEN_6_ORAS // If set to GEN_6_XY or GEN_6_ORAS, the Chesto, Wiki, Bluk, Cornn, Pamtre, Belue, Ganlon, Watmel, Qualot, Spelon, Kasib, Colbur, Lansat, Kee, Payapa, Roseli, Liechi, Enigma, and Maranga will use their colors from the stated game. Other values are illegal.

// Overworld Pokémon
#define OGC_NONE  0
#define OGC_FAST  1
#define OGC_SMALL 2

#define OW_POKEMON_OBJECT_EVENTS       TRUE       // Adds Object Event fields for every species. Can be used for NPCs using the OBJ_EVENT_GFX_SPECIES macro (eg. OBJ_EVENT_GFX_SPECIES(BULBASAUR))
#define OW_SUBSTITUTE_PLACEHOLDER      TRUE       // Use a substitute OW for Pokémon that are missing overworld sprites
#define OW_LARGE_OW_SUPPORT            TRUE       // If TRUE, adds a small amount of overhead to OW code so that large (48x48, 64x64) OWs will display correctly under bridges, etc.
#define OW_PKMN_OBJECTS_SHARE_PALETTES FALSE      // [WIP!! NOT ALL PALETTES HAVE BEEN ADJUSTED FOR THIS!!] If TRUE, follower palettes are taken from battle sprites.
#define OW_GFX_COMPRESS                OGC_FAST   // Adds support for compressed OW graphics, (Also compresses Pokémon follower graphics).
                                                  // IMPORTANT: Gfx compressed with  OGC_SMALL are loaded into VRAM to avoid continous decompression.
                                                  // If you require more VRAM or want to use a lot of overworld Pokémon at once, you should set this config to OGC_NONE or OGC_FAST.
                                                  // Compressed gfx are incompatible with non-power-of-two sprite sizes:
                                                  // (You should not use 48x48 sprites/tables for compressed gfx)
                                                  // 16x32, 32x32, 64x64 etc are fine
#define OW_MON_WANDER_WALK             TRUE       // If true, OW Pokémon with MOVEMENT_TYPE_WANDER will walk-in-place in between steps.
// Follower Pokémon
#define OW_FOLLOWERS_ENABLED           FALSE      // Enables follower Pokémon, HGSS style. Requires OW_POKEMON_OBJECT_EVENTS. Note that additional scripting may be required for them to be fully supported!
#define OW_FOLLOWERS_BOBBING           TRUE       // If TRUE, follower Pokémon will bob up and down during their idle & walking animations
#define OW_FOLLOWERS_POKEBALLS         TRUE       // If TRUE, follower Pokémon will emerge from the Poké Ball they are stored in, instead of a normal Poké Ball
#define OW_FOLLOWERS_WEATHER_FORMS     FALSE      // If TRUE, Castform and Cherrim gain FORM_CHANGE_OVERWORLD_WEATHER, which will make them transform in the overworld based on the weather.
#define OW_FOLLOWERS_COPY_WILD_PKMN    FALSE      // If TRUE, follower Pokémon that know Transform or have Illusion/Imposter will copy wild Pokémon at random.
#define OW_BATTLE_ONLY_FORMS           TRUE       // If TRUE, loads overworld sprites for battle-only forms like Mega Evos. Requires OW_POKEMON_OBJECT_EVENTS.
#define B_FLAG_FOLLOWERS_DISABLED      0          // Enables / Disables followers by using a flag. Helpful to disable followers for a period of time.
#define OW_FOLLOWERS_SCRIPT_MOVEMENT   TRUE       // If TRUE, follower Pokémon only go back to their Poké Ball if a non-player collides with them by setting the FLAG_SAFE_FOLLOWER_MOVEMENT flag by default.
// Follower Pokémon Restrictions
// If set, the only Pokémon allowed to follow you will be those matching species, met location, and/or met level; These accept vars, too: VAR_TEMP_1, etc
// For examples, see "docs/tutorials/how_to_new_pokemon.md"
#define OW_FOLLOWERS_ALLOWED_SPECIES (0)
#define OW_FOLLOWERS_ALLOWED_MET_LVL (0)
#define OW_FOLLOWERS_ALLOWED_MET_LOC (0)

// Out-of-battle Ability effects
#define OW_SYNCHRONIZE_NATURE       GEN_LATEST // In Gen8+, if a Pokémon with Synchronize leads the party, wild Pokémon will always have their same Nature as opposed to the 50% chance in previous games. Gift Pokémon excluded.
                                               // In USUM (here GEN_7), if a Pokémon with Synchronize leads the party, gift Pokémon will always have their same Nature regardless of their Egg Group.
                                               // In ORAS (here GEN_6), if a Pokémon with Synchronize leads the party, gift Pokémon from the No Eggs Discovered Egg Group will always have their same Nature.
#define OW_SUPER_LUCK               GEN_LATEST // In Gen8+, if a Pokémon with Super Luck is leading the party, the wild held item rate is increased to 60%/20%.
#define OW_INFILTRATOR              GEN_LATEST // In Gen8+, if a Pokémon with Infiltrator is leading the party, the wild encounter rate is halved.
#define OW_HARVEST                  GEN_LATEST // In Gen8+, if a Pokémon with Harvest is leading the party, there is a 50% chance to encounter a Grass-type Pokémon.
#define OW_LIGHTNING_ROD            GEN_LATEST // In Gen8+, if a Pokémon with Lightning Rod is leading the party, there is a 50% chance to encounter an Electric-type Pokémon.
#define OW_STORM_DRAIN              GEN_LATEST // In Gen8+, if a Pokémon with Storm Drain is leading the party, there is a 50% chance to encounter a Water-type Pokémon.
#define OW_FLASH_FIRE               GEN_LATEST // In Gen8+, if a Pokémon with Flash Fire is leading the party, there is a 50% chance to encounter a Fire-type Pokémon.

// These defines only make a distinction for OW_ALTERED_TIME_RATIO
#define GEN_8_PLA                       GEN_COUNT + 2
#define TIME_DEBUG                      GEN_COUNT + 3

// Time
#define OW_TIMES_OF_DAY                 GEN_LATEST   // Different generations have the times of day change at different times.
#define OW_USE_FAKE_RTC                 FALSE        // When TRUE, seconds on the in-game clock will only advance once every 60 playTimeVBlanks (every 60 frames).
#define OW_ALTERED_TIME_RATIO           GEN_LATEST   // In GEN_8_PLA, the time in game moves forward 60 seconds for every second in the RTC. In GEN_9, it is 20 seconds. TIME_DEBUG is 1:1, and meant for debugging purposes. This has no effect if OW_USE_FAKE_RTC is FALSE.
#define OW_TIME_OF_DAY_ENCOUNTERS       TRUE // If TRUE, will allow the user to define and use different encounter tables based on the time of day.
#define OW_TIME_OF_DAY_DISABLE_FALLBACK FALSE        // If TRUE, if the encounter table for a specific map and time is empty, the area will have no encounters instead of falling back to the vanilla map and time.
#define OW_TIME_OF_DAY_FALLBACK         TIME_MORNING // The time of day that encounter tables fall back to. If you set OW_TIMES_OF_DAY to GEN_3, change this to TIME_DAY or you won't have any encounters!

// Lighting
#define OW_SHADOW_INTENSITY             4       // Ranges from 0 to 16, where 0 is fully transparent and 16 is black.
#define OW_OBJECT_SUBPRIORITY           148     // The higher the value, the farther back compared to other sprites. Shadows should be behind object events.
#define OW_ENABLE_DNS                   TRUE    // If set to TRUE, the overworld will be tinted depending on time of day.

// Object Event Shadows
#define OW_OBJECT_VANILLA_SHADOWS      FALSE    // When FALSE, every object in the overworld has a shadow. WARNING: This means every object will take up two sprites instead of one. When TRUE, an object's shadow is only shown when jumping.

// Overworld flags
// To use the following features in scripting, replace the 0s with the flag ID you're assigning it to.
// Eg: Replace with FLAG_UNUSED_0x264 so you can use that flag to toggle the feature.
#define OW_FLAG_PAUSE_TIME          0  // If this flag is set and OW_USE_FAKE_RTC is enabled, seconds on the in-game clock will not advance.
#define OW_FLAG_NO_TRAINER_SEE      0  // If this flag is set, trainers will not battle the player unless they're talked to.
#define OW_FLAG_NO_COLLISION        0  // If this flag is set, the player will be able to walk over tiles with collision. Mainly intended for debugging purposes.
#define OW_FLAG_POKE_RIDER          0  // If this flag is set, the player will be able to use fly from the Pokenav Region Map and the Town Map key item by pressing 'R' on a city/location they are able to fly to.

#define BATTLE_PYRAMID_RANDOM_ENCOUNTERS    FALSE    // If set to TRUE, battle pyramid Pokemon will be generated randomly based on the round's challenge instead of hardcoded in src/data/battle_frontier/battle_pyramid_level_50_wild_mons.h (or open_level_wild_mons.h)

// Map pop-up config
#define OW_POPUP_GENERATION        GEN_3    // Different generations display location names in overworld pop-ups differently.
                                            // Only choices are GEN_3 and GEN_5, all others will default to Gen3 pop-ups.
                                            // Due to changes in project scope, as detailed in docs/team_procedures/scope.md,
                                            // no other overworld popups will be implemented in expansion.

// Gen5 map pop-up config
// Constants
#define OW_POPUP_BW_TIME_NONE      0   // Don't show the time
#define OW_POPUP_BW_TIME_12_HR     1   // Use 12 hour (AM/PM) time
#define OW_POPUP_BW_TIME_24_HR     2   // Use 24 hour time

#define OW_POPUP_BW_COLOR_BLACK    0   // Black pop-up from B2
#define OW_POPUP_BW_COLOR_WHITE    1   // White pop-up from W2

// Configuration
#define OW_POPUP_BW_COLOR          OW_POPUP_BW_COLOR_BLACK  // B2W2 use different colors for their map pop-ups.
#define OW_POPUP_BW_TIME_MODE      OW_POPUP_BW_TIME_NONE    // Determines what type of time is shown.
#define OW_POPUP_BW_ALPHA_BLEND    FALSE                    // Enables alpha blending/transparency for the pop-ups. Mainly intended to be used with the black color option.
                                                            // Setting this to TRUE will cause graphical errors with the Day Night System enabled.
                                                            // It will also cause minor visual glitches of shadow and reflection sprites adjusting their transparency when the pop-up disappear

// Pokémon Center
#define OW_IGNORE_EGGS_ON_HEAL           GEN_LATEST         // In Gen 4+, the nurse in the Pokémon Center does not heal Eggs on healing machine.
#define OW_UNION_DISABLE_CHECK           TRUE // When TRUE, the nurse does not inform the player if there is a trainer waiting in the Union Room. This speeds up the loading of the Pokémon Center.
#define OW_FLAG_MOVE_UNION_ROOM_CHECK    0                  // If this flag is set, the game will only check if players are in the Union Room while healing Pokémon, and not when players enter the Pokémon Center. This speeds up the loading of the Pokémon Center. This is ignored if OW_UNION_DISABLE_CHECK is TRUE.

// Berry Blender
#define BERRY_BLENDER_THROW_ALL_BERRIES_AT_ONCE TRUE        // This is a small little addition, that basically speeds up the animation where all players' berries are thrown into the blender. Self-explanatory I hope!

// Trainer Rematches
#define OW_REMATCH_BADGE_COUNT      5 // Number of badges necessary before the match call or vs seeker features allow rematches

// Ambient Cries
// Constants
#define OW_AMBIENT_CRIES_NONE           0   // Do not play ambient cries.
#define OW_AMBIENT_CRIES_VANILLA        1   // Play ambient cries taken from encounter tables, as in vanilla.
#define OW_AMBIENT_CRIES_OWE_PRIORITY   2   // Play ambient cries based on active Overworld Wild Encounters, reverting to vanilla cries if none are present.
#define OW_AMBIENT_CRIES_OWE_ONLY       3   // Play ambient cries based on active Overworld Wild Encounters only.
                                            // Overworld Wild Encounters will play ambient cries based on their location relative to the player.

// Configuration
#define OW_AMBIENT_CRIES                OW_AMBIENT_CRIES_VANILLA // Selects how ambient cries are played, if at all. As in vanilla, no matter what is chosen, cries will not play if the player is not on a map with Land or Water encounter tables.


// Daily Seed
#define OW_USE_DAILY_SEED_FOR_VANILLA_VARIABLES     FALSE // If TRUE, use daily seed to compute mirage island chance and lottery corner tickets.
                                                          // This has a side effect of removing the deterministic/anti save scumming aspect of the mirage island randomisation

// Script Config
#define OW_CHECK_FOR_TOTAL_EVS TRUE        // If FALSE, givemon and createmon will not check for total EVs when generating a new Pokemon

// Safari Config
#define OW_ALLOW_SAFARI_SAVING FALSE    // If TRUE, Safari data will be added to the savefile and you will be allowed to save during safaris
#define OW_DISABLE_POKEFEEDERS IS_FRLG  // Make pokefeeders unusable but free 160 bytes of EWRAM (or save data if OW_ALLOW_SAFARI_SAVING if TRUE), TRUE by default for FRLG because there is no pokefeeders in that game
#define OW_ALLOW_CRITICAL_CAPTURE_SAFARI TRUE // If TRUE, critical capture can occur during safaris (you still need the general critical capture config B_CRITICAL_CAPTURE to be enabled)
#define OW_POKEFEEDER_FORCE_NATURE_CHANCE 80 // Percentage chance for an active pokefeeder in range to affect the nature of the encountered Pokemon

#endif // GUARD_CONFIG_OVERWORLD_H
```

## pokedex_plus_hgss

[Source header](../engine/include/config/pokedex_plus_hgss.h)

```c
#ifndef GUARD_CONFIG_POKEDEX_PLUS_HGSS_H
#define GUARD_CONFIG_POKEDEX_PLUS_HGSS_H

#define POKEDEX_PLUS_HGSS                   FALSE // If TRUE, enables the custom HGSS style Pokedex.
#define HGSS_DECAPPED                       FALSE // If TRUE, uses decapped gfx and strings.
#define HGSS_DARK_MODE                      FALSE // If TRUE, enables dark mode.
#define HGSS_HIDE_UNSEEN_EVOLUTION_NAMES    FALSE // If TRUE, hides evolution mon names.
#define HGSS_HIDE_UNOWNED_EVOLUTION_METHODS FALSE // If TRUE, hides evolution methods.
#define HGSS_SORT_TMS_BY_NUM                FALSE // If TRUE, sorts the TMS in HGSS Dex by TM number, rather than alphabetically.
#define HGSS_SHOW_EGG_MOVES_FOR_EVOS        FALSE // If TRUE, shows Egg Moves for evolved Pokémon too.

#endif // GUARD_CONFIG_POKEDEX_PLUS_HGSS_H
```

## pokemon

[Source header](../engine/include/config/pokemon.h)

```c
#ifndef GUARD_CONFIG_POKEMON_H
#define GUARD_CONFIG_POKEMON_H

// Species data settings
#define P_UPDATED_TYPES             GEN_LATEST  // Some Pokémon have received type updates after their introduction.
#define P_UPDATED_STATS             GEN_LATEST  // Some Pokémon have received base stat updates after their introduction.
#define P_UPDATED_ABILITIES         GEN_LATEST  // Since Gen 4, certain Pokémon have had their abilities changed.
#define P_UPDATED_EGG_GROUPS        GEN_LATEST  // Since Gen 8, certain Pokémon have gained new egg groups.
#define P_UPDATED_FRIENDSHIP        GEN_LATEST  // Since Gen 8, the base friendship of certain Pokémon was changed.
#define P_UPDATED_EVS               GEN_LATEST  // Since Gen 4, some Pokémon have received EV updates.
#define P_UPDATED_EXP_YIELDS        GEN_LATEST  // Since Gen 5, some Pokémon have received base Experience changes.

// Learnsets
#define P_LVL_UP_LEARNSETS          GEN_LATEST  // Choose which set of Level Up Learnsets to use.
                                                // For generations that hadn't introduced a species yet, we use their first appearence (eg. Chikorita's Gen2 data if the config is set to GEN_1).
                                                // For generations that don't include a previously introduced species, we use their last apperance (eg. Snivy's Gen7 data if the config is set to GEN_8).
                                                // GEN_1/2/3/4/5/6/7: Yellow, Crystal, RSE, HGSS, B2W2, ORAS, USUM learnsets respectively.
                                                // GEN_8: Use the following priority: BDSP for Gen1-4 Pokémon, then LA for species introduced in that game, then SwSh for species present in those games. Otherwise, use GEN_7.
                                                // GEN_9: SV For species present in those games. Otherwise use GEN_8.
#define P_EVOLUTION_LEVEL_1_LEARN   GEN_7 // Since Gen 8, Pokémon evolving while at level 1 do not get the chance to learn their level 1 moves, while before they did.

// Evolution settings
#define P_FRIENDSHIP_EVO_THRESHOLD   GEN_LATEST  // Since Gen 8, Pokémon that evolve by friendship evolve at or above 160 friendship instead of 220.

// Breeding settings
#define P_NIDORAN_M_DITTO_BREED        GEN_LATEST                // Since Gen 5, when Nidoran♂ breeds with Ditto it can produce Nidoran♀ offspring. Before, it would only yield male offspring. This change also applies to Volbeat.
#define P_INCENSE_BREEDING             GEN_LATEST                // Since Gen 9, cross-generation Baby Pokémon don't require Incense being held by the parents to be obtained via breeding.
#define P_EGG_HATCH_LEVEL              GEN_LATEST                // Since Gen 4, Pokémon will hatch from Eggs at level 1 instead of 5.
#define P_BALL_INHERITANCE             GEN_LATEST                // Since Gen 6, Eggs from the Day Care will inherit the Poké Ball from their mother. From Gen 7 onwards, the father can pass it down as well, as long as it's of the same species as the mother.
#define P_MOVE_INHERITANCE             GEN_LATEST                // Prior to Gen 6, Eggs would inherit Egg moves from their father, TM moves from their father, level-up moves shared by both parents in that order. In Gen 6 and higher, Eggs would inherit level-up moves shared by both parents, Egg moves from their father, Egg moves from their mother in that order.
#define P_NATURE_INHERITANCE           GEN_LATEST                // In Gen 3, Everstone grants Ditto and mothers a 50% chance to pass on Nature. Since Gen 4, anyone can pass on a Nature. Since Gen 5, the chance is 100%.
#define P_ABILITY_INHERITANCE          GEN_LATEST                // In B2W2, a female Pokémon has an 80% chance of passing down their Ability if bred with a male. Since Gen 6, the chance is 80% for regular Ability and 60% for Hidden Ability, and anyone can pass down their Abilities if bred with Ditto. NOTE: BW's effect: 60% chance to pass down HA and random for regular Ability has been omitted.
#define P_EGG_MOVE_TRANSFER            GEN_LATEST                // Starting in Gen 8, if two Pokémon of the same species are together in the Day Care, one knows an Egg Move, and the other has an empty slot, the other Pokémon will receive the Egg Move in the empty slot. In Gen 9, if a Pokémon holds a Mirror Herb, it will receive Egg Moves from the other regardless of species.
#define P_SCATTERBUG_LINE_FORM_BREED   SPECIES_SCATTERBUG_FANCY  // Choose the Scatterbug form all Vivillon/Spewpa/Scatterbug will breed into, basically aligning with the "location" of the player's game.

// Species-specific settings
#define P_SHEDINJA_BALL             GEN_LATEST  // Since Gen 4, Shedinja requires a Poké Ball for its evolution. In Gen 3, Shedinja inherits Nincada's Ball.
#define P_KADABRA_EVERSTONE         GEN_LATEST  // Since Gen 4, Kadabra can evolve even when holding an Everstone.
#define P_SHUCKLE_BERRY_JUICE       GEN_LATEST  // In Gen 2, Shuckle had a 1/16 chance of converting Berry that it's holding into Berry Juice. Enabling this will allow Shuckle to do this with an Oran Berry, which is the spiritual succesor of the Berry item.

// Species graphic settings
#define P_GENDER_DIFFERENCES            TRUE        // If TRUE, Pokémon will have graphical-only differences when they're female. Female *forms* such as Meowstic are not affected by this.
#define P_CUSTOM_GENDER_DIFF_ICONS      TRUE        // If TRUE, more Pokémon will have custom icons for their female differences, such as Hippopotas and Hippowdon.
#define P_ARCEUS_UNIQUE_FORM_ICONS      GEN_LATEST  // Since Gen 9, Arceus changes its icon to reflect its current form.
#define P_FOOTPRINTS                    FALSE // If TRUE, Pokémon will have footprints (as was the case up to Gen 5 and in BDSP). Disabling this saves some ROM space.
#define P_TWO_FRAME_FRONT_SPRITES       TRUE        // In Pokémon Emerald, Pokémon front sprites always consist of two frames. This config can revert it to only use the first frame, as is the case in the other Gen 3 games.
#define P_GBA_STYLE_SPECIES_GFX         FALSE       // By default, Pokémon sprites use Gen 4/5's style. This config can revert them back to GBA-style. NOTE: B_ENEMY_MON_SHADOW_STYLE is disabled when using these sprites for now.
#define P_GBA_STYLE_SPECIES_ICONS       FALSE       // By default, Pokémon have their updated icons. This config can revert them back to GBA-style.
#define P_GBA_STYLE_SPECIES_FOOTPRINTS  FALSE       // By default, Pokémon have their updated footprints. This config can revert them back to GBA-style.

// Other settings
#define P_CRIES_ENABLED                  TRUE        // If TRUE, Pokémon will have cries. Disabling this saves around a LOT of ROM space (over 25%!), but instead we recommend disabling individual unused Pokémon families in include/config/species_enabled.h.
#define P_LEGENDARY_PERFECT_IVS          GEN_LATEST  // Since Gen 6, Legendaries, Mythicals and Ultra Beasts found in the wild or given through gifts have at least 3 perfect IVs.
#define P_EV_CAP                         GEN_LATEST  // Since Gen 6, the max EVs per stat is 252 instead of 255.
#define P_SHOW_TERA_TYPE                 GEN_8       // Since Gen 9, the Tera Type is shown on the summary screen.
#define P_TM_LITERACY                    GEN_LATEST  // Since Gen 6, TM illiterate Pokémon can learn TMs that teach moves that are in their level-up learnsets.
#define P_CAN_FORGET_HIDDEN_MOVE         TRUE // If TRUE, Pokémon can forget any move, even if it is an HM.
#define P_ASK_MOVE_CONFIRMATION          FALSE       // If FALSE, when a player decides not to learn a move, the game does not ask the player for confirmation.
#define P_EGG_CYCLE_LENGTH               GEN_LATEST  // Since Gen 8, Egg cycles take half as many steps as before. Previous generations have some varied step counts around 255.
#define P_ONLY_OBTAINABLE_SHINIES        FALSE       // If TRUE, Pokémon encountered in the Battle Pyramid or while catching is disabled won't be Shiny.
#define P_NO_SHINIES_WITHOUT_POKEBALLS   FALSE       // If TRUE, Pokémon encountered when the player is out of Poké Balls won't be Shiny.
#define P_SHOW_DYNAMIC_TYPES             FALSE       // If TRUE, all moves with dynamic type changes will be reflected as their current type in battle/summary screens instead of just select ones like in vanilla.
#define P_BASE_HP_1_SHEDINJA_HANDLING    FALSE       // If TRUE, all species with 1 Base HP will have their handling match Shedinja's.

// Learnset helper toggles
#define P_LEARNSET_HELPER_TEACHABLE      TRUE   // If FALSE, make sure to remove teachable_learnset.h from your .gitignore file. If TRUE, teachable_learnsets.h will be populated by tools/learnset_helpers/make_teachables.py using the included JSON files based on available TMs and tutors.

// Flag settings
// To use the following features in scripting, replace the 0s with the flag ID you're assigning it to.
// Eg: Replace with FLAG_UNUSED_0x264 so you can use that flag to toggle the feature.
#define P_FLAG_FORCE_SHINY               0  // If this flag is set, all wild and gift Pokémon will forced into being Shiny.
#define P_FLAG_FORCE_NO_SHINY            0  // If this flag is set, all wild and gift Pokémon will forced into NOT being Shiny.

// Go here if you want to disable specific families of Pokémon.
#include "config/species_enabled.h"

#include "constants/sound.h"

// Sound related settings
#define P_MODIFIED_MEGA_CRIES            FALSE // If TRUE, will use the extra separate Mega Cries (approx. 3% space of ROM). if FALSE, will use the same cry for all Mega Evolutions except modified with P_MODIFIED_MEGA_CRY_MODE. By default, this is set based on if mega evolutions are enabled.
#define P_MODIFIED_MEGA_CRY_MODE         CRY_MODE_HIGH_PITCH

// Pokédex
#define DONT_SKIP_GAPS                   0              // Does not skip any gaps in the Pokédex.
#define SKIP_GAPS_EXCEPT_ONE             1              // Skips all gaps in the Pokédex other than one blank entry in between seen entries.
#define SKIP_GAPS_EXCEPT_BEFORE_AFTER    2              // Skips all gaps in the Pokédex other than one before and after seen entries. Most similar to whats seen in Pokémon SV.
#define SKIP_ALL_GAPS                    3              // Skips all gaps in the Pokédex.
#define P_SKIP_POKEDEX_GAPS              DONT_SKIP_GAPS // Pokémon SV skip large gaps in the Pokédex.

#endif // GUARD_CONFIG_POKEMON_H
```

## pokerus

[Source header](../engine/include/config/pokerus.h)

```c
#ifndef GUARD_CONFIG_POKERUS_H
#define GUARD_CONFIG_POKERUS_H

//For Pokérus, we refer to infection as a Pokémon catching Pokérus from an enemy Pokémon (trainer or wild) and we refer to spreading as Pokémon catching Pokérus from another infected Pokémon in the party
#define P_POKERUS_ENABLED                TRUE       // If FALSE, Pokérus will have no effect, won't be shown and won't be aquired in any way but save data won't be affected
#define P_POKERUS_STRAIN_DISTRIBUTION    GEN_LATEST // Pokérus has 16 different strains and their probability distribution change depending on generation, GEN_3 will use the Ruby/Sapphire version and GEN_4 will use the version used in Emerald and Gen 4
#define P_POKERUS_SPREAD_ADJACENCY       GEN_LATEST // In Gen 2, Pokérus spread to one adjacent Pokémon but it spreads to both adjacent Pokémon in gen 3+
#define P_POKERUS_SPREAD_DAYS_LEFT       GEN_LATEST // In Gen 2, a freshly spreaded Pokémon will get its full infection duration based on strain. In gen 3+, the Pokérus duration will copy the duration from the Pokémon it was spreaded from
#define P_POKERUS_INFECT_AGAIN           GEN_LATEST // If Gen 2 only, your party can get infected even when it is already infected with Pokérus (doesn't affect spreading)
#define P_POKERUS_VISIBLE_ON_EGG         GEN_LATEST // Controls if eggs can show Pokérus symbol in summary screen (TRUE from gen 3 to 6, FALSE in gen 2,7 and 8)
#define P_POKERUS_INFECT_EGG             FALSE      // If TRUE, eggs can receive Pokérus from spread and direction infection (gen 2). If FALSE, eggs can receive Pokérus from spread but not direct infection (gen 3). Behavior is unknown in other gens.
#define P_POKERUS_FLAG_INFECTION         0          // If Pokérus can only get infected if this flag is set or undefined (0). This emulates a gen 2 mechanic where Pokémon can only get infected by Pokérus after visiting Goldernrod. This does not affect spreading

// Weird Pokérus behaviors that could be considered bugs. They are TRUE in vanilla Emerald but set to FALSE by default in Expansion (behaviors in other gens is unknown)
#define P_POKERUS_HERD_IMMUNITY          FALSE      // If TRUE, Pokémon that have been previously infected by the Pokérus in your party reduce the chances of your party getting infected by the Pokérus (because they can be rolled at the target of the infection but are now "immune")
#define P_POKERUS_WEAK_VARIANT           FALSE      // If TRUE, the variant 0 of Pokérus can be erased by stronger variant when Pokérus is spreading

#define P_POKERUS_INFECTION_ODDS         3          // Actual probability is POKERUS_INFECTION_ODDS/65536
#define P_POKERUS_SPREAD_ODDS            21846      // Actual probability is POKERUS_SPREAD_ODDS/65536 (21846 should correspond to the vanilla Random() % 3)

#endif // GUARD_CONFIG_POKERUS_H
```

## quickstart

[Source header](../engine/include/config/quickstart.h)

```c
#ifndef GUARD_CONFIG_QUICKSTART_H
#define GUARD_CONFIG_QUICKSTART_H

#define GENDER_MALE              0
#define GENDER_FEMALE            1
#define GENDER_RANDOM            2

// Quickstart Settings
#define ENABLE_QUICKSTART            TRUE  // If TRUE press SELECT to start a new game from the titlescreen (Disabled on Release Builds)
#define QUICKSTART_HUD               TRUE  // Displays a small hud element on the titlescreen when Quickstart is enabled
#define QUICKSTART_GENDER            GENDER_RANDOM

#define QUICKSTART_HUD_X             (DISPLAY_WIDTH - 32) // Quickstart HUD X Position
#define QUICKSTART_HUD_Y             (16)                 // Quickstart HUD Y Position

#endif // GUARD_CONFIG_QUICKSTART_H
```

## save

[Source header](../engine/include/config/save.h)

```c
#ifndef GUARD_CONFIG_SAVE_H
#define GUARD_CONFIG_SAVE_H

// Menu configs
#define SKIP_SAVE_CONFIRMATION              TRUE // If TRUE, skips the "There is already a saved file" confirmation when overwriting a save.

// SaveBlock1 configs
#define FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1    TRUE // Free up unused Pokédex seen flags (52 bytes).
#define FREE_TRAINER_HILL                   TRUE // Frees up Trainer Hill data (28 bytes).
#define FREE_TRAINER_TOWER                  TRUE // Frees up Trainer Tower data (x bytes).
#define FREE_MYSTERY_EVENT_BUFFERS          TRUE // Frees up ramScript (1104 bytes).
#define FREE_MATCH_CALL                     FALSE   // Frees up match call and rematch / VS Seeker data. (104 bytes).
#define FREE_UNION_ROOM_CHAT                TRUE // Frees up union room chat (212 bytes).
#define FREE_ENIGMA_BERRY                   TRUE // Frees up E-Reader Enigma Berry data (52 bytes).
#define FREE_LINK_BATTLE_RECORDS            TRUE // Frees up link battle record data (88 bytes).
#define FREE_MYSTERY_GIFT                   TRUE // Frees up Mystery Gift data (876 bytes).
                                            // SaveBlock1 total: 2516 bytes
// SaveBlock2 configs
#define FREE_BATTLE_TOWER_E_READER          FALSE   // Frees up Battle Tower E-Reader data (188 bytes).
#define FREE_POKEMON_JUMP                   FALSE   // Frees up Pokémon Jump data (16 bytes).
#define FREE_RECORD_MIXING_HALL_RECORDS     FALSE   // Frees up hall records for record mixing (1032 bytes).
#define FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK2    FALSE   // Free up unused Pokédex seen flags (108 bytes).
                                            // SaveBlock2 total: 1274 bytes

                                            // Grand Total: 3790

#endif // GUARD_CONFIG_SAVE_H
```

## species_enabled

[Source header](../engine/include/config/species_enabled.h)

```c
#ifndef GUARD_CONFIG_SPECIES_ENABLED_H
#define GUARD_CONFIG_SPECIES_ENABLED_H

// Modifying the latest generation WILL change the saveblock due to Dex flags and will require a new save file.
// Generations of Pokémon are defined by the first member introduced,
// so Pikachu depends on the Gen 1 setting despite Pichu being the lowest member of the evolution tree.
// Eg: If P_GEN_2_POKEMON is set to FALSE, all members of the Sneasel Family will be disabled
// (Sneasel + Hisuian, Weavile and Sneasler).
#define P_GEN_1_POKEMON                  TRUE // Generation 1 Pokémon (RGBY)
#define P_GEN_2_POKEMON                  TRUE // Generation 2 Pokémon (GSC)
#define P_GEN_3_POKEMON                  TRUE // Generation 3 Pokémon (RSE, FRLG)
#define P_GEN_4_POKEMON                  TRUE // Generation 4 Pokémon (DPPt, HGSS)
#define P_GEN_5_POKEMON                  TRUE // Generation 5 Pokémon (BW, B2W2)
#define P_GEN_6_POKEMON                  TRUE // Generation 6 Pokémon (XY, ORAS)
#define P_GEN_7_POKEMON                  TRUE // Generation 7 Pokémon (SM, USUM, LGPE)
#define P_GEN_8_POKEMON                  TRUE // Generation 8 Pokémon (SwSh, BDSP, LA)
#define P_GEN_9_POKEMON                  TRUE // Generation 9 Pokémon (SV)

// Setting this to TRUE will add the new evolutions to the Regional Dex.
#define P_NEW_EVOS_IN_REGIONAL_DEX       TRUE

// Battle gimmick specific Forms.
#define P_MEGA_EVOLUTIONS                TRUE
#define P_PRIMAL_REVERSIONS              TRUE // Groudon and Kyogre only.
#define P_ULTRA_BURST_FORMS              TRUE // Ultra Necrozma only.
#define P_GIGANTAMAX_FORMS               FALSE
#define P_TERA_FORMS                     TRUE

#define P_GEN_9_MEGA_EVOLUTIONS          P_MEGA_EVOLUTIONS // Mega Evolutions introduced in Z-A and its DLC

// Fusion forms
#define P_FUSION_FORMS                   TRUE

// Regional Forms. Includes Regional Form evolutions, like Sirfetch'd.
#define P_REGIONAL_FORMS                 TRUE
#define P_ALOLAN_FORMS                   P_REGIONAL_FORMS
#define P_GALARIAN_FORMS                 P_REGIONAL_FORMS
#define P_HISUIAN_FORMS                  P_REGIONAL_FORMS
#define P_PALDEAN_FORMS                  P_REGIONAL_FORMS

// Big groups of forms that aren't always desired when choosing families.
#define P_PIKACHU_EXTRA_FORMS            FALSE
#define P_COSPLAY_PIKACHU_FORMS          P_PIKACHU_EXTRA_FORMS
#define P_CAP_PIKACHU_FORMS              P_PIKACHU_EXTRA_FORMS

// Cross-generation evolutions. Includes pre-evolutions.
#define P_CROSS_GENERATION_EVOS          TRUE
#define P_GEN_2_CROSS_EVOS               P_CROSS_GENERATION_EVOS
#define P_GEN_3_CROSS_EVOS               P_CROSS_GENERATION_EVOS
#define P_GEN_4_CROSS_EVOS               P_CROSS_GENERATION_EVOS
//#define P_GEN_5_CROSS_EVOS             // Gen 5 didn't introduce any cross-gen evos.
#define P_GEN_6_CROSS_EVOS               P_CROSS_GENERATION_EVOS // Just Sylveon.
//#define P_GEN_7_CROSS_EVOS             // Alolan evolutions handled by P_ALOLAN_FORMS.
#define P_GEN_8_CROSS_EVOS               P_CROSS_GENERATION_EVOS // Regional evolutions handled by P_GALARIAN_FORMS and P_HISUIAN_FORMS.
#define P_GEN_9_CROSS_EVOS               P_CROSS_GENERATION_EVOS // Clodsire handled by P_PALDEAN_FORMS.

// To disable specific families, replace P_GEN_x_POKEMON with FALSE.
#define P_FAMILY_BULBASAUR               P_GEN_1_POKEMON
#define P_FAMILY_CHARMANDER              P_GEN_1_POKEMON
#define P_FAMILY_SQUIRTLE                P_GEN_1_POKEMON
#define P_FAMILY_CATERPIE                P_GEN_1_POKEMON
#define P_FAMILY_WEEDLE                  P_GEN_1_POKEMON
#define P_FAMILY_PIDGEY                  P_GEN_1_POKEMON
#define P_FAMILY_RATTATA                 P_GEN_1_POKEMON
#define P_FAMILY_SPEAROW                 P_GEN_1_POKEMON
#define P_FAMILY_EKANS                   P_GEN_1_POKEMON
#define P_FAMILY_PIKACHU                 P_GEN_1_POKEMON
#define P_FAMILY_SANDSHREW               P_GEN_1_POKEMON
#define P_FAMILY_NIDORAN                 P_GEN_1_POKEMON
#define P_FAMILY_CLEFAIRY                P_GEN_1_POKEMON
#define P_FAMILY_VULPIX                  P_GEN_1_POKEMON
#define P_FAMILY_JIGGLYPUFF              P_GEN_1_POKEMON
#define P_FAMILY_ZUBAT                   P_GEN_1_POKEMON
#define P_FAMILY_ODDISH                  P_GEN_1_POKEMON
#define P_FAMILY_PARAS                   P_GEN_1_POKEMON
#define P_FAMILY_VENONAT                 P_GEN_1_POKEMON
#define P_FAMILY_DIGLETT                 P_GEN_1_POKEMON
#define P_FAMILY_MEOWTH                  P_GEN_1_POKEMON
#define P_FAMILY_PSYDUCK                 P_GEN_1_POKEMON
#define P_FAMILY_MANKEY                  P_GEN_1_POKEMON
#define P_FAMILY_GROWLITHE               P_GEN_1_POKEMON
#define P_FAMILY_POLIWAG                 P_GEN_1_POKEMON
#define P_FAMILY_ABRA                    P_GEN_1_POKEMON
#define P_FAMILY_MACHOP                  P_GEN_1_POKEMON
#define P_FAMILY_BELLSPROUT              P_GEN_1_POKEMON
#define P_FAMILY_TENTACOOL               P_GEN_1_POKEMON
#define P_FAMILY_GEODUDE                 P_GEN_1_POKEMON
#define P_FAMILY_PONYTA                  P_GEN_1_POKEMON
#define P_FAMILY_SLOWPOKE                P_GEN_1_POKEMON
#define P_FAMILY_MAGNEMITE               P_GEN_1_POKEMON
#define P_FAMILY_FARFETCHD               P_GEN_1_POKEMON
#define P_FAMILY_DODUO                   P_GEN_1_POKEMON
#define P_FAMILY_SEEL                    P_GEN_1_POKEMON
#define P_FAMILY_GRIMER                  P_GEN_1_POKEMON
#define P_FAMILY_SHELLDER                P_GEN_1_POKEMON
#define P_FAMILY_GASTLY                  P_GEN_1_POKEMON
#define P_FAMILY_ONIX                    P_GEN_1_POKEMON
#define P_FAMILY_DROWZEE                 P_GEN_1_POKEMON
#define P_FAMILY_KRABBY                  P_GEN_1_POKEMON
#define P_FAMILY_VOLTORB                 P_GEN_1_POKEMON
#define P_FAMILY_EXEGGCUTE               P_GEN_1_POKEMON
#define P_FAMILY_CUBONE                  P_GEN_1_POKEMON
#define P_FAMILY_HITMONS                 P_GEN_1_POKEMON
#define P_FAMILY_LICKITUNG               P_GEN_1_POKEMON
#define P_FAMILY_KOFFING                 P_GEN_1_POKEMON
#define P_FAMILY_RHYHORN                 P_GEN_1_POKEMON
#define P_FAMILY_CHANSEY                 P_GEN_1_POKEMON
#define P_FAMILY_TANGELA                 P_GEN_1_POKEMON
#define P_FAMILY_KANGASKHAN              P_GEN_1_POKEMON
#define P_FAMILY_HORSEA                  P_GEN_1_POKEMON
#define P_FAMILY_GOLDEEN                 P_GEN_1_POKEMON
#define P_FAMILY_STARYU                  P_GEN_1_POKEMON
#define P_FAMILY_MR_MIME                 P_GEN_1_POKEMON
#define P_FAMILY_SCYTHER                 P_GEN_1_POKEMON
#define P_FAMILY_JYNX                    P_GEN_1_POKEMON
#define P_FAMILY_ELECTABUZZ              P_GEN_1_POKEMON
#define P_FAMILY_MAGMAR                  P_GEN_1_POKEMON
#define P_FAMILY_PINSIR                  P_GEN_1_POKEMON
#define P_FAMILY_TAUROS                  P_GEN_1_POKEMON
#define P_FAMILY_MAGIKARP                P_GEN_1_POKEMON
#define P_FAMILY_LAPRAS                  P_GEN_1_POKEMON
#define P_FAMILY_DITTO                   P_GEN_1_POKEMON
#define P_FAMILY_EEVEE                   P_GEN_1_POKEMON
#define P_FAMILY_PORYGON                 P_GEN_1_POKEMON
#define P_FAMILY_OMANYTE                 P_GEN_1_POKEMON
#define P_FAMILY_KABUTO                  P_GEN_1_POKEMON
#define P_FAMILY_AERODACTYL              P_GEN_1_POKEMON
#define P_FAMILY_SNORLAX                 P_GEN_1_POKEMON
#define P_FAMILY_ARTICUNO                P_GEN_1_POKEMON
#define P_FAMILY_ZAPDOS                  P_GEN_1_POKEMON
#define P_FAMILY_MOLTRES                 P_GEN_1_POKEMON
#define P_FAMILY_DRATINI                 P_GEN_1_POKEMON
#define P_FAMILY_MEWTWO                  P_GEN_1_POKEMON
#define P_FAMILY_MEW                     P_GEN_1_POKEMON

#define P_FAMILY_CHIKORITA               P_GEN_2_POKEMON
#define P_FAMILY_CYNDAQUIL               P_GEN_2_POKEMON
#define P_FAMILY_TOTODILE                P_GEN_2_POKEMON
#define P_FAMILY_SENTRET                 P_GEN_2_POKEMON
#define P_FAMILY_HOOTHOOT                P_GEN_2_POKEMON
#define P_FAMILY_LEDYBA                  P_GEN_2_POKEMON
#define P_FAMILY_SPINARAK                P_GEN_2_POKEMON
#define P_FAMILY_CHINCHOU                P_GEN_2_POKEMON
#define P_FAMILY_TOGEPI                  P_GEN_2_POKEMON
#define P_FAMILY_NATU                    P_GEN_2_POKEMON
#define P_FAMILY_MAREEP                  P_GEN_2_POKEMON
#define P_FAMILY_MARILL                  P_GEN_2_POKEMON
#define P_FAMILY_SUDOWOODO               P_GEN_2_POKEMON
#define P_FAMILY_HOPPIP                  P_GEN_2_POKEMON
#define P_FAMILY_AIPOM                   P_GEN_2_POKEMON
#define P_FAMILY_SUNKERN                 P_GEN_2_POKEMON
#define P_FAMILY_YANMA                   P_GEN_2_POKEMON
#define P_FAMILY_WOOPER                  P_GEN_2_POKEMON
#define P_FAMILY_MURKROW                 P_GEN_2_POKEMON
#define P_FAMILY_MISDREAVUS              P_GEN_2_POKEMON
#define P_FAMILY_UNOWN                   P_GEN_2_POKEMON
#define P_FAMILY_WOBBUFFET               P_GEN_2_POKEMON
#define P_FAMILY_GIRAFARIG               P_GEN_2_POKEMON
#define P_FAMILY_PINECO                  P_GEN_2_POKEMON
#define P_FAMILY_DUNSPARCE               P_GEN_2_POKEMON
#define P_FAMILY_GLIGAR                  P_GEN_2_POKEMON
#define P_FAMILY_SNUBBULL                P_GEN_2_POKEMON
#define P_FAMILY_QWILFISH                P_GEN_2_POKEMON
#define P_FAMILY_SHUCKLE                 P_GEN_2_POKEMON
#define P_FAMILY_HERACROSS               P_GEN_2_POKEMON
#define P_FAMILY_SNEASEL                 P_GEN_2_POKEMON
#define P_FAMILY_TEDDIURSA               P_GEN_2_POKEMON
#define P_FAMILY_SLUGMA                  P_GEN_2_POKEMON
#define P_FAMILY_SWINUB                  P_GEN_2_POKEMON
#define P_FAMILY_CORSOLA                 P_GEN_2_POKEMON
#define P_FAMILY_REMORAID                P_GEN_2_POKEMON
#define P_FAMILY_DELIBIRD                P_GEN_2_POKEMON
#define P_FAMILY_MANTINE                 P_GEN_2_POKEMON
#define P_FAMILY_SKARMORY                P_GEN_2_POKEMON
#define P_FAMILY_HOUNDOUR                P_GEN_2_POKEMON
#define P_FAMILY_PHANPY                  P_GEN_2_POKEMON
#define P_FAMILY_STANTLER                P_GEN_2_POKEMON
#define P_FAMILY_SMEARGLE                P_GEN_2_POKEMON
#define P_FAMILY_MILTANK                 P_GEN_2_POKEMON
#define P_FAMILY_RAIKOU                  P_GEN_2_POKEMON
#define P_FAMILY_ENTEI                   P_GEN_2_POKEMON
#define P_FAMILY_SUICUNE                 P_GEN_2_POKEMON
#define P_FAMILY_LARVITAR                P_GEN_2_POKEMON
#define P_FAMILY_LUGIA                   P_GEN_2_POKEMON
#define P_FAMILY_HO_OH                   P_GEN_2_POKEMON
#define P_FAMILY_CELEBI                  P_GEN_2_POKEMON

#define P_FAMILY_TREECKO                 P_GEN_3_POKEMON
#define P_FAMILY_TORCHIC                 P_GEN_3_POKEMON
#define P_FAMILY_MUDKIP                  P_GEN_3_POKEMON
#define P_FAMILY_POOCHYENA               P_GEN_3_POKEMON
#define P_FAMILY_ZIGZAGOON               P_GEN_3_POKEMON
#define P_FAMILY_WURMPLE                 P_GEN_3_POKEMON
#define P_FAMILY_LOTAD                   P_GEN_3_POKEMON
#define P_FAMILY_SEEDOT                  P_GEN_3_POKEMON
#define P_FAMILY_TAILLOW                 P_GEN_3_POKEMON
#define P_FAMILY_WINGULL                 P_GEN_3_POKEMON
#define P_FAMILY_RALTS                   P_GEN_3_POKEMON
#define P_FAMILY_SURSKIT                 P_GEN_3_POKEMON
#define P_FAMILY_SHROOMISH               P_GEN_3_POKEMON
#define P_FAMILY_SLAKOTH                 P_GEN_3_POKEMON
#define P_FAMILY_NINCADA                 P_GEN_3_POKEMON
#define P_FAMILY_WHISMUR                 P_GEN_3_POKEMON
#define P_FAMILY_MAKUHITA                P_GEN_3_POKEMON
#define P_FAMILY_NOSEPASS                P_GEN_3_POKEMON
#define P_FAMILY_SKITTY                  P_GEN_3_POKEMON
#define P_FAMILY_SABLEYE                 P_GEN_3_POKEMON
#define P_FAMILY_MAWILE                  P_GEN_3_POKEMON
#define P_FAMILY_ARON                    P_GEN_3_POKEMON
#define P_FAMILY_MEDITITE                P_GEN_3_POKEMON
#define P_FAMILY_ELECTRIKE               P_GEN_3_POKEMON
#define P_FAMILY_PLUSLE                  P_GEN_3_POKEMON
#define P_FAMILY_MINUN                   P_GEN_3_POKEMON
#define P_FAMILY_VOLBEAT_ILLUMISE        P_GEN_3_POKEMON
#define P_FAMILY_ROSELIA                 P_GEN_3_POKEMON
#define P_FAMILY_GULPIN                  P_GEN_3_POKEMON
#define P_FAMILY_CARVANHA                P_GEN_3_POKEMON
#define P_FAMILY_WAILMER                 P_GEN_3_POKEMON
#define P_FAMILY_NUMEL                   P_GEN_3_POKEMON
#define P_FAMILY_TORKOAL                 P_GEN_3_POKEMON
#define P_FAMILY_SPOINK                  P_GEN_3_POKEMON
#define P_FAMILY_SPINDA                  P_GEN_3_POKEMON
#define P_FAMILY_TRAPINCH                P_GEN_3_POKEMON
#define P_FAMILY_CACNEA                  P_GEN_3_POKEMON
#define P_FAMILY_SWABLU                  P_GEN_3_POKEMON
#define P_FAMILY_ZANGOOSE                P_GEN_3_POKEMON
#define P_FAMILY_SEVIPER                 P_GEN_3_POKEMON
#define P_FAMILY_LUNATONE                P_GEN_3_POKEMON
#define P_FAMILY_SOLROCK                 P_GEN_3_POKEMON
#define P_FAMILY_BARBOACH                P_GEN_3_POKEMON
#define P_FAMILY_CORPHISH                P_GEN_3_POKEMON
#define P_FAMILY_BALTOY                  P_GEN_3_POKEMON
#define P_FAMILY_LILEEP                  P_GEN_3_POKEMON
#define P_FAMILY_ANORITH                 P_GEN_3_POKEMON
#define P_FAMILY_FEEBAS                  P_GEN_3_POKEMON
#define P_FAMILY_CASTFORM                P_GEN_3_POKEMON
#define P_FAMILY_KECLEON                 P_GEN_3_POKEMON
#define P_FAMILY_SHUPPET                 P_GEN_3_POKEMON
#define P_FAMILY_DUSKULL                 P_GEN_3_POKEMON
#define P_FAMILY_TROPIUS                 P_GEN_3_POKEMON
#define P_FAMILY_CHIMECHO                P_GEN_3_POKEMON
#define P_FAMILY_ABSOL                   P_GEN_3_POKEMON
#define P_FAMILY_SNORUNT                 P_GEN_3_POKEMON
#define P_FAMILY_SPHEAL                  P_GEN_3_POKEMON
#define P_FAMILY_CLAMPERL                P_GEN_3_POKEMON
#define P_FAMILY_RELICANTH               P_GEN_3_POKEMON
#define P_FAMILY_LUVDISC                 P_GEN_3_POKEMON
#define P_FAMILY_BAGON                   P_GEN_3_POKEMON
#define P_FAMILY_BELDUM                  P_GEN_3_POKEMON
#define P_FAMILY_REGIROCK                P_GEN_3_POKEMON
#define P_FAMILY_REGICE                  P_GEN_3_POKEMON
#define P_FAMILY_REGISTEEL               P_GEN_3_POKEMON
#define P_FAMILY_LATIAS                  P_GEN_3_POKEMON
#define P_FAMILY_LATIOS                  P_GEN_3_POKEMON
#define P_FAMILY_KYOGRE                  P_GEN_3_POKEMON
#define P_FAMILY_GROUDON                 P_GEN_3_POKEMON
#define P_FAMILY_RAYQUAZA                P_GEN_3_POKEMON
#define P_FAMILY_JIRACHI                 P_GEN_3_POKEMON
#define P_FAMILY_DEOXYS                  P_GEN_3_POKEMON

#define P_FAMILY_TURTWIG                 P_GEN_4_POKEMON
#define P_FAMILY_CHIMCHAR                P_GEN_4_POKEMON
#define P_FAMILY_PIPLUP                  P_GEN_4_POKEMON
#define P_FAMILY_STARLY                  P_GEN_4_POKEMON
#define P_FAMILY_BIDOOF                  P_GEN_4_POKEMON
#define P_FAMILY_KRICKETOT               P_GEN_4_POKEMON
#define P_FAMILY_SHINX                   P_GEN_4_POKEMON
#define P_FAMILY_CRANIDOS                P_GEN_4_POKEMON
#define P_FAMILY_SHIELDON                P_GEN_4_POKEMON
#define P_FAMILY_BURMY                   P_GEN_4_POKEMON
#define P_FAMILY_COMBEE                  P_GEN_4_POKEMON
#define P_FAMILY_PACHIRISU               P_GEN_4_POKEMON
#define P_FAMILY_BUIZEL                  P_GEN_4_POKEMON
#define P_FAMILY_CHERUBI                 P_GEN_4_POKEMON
#define P_FAMILY_SHELLOS                 P_GEN_4_POKEMON
#define P_FAMILY_DRIFLOON                P_GEN_4_POKEMON
#define P_FAMILY_BUNEARY                 P_GEN_4_POKEMON
#define P_FAMILY_GLAMEOW                 P_GEN_4_POKEMON
#define P_FAMILY_STUNKY                  P_GEN_4_POKEMON
#define P_FAMILY_BRONZOR                 P_GEN_4_POKEMON
#define P_FAMILY_CHATOT                  P_GEN_4_POKEMON
#define P_FAMILY_SPIRITOMB               P_GEN_4_POKEMON
#define P_FAMILY_GIBLE                   P_GEN_4_POKEMON
#define P_FAMILY_RIOLU                   P_GEN_4_POKEMON
#define P_FAMILY_HIPPOPOTAS              P_GEN_4_POKEMON
#define P_FAMILY_SKORUPI                 P_GEN_4_POKEMON
#define P_FAMILY_CROAGUNK                P_GEN_4_POKEMON
#define P_FAMILY_CARNIVINE               P_GEN_4_POKEMON
#define P_FAMILY_FINNEON                 P_GEN_4_POKEMON
#define P_FAMILY_SNOVER                  P_GEN_4_POKEMON
#define P_FAMILY_ROTOM                   P_GEN_4_POKEMON
#define P_FAMILY_UXIE                    P_GEN_4_POKEMON
#define P_FAMILY_MESPRIT                 P_GEN_4_POKEMON
#define P_FAMILY_AZELF                   P_GEN_4_POKEMON
#define P_FAMILY_DIALGA                  P_GEN_4_POKEMON
#define P_FAMILY_PALKIA                  P_GEN_4_POKEMON
#define P_FAMILY_HEATRAN                 P_GEN_4_POKEMON
#define P_FAMILY_REGIGIGAS               P_GEN_4_POKEMON
#define P_FAMILY_GIRATINA                P_GEN_4_POKEMON
#define P_FAMILY_CRESSELIA               P_GEN_4_POKEMON
#define P_FAMILY_MANAPHY                 P_GEN_4_POKEMON
#define P_FAMILY_DARKRAI                 P_GEN_4_POKEMON
#define P_FAMILY_SHAYMIN                 P_GEN_4_POKEMON
#define P_FAMILY_ARCEUS                  P_GEN_4_POKEMON

#define P_FAMILY_VICTINI                 P_GEN_5_POKEMON
#define P_FAMILY_SNIVY                   P_GEN_5_POKEMON
#define P_FAMILY_TEPIG                   P_GEN_5_POKEMON
#define P_FAMILY_OSHAWOTT                P_GEN_5_POKEMON
#define P_FAMILY_PATRAT                  P_GEN_5_POKEMON
#define P_FAMILY_LILLIPUP                P_GEN_5_POKEMON
#define P_FAMILY_PURRLOIN                P_GEN_5_POKEMON
#define P_FAMILY_PANSAGE                 P_GEN_5_POKEMON
#define P_FAMILY_PANSEAR                 P_GEN_5_POKEMON
#define P_FAMILY_PANPOUR                 P_GEN_5_POKEMON
#define P_FAMILY_MUNNA                   P_GEN_5_POKEMON
#define P_FAMILY_PIDOVE                  P_GEN_5_POKEMON
#define P_FAMILY_BLITZLE                 P_GEN_5_POKEMON
#define P_FAMILY_ROGGENROLA              P_GEN_5_POKEMON
#define P_FAMILY_WOOBAT                  P_GEN_5_POKEMON
#define P_FAMILY_DRILBUR                 P_GEN_5_POKEMON
#define P_FAMILY_AUDINO                  P_GEN_5_POKEMON
#define P_FAMILY_TIMBURR                 P_GEN_5_POKEMON
#define P_FAMILY_TYMPOLE                 P_GEN_5_POKEMON
#define P_FAMILY_THROH                   P_GEN_5_POKEMON
#define P_FAMILY_SAWK                    P_GEN_5_POKEMON
#define P_FAMILY_SEWADDLE                P_GEN_5_POKEMON
#define P_FAMILY_VENIPEDE                P_GEN_5_POKEMON
#define P_FAMILY_COTTONEE                P_GEN_5_POKEMON
#define P_FAMILY_PETILIL                 P_GEN_5_POKEMON
#define P_FAMILY_BASCULIN                P_GEN_5_POKEMON
#define P_FAMILY_SANDILE                 P_GEN_5_POKEMON
#define P_FAMILY_DARUMAKA                P_GEN_5_POKEMON
#define P_FAMILY_MARACTUS                P_GEN_5_POKEMON
#define P_FAMILY_DWEBBLE                 P_GEN_5_POKEMON
#define P_FAMILY_SCRAGGY                 P_GEN_5_POKEMON
#define P_FAMILY_SIGILYPH                P_GEN_5_POKEMON
#define P_FAMILY_YAMASK                  P_GEN_5_POKEMON
#define P_FAMILY_TIRTOUGA                P_GEN_5_POKEMON
#define P_FAMILY_ARCHEN                  P_GEN_5_POKEMON
#define P_FAMILY_TRUBBISH                P_GEN_5_POKEMON
#define P_FAMILY_ZORUA                   P_GEN_5_POKEMON
#define P_FAMILY_MINCCINO                P_GEN_5_POKEMON
#define P_FAMILY_GOTHITA                 P_GEN_5_POKEMON
#define P_FAMILY_SOLOSIS                 P_GEN_5_POKEMON
#define P_FAMILY_DUCKLETT                P_GEN_5_POKEMON
#define P_FAMILY_VANILLITE               P_GEN_5_POKEMON
#define P_FAMILY_DEERLING                P_GEN_5_POKEMON
#define P_FAMILY_EMOLGA                  P_GEN_5_POKEMON
#define P_FAMILY_KARRABLAST              P_GEN_5_POKEMON
#define P_FAMILY_FOONGUS                 P_GEN_5_POKEMON
#define P_FAMILY_FRILLISH                P_GEN_5_POKEMON
#define P_FAMILY_ALOMOMOLA               P_GEN_5_POKEMON
#define P_FAMILY_JOLTIK                  P_GEN_5_POKEMON
#define P_FAMILY_FERROSEED               P_GEN_5_POKEMON
#define P_FAMILY_KLINK                   P_GEN_5_POKEMON
#define P_FAMILY_TYNAMO                  P_GEN_5_POKEMON
#define P_FAMILY_ELGYEM                  P_GEN_5_POKEMON
#define P_FAMILY_LITWICK                 P_GEN_5_POKEMON
#define P_FAMILY_AXEW                    P_GEN_5_POKEMON
#define P_FAMILY_CUBCHOO                 P_GEN_5_POKEMON
#define P_FAMILY_CRYOGONAL               P_GEN_5_POKEMON
#define P_FAMILY_SHELMET                 P_GEN_5_POKEMON
#define P_FAMILY_STUNFISK                P_GEN_5_POKEMON
#define P_FAMILY_MIENFOO                 P_GEN_5_POKEMON
#define P_FAMILY_DRUDDIGON               P_GEN_5_POKEMON
#define P_FAMILY_GOLETT                  P_GEN_5_POKEMON
#define P_FAMILY_PAWNIARD                P_GEN_5_POKEMON
#define P_FAMILY_BOUFFALANT              P_GEN_5_POKEMON
#define P_FAMILY_RUFFLET                 P_GEN_5_POKEMON
#define P_FAMILY_VULLABY                 P_GEN_5_POKEMON
#define P_FAMILY_HEATMOR                 P_GEN_5_POKEMON
#define P_FAMILY_DURANT                  P_GEN_5_POKEMON
#define P_FAMILY_DEINO                   P_GEN_5_POKEMON
#define P_FAMILY_LARVESTA                P_GEN_5_POKEMON
#define P_FAMILY_COBALION                P_GEN_5_POKEMON
#define P_FAMILY_TERRAKION               P_GEN_5_POKEMON
#define P_FAMILY_VIRIZION                P_GEN_5_POKEMON
#define P_FAMILY_TORNADUS                P_GEN_5_POKEMON
#define P_FAMILY_THUNDURUS               P_GEN_5_POKEMON
#define P_FAMILY_RESHIRAM                P_GEN_5_POKEMON
#define P_FAMILY_ZEKROM                  P_GEN_5_POKEMON
#define P_FAMILY_LANDORUS                P_GEN_5_POKEMON
#define P_FAMILY_KYUREM                  P_GEN_5_POKEMON
#define P_FAMILY_KELDEO                  P_GEN_5_POKEMON
#define P_FAMILY_MELOETTA                P_GEN_5_POKEMON
#define P_FAMILY_GENESECT                P_GEN_5_POKEMON

#define P_FAMILY_CHESPIN                 P_GEN_6_POKEMON
#define P_FAMILY_FENNEKIN                P_GEN_6_POKEMON
#define P_FAMILY_FROAKIE                 P_GEN_6_POKEMON
#define P_FAMILY_BUNNELBY                P_GEN_6_POKEMON
#define P_FAMILY_FLETCHLING              P_GEN_6_POKEMON
#define P_FAMILY_SCATTERBUG              P_GEN_6_POKEMON
#define P_FAMILY_LITLEO                  P_GEN_6_POKEMON
#define P_FAMILY_FLABEBE                 P_GEN_6_POKEMON
#define P_FAMILY_SKIDDO                  P_GEN_6_POKEMON
#define P_FAMILY_PANCHAM                 P_GEN_6_POKEMON
#define P_FAMILY_FURFROU                 P_GEN_6_POKEMON
#define P_FAMILY_ESPURR                  P_GEN_6_POKEMON
#define P_FAMILY_HONEDGE                 P_GEN_6_POKEMON
#define P_FAMILY_SPRITZEE                P_GEN_6_POKEMON
#define P_FAMILY_SWIRLIX                 P_GEN_6_POKEMON
#define P_FAMILY_INKAY                   P_GEN_6_POKEMON
#define P_FAMILY_BINACLE                 P_GEN_6_POKEMON
#define P_FAMILY_SKRELP                  P_GEN_6_POKEMON
#define P_FAMILY_CLAUNCHER               P_GEN_6_POKEMON
#define P_FAMILY_HELIOPTILE              P_GEN_6_POKEMON
#define P_FAMILY_TYRUNT                  P_GEN_6_POKEMON
#define P_FAMILY_AMAURA                  P_GEN_6_POKEMON
#define P_FAMILY_HAWLUCHA                P_GEN_6_POKEMON
#define P_FAMILY_DEDENNE                 P_GEN_6_POKEMON
#define P_FAMILY_CARBINK                 P_GEN_6_POKEMON
#define P_FAMILY_GOOMY                   P_GEN_6_POKEMON
#define P_FAMILY_KLEFKI                  P_GEN_6_POKEMON
#define P_FAMILY_PHANTUMP                P_GEN_6_POKEMON
#define P_FAMILY_PUMPKABOO               P_GEN_6_POKEMON
#define P_FAMILY_BERGMITE                P_GEN_6_POKEMON
#define P_FAMILY_NOIBAT                  P_GEN_6_POKEMON
#define P_FAMILY_XERNEAS                 P_GEN_6_POKEMON
#define P_FAMILY_YVELTAL                 P_GEN_6_POKEMON
#define P_FAMILY_ZYGARDE                 P_GEN_6_POKEMON
#define P_FAMILY_DIANCIE                 P_GEN_6_POKEMON
#define P_FAMILY_HOOPA                   P_GEN_6_POKEMON
#define P_FAMILY_VOLCANION               P_GEN_6_POKEMON

#define P_FAMILY_ROWLET                  P_GEN_7_POKEMON
#define P_FAMILY_LITTEN                  P_GEN_7_POKEMON
#define P_FAMILY_POPPLIO                 P_GEN_7_POKEMON
#define P_FAMILY_PIKIPEK                 P_GEN_7_POKEMON
#define P_FAMILY_YUNGOOS                 P_GEN_7_POKEMON
#define P_FAMILY_GRUBBIN                 P_GEN_7_POKEMON
#define P_FAMILY_CRABRAWLER              P_GEN_7_POKEMON
#define P_FAMILY_ORICORIO                P_GEN_7_POKEMON
#define P_FAMILY_CUTIEFLY                P_GEN_7_POKEMON
#define P_FAMILY_ROCKRUFF                P_GEN_7_POKEMON
#define P_FAMILY_WISHIWASHI              P_GEN_7_POKEMON
#define P_FAMILY_MAREANIE                P_GEN_7_POKEMON
#define P_FAMILY_MUDBRAY                 P_GEN_7_POKEMON
#define P_FAMILY_DEWPIDER                P_GEN_7_POKEMON
#define P_FAMILY_FOMANTIS                P_GEN_7_POKEMON
#define P_FAMILY_MORELULL                P_GEN_7_POKEMON
#define P_FAMILY_SALANDIT                P_GEN_7_POKEMON
#define P_FAMILY_STUFFUL                 P_GEN_7_POKEMON
#define P_FAMILY_BOUNSWEET               P_GEN_7_POKEMON
#define P_FAMILY_COMFEY                  P_GEN_7_POKEMON
#define P_FAMILY_ORANGURU                P_GEN_7_POKEMON
#define P_FAMILY_PASSIMIAN               P_GEN_7_POKEMON
#define P_FAMILY_WIMPOD                  P_GEN_7_POKEMON
#define P_FAMILY_SANDYGAST               P_GEN_7_POKEMON
#define P_FAMILY_PYUKUMUKU               P_GEN_7_POKEMON
#define P_FAMILY_TYPE_NULL               P_GEN_7_POKEMON
#define P_FAMILY_MINIOR                  P_GEN_7_POKEMON
#define P_FAMILY_KOMALA                  P_GEN_7_POKEMON
#define P_FAMILY_TURTONATOR              P_GEN_7_POKEMON
#define P_FAMILY_TOGEDEMARU              P_GEN_7_POKEMON
#define P_FAMILY_MIMIKYU                 P_GEN_7_POKEMON
#define P_FAMILY_BRUXISH                 P_GEN_7_POKEMON
#define P_FAMILY_DRAMPA                  P_GEN_7_POKEMON
#define P_FAMILY_DHELMISE                P_GEN_7_POKEMON
#define P_FAMILY_JANGMO_O                P_GEN_7_POKEMON
#define P_FAMILY_TAPU_KOKO               P_GEN_7_POKEMON
#define P_FAMILY_TAPU_LELE               P_GEN_7_POKEMON
#define P_FAMILY_TAPU_BULU               P_GEN_7_POKEMON
#define P_FAMILY_TAPU_FINI               P_GEN_7_POKEMON
#define P_FAMILY_COSMOG                  P_GEN_7_POKEMON
#define P_FAMILY_NIHILEGO                P_GEN_7_POKEMON
#define P_FAMILY_BUZZWOLE                P_GEN_7_POKEMON
#define P_FAMILY_PHEROMOSA               P_GEN_7_POKEMON
#define P_FAMILY_XURKITREE               P_GEN_7_POKEMON
#define P_FAMILY_CELESTEELA              P_GEN_7_POKEMON
#define P_FAMILY_KARTANA                 P_GEN_7_POKEMON
#define P_FAMILY_GUZZLORD                P_GEN_7_POKEMON
#define P_FAMILY_NECROZMA                P_GEN_7_POKEMON
#define P_FAMILY_MAGEARNA                P_GEN_7_POKEMON
#define P_FAMILY_MARSHADOW               P_GEN_7_POKEMON
#define P_FAMILY_POIPOLE                 P_GEN_7_POKEMON
#define P_FAMILY_STAKATAKA               P_GEN_7_POKEMON
#define P_FAMILY_BLACEPHALON             P_GEN_7_POKEMON
#define P_FAMILY_ZERAORA                 P_GEN_7_POKEMON
#define P_FAMILY_MELTAN                  P_GEN_7_POKEMON

#define P_FAMILY_GROOKEY                 P_GEN_8_POKEMON
#define P_FAMILY_SCORBUNNY               P_GEN_8_POKEMON
#define P_FAMILY_SOBBLE                  P_GEN_8_POKEMON
#define P_FAMILY_SKWOVET                 P_GEN_8_POKEMON
#define P_FAMILY_ROOKIDEE                P_GEN_8_POKEMON
#define P_FAMILY_BLIPBUG                 P_GEN_8_POKEMON
#define P_FAMILY_NICKIT                  P_GEN_8_POKEMON
#define P_FAMILY_GOSSIFLEUR              P_GEN_8_POKEMON
#define P_FAMILY_WOOLOO                  P_GEN_8_POKEMON
#define P_FAMILY_CHEWTLE                 P_GEN_8_POKEMON
#define P_FAMILY_YAMPER                  P_GEN_8_POKEMON
#define P_FAMILY_ROLYCOLY                P_GEN_8_POKEMON
#define P_FAMILY_APPLIN                  P_GEN_8_POKEMON
#define P_FAMILY_SILICOBRA               P_GEN_8_POKEMON
#define P_FAMILY_CRAMORANT               P_GEN_8_POKEMON
#define P_FAMILY_ARROKUDA                P_GEN_8_POKEMON
#define P_FAMILY_TOXEL                   P_GEN_8_POKEMON
#define P_FAMILY_SIZZLIPEDE              P_GEN_8_POKEMON
#define P_FAMILY_CLOBBOPUS               P_GEN_8_POKEMON
#define P_FAMILY_SINISTEA                P_GEN_8_POKEMON
#define P_FAMILY_HATENNA                 P_GEN_8_POKEMON
#define P_FAMILY_IMPIDIMP                P_GEN_8_POKEMON
#define P_FAMILY_MILCERY                 P_GEN_8_POKEMON
#define P_FAMILY_FALINKS                 P_GEN_8_POKEMON
#define P_FAMILY_PINCURCHIN              P_GEN_8_POKEMON
#define P_FAMILY_SNOM                    P_GEN_8_POKEMON
#define P_FAMILY_STONJOURNER             P_GEN_8_POKEMON
#define P_FAMILY_EISCUE                  P_GEN_8_POKEMON
#define P_FAMILY_INDEEDEE                P_GEN_8_POKEMON
#define P_FAMILY_MORPEKO                 P_GEN_8_POKEMON
#define P_FAMILY_CUFANT                  P_GEN_8_POKEMON
#define P_FAMILY_DRACOZOLT               P_GEN_8_POKEMON
#define P_FAMILY_ARCTOZOLT               P_GEN_8_POKEMON
#define P_FAMILY_DRACOVISH               P_GEN_8_POKEMON
#define P_FAMILY_ARCTOVISH               P_GEN_8_POKEMON
#define P_FAMILY_DURALUDON               P_GEN_8_POKEMON
#define P_FAMILY_DREEPY                  P_GEN_8_POKEMON
#define P_FAMILY_ZACIAN                  P_GEN_8_POKEMON
#define P_FAMILY_ZAMAZENTA               P_GEN_8_POKEMON
#define P_FAMILY_ETERNATUS               P_GEN_8_POKEMON
#define P_FAMILY_KUBFU                   P_GEN_8_POKEMON
#define P_FAMILY_ZARUDE                  P_GEN_8_POKEMON
#define P_FAMILY_REGIELEKI               P_GEN_8_POKEMON
#define P_FAMILY_REGIDRAGO               P_GEN_8_POKEMON
#define P_FAMILY_GLASTRIER               P_GEN_8_POKEMON
#define P_FAMILY_SPECTRIER               P_GEN_8_POKEMON
#define P_FAMILY_CALYREX                 P_GEN_8_POKEMON
#define P_FAMILY_ENAMORUS                P_GEN_8_POKEMON

#define P_FAMILY_SPRIGATITO              P_GEN_9_POKEMON
#define P_FAMILY_FUECOCO                 P_GEN_9_POKEMON
#define P_FAMILY_QUAXLY                  P_GEN_9_POKEMON
#define P_FAMILY_LECHONK                 P_GEN_9_POKEMON
#define P_FAMILY_TAROUNTULA              P_GEN_9_POKEMON
#define P_FAMILY_NYMBLE                  P_GEN_9_POKEMON
#define P_FAMILY_PAWMI                   P_GEN_9_POKEMON
#define P_FAMILY_TANDEMAUS               P_GEN_9_POKEMON
#define P_FAMILY_FIDOUGH                 P_GEN_9_POKEMON
#define P_FAMILY_SMOLIV                  P_GEN_9_POKEMON
#define P_FAMILY_SQUAWKABILLY            P_GEN_9_POKEMON
#define P_FAMILY_NACLI                   P_GEN_9_POKEMON
#define P_FAMILY_CHARCADET               P_GEN_9_POKEMON
#define P_FAMILY_TADBULB                 P_GEN_9_POKEMON
#define P_FAMILY_WATTREL                 P_GEN_9_POKEMON
#define P_FAMILY_MASCHIFF                P_GEN_9_POKEMON
#define P_FAMILY_SHROODLE                P_GEN_9_POKEMON
#define P_FAMILY_BRAMBLIN                P_GEN_9_POKEMON
#define P_FAMILY_TOEDSCOOL               P_GEN_9_POKEMON
#define P_FAMILY_KLAWF                   P_GEN_9_POKEMON
#define P_FAMILY_CAPSAKID                P_GEN_9_POKEMON
#define P_FAMILY_RELLOR                  P_GEN_9_POKEMON
#define P_FAMILY_FLITTLE                 P_GEN_9_POKEMON
#define P_FAMILY_TINKATINK               P_GEN_9_POKEMON
#define P_FAMILY_WIGLETT                 P_GEN_9_POKEMON
#define P_FAMILY_BOMBIRDIER              P_GEN_9_POKEMON
#define P_FAMILY_FINIZEN                 P_GEN_9_POKEMON
#define P_FAMILY_VAROOM                  P_GEN_9_POKEMON
#define P_FAMILY_CYCLIZAR                P_GEN_9_POKEMON
#define P_FAMILY_ORTHWORM                P_GEN_9_POKEMON
#define P_FAMILY_GLIMMET                 P_GEN_9_POKEMON
#define P_FAMILY_GREAVARD                P_GEN_9_POKEMON
#define P_FAMILY_FLAMIGO                 P_GEN_9_POKEMON
#define P_FAMILY_CETODDLE                P_GEN_9_POKEMON
#define P_FAMILY_VELUZA                  P_GEN_9_POKEMON
#define P_FAMILY_DONDOZO                 P_GEN_9_POKEMON
#define P_FAMILY_TATSUGIRI               P_GEN_9_POKEMON
#define P_FAMILY_GREAT_TUSK              P_GEN_9_POKEMON
#define P_FAMILY_SCREAM_TAIL             P_GEN_9_POKEMON
#define P_FAMILY_BRUTE_BONNET            P_GEN_9_POKEMON
#define P_FAMILY_FLUTTER_MANE            P_GEN_9_POKEMON
#define P_FAMILY_SLITHER_WING            P_GEN_9_POKEMON
#define P_FAMILY_SANDY_SHOCKS            P_GEN_9_POKEMON
#define P_FAMILY_IRON_TREADS             P_GEN_9_POKEMON
#define P_FAMILY_IRON_BUNDLE             P_GEN_9_POKEMON
#define P_FAMILY_IRON_HANDS              P_GEN_9_POKEMON
#define P_FAMILY_IRON_JUGULIS            P_GEN_9_POKEMON
#define P_FAMILY_IRON_MOTH               P_GEN_9_POKEMON
#define P_FAMILY_IRON_THORNS             P_GEN_9_POKEMON
#define P_FAMILY_FRIGIBAX                P_GEN_9_POKEMON
#define P_FAMILY_GIMMIGHOUL              P_GEN_9_POKEMON
#define P_FAMILY_WO_CHIEN                P_GEN_9_POKEMON
#define P_FAMILY_CHIEN_PAO               P_GEN_9_POKEMON
#define P_FAMILY_TING_LU                 P_GEN_9_POKEMON
#define P_FAMILY_CHI_YU                  P_GEN_9_POKEMON
#define P_FAMILY_ROARING_MOON            P_GEN_9_POKEMON
#define P_FAMILY_IRON_VALIANT            P_GEN_9_POKEMON
#define P_FAMILY_KORAIDON                P_GEN_9_POKEMON
#define P_FAMILY_MIRAIDON                P_GEN_9_POKEMON
#define P_FAMILY_WALKING_WAKE            P_GEN_9_POKEMON
#define P_FAMILY_IRON_LEAVES             P_GEN_9_POKEMON
#define P_FAMILY_POLTCHAGEIST            P_GEN_9_POKEMON
#define P_FAMILY_SINISTCHA               P_GEN_9_POKEMON
#define P_FAMILY_OKIDOGI                 P_GEN_9_POKEMON
#define P_FAMILY_MUNKIDORI               P_GEN_9_POKEMON
#define P_FAMILY_FEZANDIPITI             P_GEN_9_POKEMON
#define P_FAMILY_OGERPON                 P_GEN_9_POKEMON
#define P_FAMILY_GOUGING_FIRE            P_GEN_9_POKEMON
#define P_FAMILY_RAGING_BOLT             P_GEN_9_POKEMON
#define P_FAMILY_IRON_BOULDER            P_GEN_9_POKEMON
#define P_FAMILY_IRON_CROWN              P_GEN_9_POKEMON
#define P_FAMILY_TERAPAGOS               P_GEN_9_POKEMON
#define P_FAMILY_PECHARUNT               P_GEN_9_POKEMON

#endif // GUARD_CONFIG_SPECIES_ENABLED_H
```

## summary_screen

[Source header](../engine/include/config/summary_screen.h)

```c
#ifndef GUARD_CONFIG_SUMMARY_SCREEN_H
#define GUARD_CONFIG_SUMMARY_SCREEN_H

// Settings
#define P_SUMMARY_SCREEN_NATURE_COLORS   TRUE   // If TRUE, nature-based stat boosts and reductions will be red and blue in the summary screen.
#define P_SUMMARY_SCREEN_RENAME          TRUE   // If TRUE, an option to change Pokémon nicknames replaces the cancel prompt on the summary screen info page.

// IV/EV settings
#define P_SUMMARY_SCREEN_IV_EV_INFO      TRUE // If TRUE, will allow player to cycle through the Stats, IVs, and EVs in the summary screen skills page.
#define P_SUMMARY_SCREEN_IV_EV_BOX_ONLY  FALSE  // If TRUE, will allow player to cycle through the Stats, IVs, and EVs in the summary screen skills page, but only in the PC storage box.
#define P_SUMMARY_SCREEN_IV_HYPERTRAIN   TRUE   // If TRUE, stats that have been hyper trained will show as 31/S when viewing them in the summary screen
#define P_SUMMARY_SCREEN_IV_EV_TILESET   FALSE  // If TRUE, loads an alternate tileset to allow changing the "STATS" label in the summary screen skills page. Note: if it's still loading the alternate tileset after changing this and recompiling, you may need a `make clean` before compilation.
#define P_SUMMARY_SCREEN_IV_EV_VALUES    FALSE  // If TRUE, will show the actual IV value instead of the letter grade.
/*
LETTER GRADE GUIDE:

    F = 0
    D = 1 - 15
    C = 16 - 25
    B = 26 - 29
    A = 30
    S = 31

Info taken from https://bulbapedia.bulbagarden.net/wiki/Stats_judge.
*/
#define P_SUMMARY_SCREEN_IV_ONLY         FALSE  // If TRUE, will only show IV info in the summary screen.
#define P_SUMMARY_SCREEN_EV_ONLY         FALSE  // If TRUE, will only show EV info in the summary screen.

// IV/EV flags
#define P_FLAG_SUMMARY_SCREEN_IV_EV_INFO 0      // If this flag is set, will allow player to cycle through the Stats, IVs, and EVs in the summary screen skills page. Note: if P_SUMMARY_SCREEN_IV_EV_INFO is TRUE, this flag does nothing.

// Move Relearner settings
#define P_ENABLE_MOVE_RELEARNERS         FALSE   // If TRUE, it enables move relearners for egg, TM and tutor. (see below for specific configs /flags)
#define P_SORT_MOVES                     TRUE // If TRUE, sorts all moves alphabetically in the relearner's list.

// Level up Relearner
#define P_PRE_EVO_MOVES                  FALSE   // If TRUE, it enables the Pokémon to learn moves from it's pre evolution.
#define P_ENABLE_ALL_LEVEL_UP_MOVES      FALSE   // If TRUE, it enables the Pokémon to learn all level up moves, regardless of its level.

// TM Relearner
#define P_TM_MOVES_RELEARNER             FALSE   // If TRUE, enables machine move relearner.
#define P_ENABLE_ALL_TM_MOVES            FALSE   // If TRUE, it enables the Pokémon to learn all TMs its compatible with, regardless of it being in the bag.

// Relearner flags - Redundant if P_ENABLE_MOVE_RELEARNERS is TRUE, but still added here incase you don't want all relearners unlocked at the same time.
// To use the following features in scripting, replace the 0s with the flag ID you're assigning it to.
// Eg: Replace with FLAG_UNUSED_0x264 so you can use that flag to toggle the feature.
#define P_FLAG_EGG_MOVES                 0       // If this flag is set, enables egg move relearner.
#define P_FLAG_TUTOR_MOVES               0       // If this flag is set, enables tutor move relearner.

// Move Relearner summary screen
#define P_SUMMARY_SCREEN_MOVE_RELEARNER  FALSE // If TRUE, shows an option for Pokémon to relearn moves on the summary screen moves page.
#define P_SUMMARY_MOVE_RELEARNER_FULL_PP TRUE   // If TRUE, the move relearner in the summary screen restores relearned moves' PP to full.

#endif // GUARD_CONFIG_SUMMARY_SCREEN_H
```

## test

[Source header](../engine/include/config/test.h)

```c
#ifndef GUARD_CONFIG_TEST_H
#define GUARD_CONFIG_TEST_H

#undef POKEMON_NAME_LENGTH
#define POKEMON_NAME_LENGTH 12

#undef P_MEGA_EVOLUTIONS
#define P_MEGA_EVOLUTIONS                TRUE
#undef P_PRIMAL_REVERSIONS
#define P_PRIMAL_REVERSIONS              TRUE
#undef P_ULTRA_BURST_FORMS
#define P_ULTRA_BURST_FORMS              TRUE
#undef P_GIGANTAMAX_FORMS
#define P_GIGANTAMAX_FORMS               TRUE
#undef P_TERA_FORMS
#define P_TERA_FORMS                     TRUE
#undef P_FUSION_FORMS
#define P_FUSION_FORMS                   TRUE
#undef P_ALOLAN_FORMS
#define P_ALOLAN_FORMS                   TRUE
#undef P_GALARIAN_FORMS
#define P_GALARIAN_FORMS                 TRUE
#undef P_HISUIAN_FORMS
#define P_HISUIAN_FORMS                  TRUE
#undef P_PALDEAN_FORMS
#define P_PALDEAN_FORMS                  TRUE
#undef P_PIKACHU_EXTRA_FORMS
#define P_PIKACHU_EXTRA_FORMS            TRUE
#undef P_COSPLAY_PIKACHU_FORMS
#define P_COSPLAY_PIKACHU_FORMS          TRUE
#undef P_CAP_PIKACHU_FORMS
#define P_CAP_PIKACHU_FORMS              TRUE
#undef P_GEN_2_CROSS_EVOS
#define P_GEN_2_CROSS_EVOS               TRUE
#undef P_GEN_3_CROSS_EVOS
#define P_GEN_3_CROSS_EVOS               TRUE
#undef P_GEN_4_CROSS_EVOS
#define P_GEN_4_CROSS_EVOS               TRUE
#undef P_GEN_6_CROSS_EVOS
#define P_GEN_6_CROSS_EVOS               TRUE
#undef P_GEN_8_CROSS_EVOS
#define P_GEN_8_CROSS_EVOS               TRUE
#undef P_GEN_9_CROSS_EVOS
#define P_GEN_9_CROSS_EVOS               TRUE

#undef P_FAMILY_BULBASAUR
#define P_FAMILY_BULBASAUR               TRUE
#undef P_FAMILY_CHARMANDER
#define P_FAMILY_CHARMANDER              TRUE
#undef P_FAMILY_SQUIRTLE
#define P_FAMILY_SQUIRTLE                TRUE
#undef P_FAMILY_CATERPIE
#define P_FAMILY_CATERPIE                TRUE
#undef P_FAMILY_WEEDLE
#define P_FAMILY_WEEDLE                  TRUE
#undef P_FAMILY_PIDGEY
#define P_FAMILY_PIDGEY                  TRUE
#undef P_FAMILY_RATTATA
#define P_FAMILY_RATTATA                 TRUE
#undef P_FAMILY_SPEAROW
#define P_FAMILY_SPEAROW                 TRUE
#undef P_FAMILY_EKANS
#define P_FAMILY_EKANS                   TRUE
#undef P_FAMILY_PIKACHU
#define P_FAMILY_PIKACHU                 TRUE
#undef P_FAMILY_SANDSHREW
#define P_FAMILY_SANDSHREW               TRUE
#undef P_FAMILY_NIDORAN
#define P_FAMILY_NIDORAN                 TRUE
#undef P_FAMILY_CLEFAIRY
#define P_FAMILY_CLEFAIRY                TRUE
#undef P_FAMILY_VULPIX
#define P_FAMILY_VULPIX                  TRUE
#undef P_FAMILY_JIGGLYPUFF
#define P_FAMILY_JIGGLYPUFF              TRUE
#undef P_FAMILY_ZUBAT
#define P_FAMILY_ZUBAT                   TRUE
#undef P_FAMILY_ODDISH
#define P_FAMILY_ODDISH                  TRUE
#undef P_FAMILY_PARAS
#define P_FAMILY_PARAS                   TRUE
#undef P_FAMILY_VENONAT
#define P_FAMILY_VENONAT                 TRUE
#undef P_FAMILY_DIGLETT
#define P_FAMILY_DIGLETT                 TRUE
#undef P_FAMILY_MEOWTH
#define P_FAMILY_MEOWTH                  TRUE
#undef P_FAMILY_PSYDUCK
#define P_FAMILY_PSYDUCK                 TRUE
#undef P_FAMILY_MANKEY
#define P_FAMILY_MANKEY                  TRUE
#undef P_FAMILY_GROWLITHE
#define P_FAMILY_GROWLITHE               TRUE
#undef P_FAMILY_POLIWAG
#define P_FAMILY_POLIWAG                 TRUE
#undef P_FAMILY_ABRA
#define P_FAMILY_ABRA                    TRUE
#undef P_FAMILY_MACHOP
#define P_FAMILY_MACHOP                  TRUE
#undef P_FAMILY_BELLSPROUT
#define P_FAMILY_BELLSPROUT              TRUE
#undef P_FAMILY_TENTACOOL
#define P_FAMILY_TENTACOOL               TRUE
#undef P_FAMILY_GEODUDE
#define P_FAMILY_GEODUDE                 TRUE
#undef P_FAMILY_PONYTA
#define P_FAMILY_PONYTA                  TRUE
#undef P_FAMILY_SLOWPOKE
#define P_FAMILY_SLOWPOKE                TRUE
#undef P_FAMILY_MAGNEMITE
#define P_FAMILY_MAGNEMITE               TRUE
#undef P_FAMILY_FARFETCHD
#define P_FAMILY_FARFETCHD               TRUE
#undef P_FAMILY_DODUO
#define P_FAMILY_DODUO                   TRUE
#undef P_FAMILY_SEEL
#define P_FAMILY_SEEL                    TRUE
#undef P_FAMILY_GRIMER
#define P_FAMILY_GRIMER                  TRUE
#undef P_FAMILY_SHELLDER
#define P_FAMILY_SHELLDER                TRUE
#undef P_FAMILY_GASTLY
#define P_FAMILY_GASTLY                  TRUE
#undef P_FAMILY_ONIX
#define P_FAMILY_ONIX                    TRUE
#undef P_FAMILY_DROWZEE
#define P_FAMILY_DROWZEE                 TRUE
#undef P_FAMILY_KRABBY
#define P_FAMILY_KRABBY                  TRUE
#undef P_FAMILY_VOLTORB
#define P_FAMILY_VOLTORB                 TRUE
#undef P_FAMILY_EXEGGCUTE
#define P_FAMILY_EXEGGCUTE               TRUE
#undef P_FAMILY_CUBONE
#define P_FAMILY_CUBONE                  TRUE
#undef P_FAMILY_HITMONS
#define P_FAMILY_HITMONS                 TRUE
#undef P_FAMILY_LICKITUNG
#define P_FAMILY_LICKITUNG               TRUE
#undef P_FAMILY_KOFFING
#define P_FAMILY_KOFFING                 TRUE
#undef P_FAMILY_RHYHORN
#define P_FAMILY_RHYHORN                 TRUE
#undef P_FAMILY_CHANSEY
#define P_FAMILY_CHANSEY                 TRUE
#undef P_FAMILY_TANGELA
#define P_FAMILY_TANGELA                 TRUE
#undef P_FAMILY_KANGASKHAN
#define P_FAMILY_KANGASKHAN              TRUE
#undef P_FAMILY_HORSEA
#define P_FAMILY_HORSEA                  TRUE
#undef P_FAMILY_GOLDEEN
#define P_FAMILY_GOLDEEN                 TRUE
#undef P_FAMILY_STARYU
#define P_FAMILY_STARYU                  TRUE
#undef P_FAMILY_MR_MIME
#define P_FAMILY_MR_MIME                 TRUE
#undef P_FAMILY_SCYTHER
#define P_FAMILY_SCYTHER                 TRUE
#undef P_FAMILY_JYNX
#define P_FAMILY_JYNX                    TRUE
#undef P_FAMILY_ELECTABUZZ
#define P_FAMILY_ELECTABUZZ              TRUE
#undef P_FAMILY_MAGMAR
#define P_FAMILY_MAGMAR                  TRUE
#undef P_FAMILY_PINSIR
#define P_FAMILY_PINSIR                  TRUE
#undef P_FAMILY_TAUROS
#define P_FAMILY_TAUROS                  TRUE
#undef P_FAMILY_MAGIKARP
#define P_FAMILY_MAGIKARP                TRUE
#undef P_FAMILY_LAPRAS
#define P_FAMILY_LAPRAS                  TRUE
#undef P_FAMILY_DITTO
#define P_FAMILY_DITTO                   TRUE
#undef P_FAMILY_EEVEE
#define P_FAMILY_EEVEE                   TRUE
#undef P_FAMILY_PORYGON
#define P_FAMILY_PORYGON                 TRUE
#undef P_FAMILY_OMANYTE
#define P_FAMILY_OMANYTE                 TRUE
#undef P_FAMILY_KABUTO
#define P_FAMILY_KABUTO                  TRUE
#undef P_FAMILY_AERODACTYL
#define P_FAMILY_AERODACTYL              TRUE
#undef P_FAMILY_SNORLAX
#define P_FAMILY_SNORLAX                 TRUE
#undef P_FAMILY_ARTICUNO
#define P_FAMILY_ARTICUNO                TRUE
#undef P_FAMILY_ZAPDOS
#define P_FAMILY_ZAPDOS                  TRUE
#undef P_FAMILY_MOLTRES
#define P_FAMILY_MOLTRES                 TRUE
#undef P_FAMILY_DRATINI
#define P_FAMILY_DRATINI                 TRUE
#undef P_FAMILY_MEWTWO
#define P_FAMILY_MEWTWO                  TRUE
#undef P_FAMILY_MEW
#define P_FAMILY_MEW                     TRUE

#undef P_FAMILY_CHIKORITA
#define P_FAMILY_CHIKORITA               TRUE
#undef P_FAMILY_CYNDAQUIL
#define P_FAMILY_CYNDAQUIL               TRUE
#undef P_FAMILY_TOTODILE
#define P_FAMILY_TOTODILE                TRUE
#undef P_FAMILY_SENTRET
#define P_FAMILY_SENTRET                 TRUE
#undef P_FAMILY_HOOTHOOT
#define P_FAMILY_HOOTHOOT                TRUE
#undef P_FAMILY_LEDYBA
#define P_FAMILY_LEDYBA                  TRUE
#undef P_FAMILY_SPINARAK
#define P_FAMILY_SPINARAK                TRUE
#undef P_FAMILY_CHINCHOU
#define P_FAMILY_CHINCHOU                TRUE
#undef P_FAMILY_TOGEPI
#define P_FAMILY_TOGEPI                  TRUE
#undef P_FAMILY_NATU
#define P_FAMILY_NATU                    TRUE
#undef P_FAMILY_MAREEP
#define P_FAMILY_MAREEP                  TRUE
#undef P_FAMILY_MARILL
#define P_FAMILY_MARILL                  TRUE
#undef P_FAMILY_SUDOWOODO
#define P_FAMILY_SUDOWOODO               TRUE
#undef P_FAMILY_HOPPIP
#define P_FAMILY_HOPPIP                  TRUE
#undef P_FAMILY_AIPOM
#define P_FAMILY_AIPOM                   TRUE
#undef P_FAMILY_SUNKERN
#define P_FAMILY_SUNKERN                 TRUE
#undef P_FAMILY_YANMA
#define P_FAMILY_YANMA                   TRUE
#undef P_FAMILY_WOOPER
#define P_FAMILY_WOOPER                  TRUE
#undef P_FAMILY_MURKROW
#define P_FAMILY_MURKROW                 TRUE
#undef P_FAMILY_MISDREAVUS
#define P_FAMILY_MISDREAVUS              TRUE
#undef P_FAMILY_UNOWN
#define P_FAMILY_UNOWN                   TRUE
#undef P_FAMILY_WOBBUFFET
#define P_FAMILY_WOBBUFFET               TRUE
#undef P_FAMILY_GIRAFARIG
#define P_FAMILY_GIRAFARIG               TRUE
#undef P_FAMILY_PINECO
#define P_FAMILY_PINECO                  TRUE
#undef P_FAMILY_DUNSPARCE
#define P_FAMILY_DUNSPARCE               TRUE
#undef P_FAMILY_GLIGAR
#define P_FAMILY_GLIGAR                  TRUE
#undef P_FAMILY_SNUBBULL
#define P_FAMILY_SNUBBULL                TRUE
#undef P_FAMILY_QWILFISH
#define P_FAMILY_QWILFISH                TRUE
#undef P_FAMILY_SHUCKLE
#define P_FAMILY_SHUCKLE                 TRUE
#undef P_FAMILY_HERACROSS
#define P_FAMILY_HERACROSS               TRUE
#undef P_FAMILY_SNEASEL
#define P_FAMILY_SNEASEL                 TRUE
#undef P_FAMILY_TEDDIURSA
#define P_FAMILY_TEDDIURSA               TRUE
#undef P_FAMILY_SLUGMA
#define P_FAMILY_SLUGMA                  TRUE
#undef P_FAMILY_SWINUB
#define P_FAMILY_SWINUB                  TRUE
#undef P_FAMILY_CORSOLA
#define P_FAMILY_CORSOLA                 TRUE
#undef P_FAMILY_REMORAID
#define P_FAMILY_REMORAID                TRUE
#undef P_FAMILY_DELIBIRD
#define P_FAMILY_DELIBIRD                TRUE
#undef P_FAMILY_MANTINE
#define P_FAMILY_MANTINE                 TRUE
#undef P_FAMILY_SKARMORY
#define P_FAMILY_SKARMORY                TRUE
#undef P_FAMILY_HOUNDOUR
#define P_FAMILY_HOUNDOUR                TRUE
#undef P_FAMILY_PHANPY
#define P_FAMILY_PHANPY                  TRUE
#undef P_FAMILY_STANTLER
#define P_FAMILY_STANTLER                TRUE
#undef P_FAMILY_SMEARGLE
#define P_FAMILY_SMEARGLE                TRUE
#undef P_FAMILY_MILTANK
#define P_FAMILY_MILTANK                 TRUE
#undef P_FAMILY_RAIKOU
#define P_FAMILY_RAIKOU                  TRUE
#undef P_FAMILY_ENTEI
#define P_FAMILY_ENTEI                   TRUE
#undef P_FAMILY_SUICUNE
#define P_FAMILY_SUICUNE                 TRUE
#undef P_FAMILY_LARVITAR
#define P_FAMILY_LARVITAR                TRUE
#undef P_FAMILY_LUGIA
#define P_FAMILY_LUGIA                   TRUE
#undef P_FAMILY_HO_OH
#define P_FAMILY_HO_OH                   TRUE
#undef P_FAMILY_CELEBI
#define P_FAMILY_CELEBI                  TRUE

#undef P_FAMILY_TREECKO
#define P_FAMILY_TREECKO                 TRUE
#undef P_FAMILY_TORCHIC
#define P_FAMILY_TORCHIC                 TRUE
#undef P_FAMILY_MUDKIP
#define P_FAMILY_MUDKIP                  TRUE
#undef P_FAMILY_POOCHYENA
#define P_FAMILY_POOCHYENA               TRUE
#undef P_FAMILY_ZIGZAGOON
#define P_FAMILY_ZIGZAGOON               TRUE
#undef P_FAMILY_WURMPLE
#define P_FAMILY_WURMPLE                 TRUE
#undef P_FAMILY_LOTAD
#define P_FAMILY_LOTAD                   TRUE
#undef P_FAMILY_SEEDOT
#define P_FAMILY_SEEDOT                  TRUE
#undef P_FAMILY_TAILLOW
#define P_FAMILY_TAILLOW                 TRUE
#undef P_FAMILY_WINGULL
#define P_FAMILY_WINGULL                 TRUE
#undef P_FAMILY_RALTS
#define P_FAMILY_RALTS                   TRUE
#undef P_FAMILY_SURSKIT
#define P_FAMILY_SURSKIT                 TRUE
#undef P_FAMILY_SHROOMISH
#define P_FAMILY_SHROOMISH               TRUE
#undef P_FAMILY_SLAKOTH
#define P_FAMILY_SLAKOTH                 TRUE
#undef P_FAMILY_NINCADA
#define P_FAMILY_NINCADA                 TRUE
#undef P_FAMILY_WHISMUR
#define P_FAMILY_WHISMUR                 TRUE
#undef P_FAMILY_MAKUHITA
#define P_FAMILY_MAKUHITA                TRUE
#undef P_FAMILY_NOSEPASS
#define P_FAMILY_NOSEPASS                TRUE
#undef P_FAMILY_SKITTY
#define P_FAMILY_SKITTY                  TRUE
#undef P_FAMILY_SABLEYE
#define P_FAMILY_SABLEYE                 TRUE
#undef P_FAMILY_MAWILE
#define P_FAMILY_MAWILE                  TRUE
#undef P_FAMILY_ARON
#define P_FAMILY_ARON                    TRUE
#undef P_FAMILY_MEDITITE
#define P_FAMILY_MEDITITE                TRUE
#undef P_FAMILY_ELECTRIKE
#define P_FAMILY_ELECTRIKE               TRUE
#undef P_FAMILY_PLUSLE
#define P_FAMILY_PLUSLE                  TRUE
#undef P_FAMILY_MINUN
#define P_FAMILY_MINUN                   TRUE
#undef P_FAMILY_VOLBEAT_ILLUMISE
#define P_FAMILY_VOLBEAT_ILLUMISE        TRUE
#undef P_FAMILY_ROSELIA
#define P_FAMILY_ROSELIA                 TRUE
#undef P_FAMILY_GULPIN
#define P_FAMILY_GULPIN                  TRUE
#undef P_FAMILY_CARVANHA
#define P_FAMILY_CARVANHA                TRUE
#undef P_FAMILY_WAILMER
#define P_FAMILY_WAILMER                 TRUE
#undef P_FAMILY_NUMEL
#define P_FAMILY_NUMEL                   TRUE
#undef P_FAMILY_TORKOAL
#define P_FAMILY_TORKOAL                 TRUE
#undef P_FAMILY_SPOINK
#define P_FAMILY_SPOINK                  TRUE
#undef P_FAMILY_SPINDA
#define P_FAMILY_SPINDA                  TRUE
#undef P_FAMILY_TRAPINCH
#define P_FAMILY_TRAPINCH                TRUE
#undef P_FAMILY_CACNEA
#define P_FAMILY_CACNEA                  TRUE
#undef P_FAMILY_SWABLU
#define P_FAMILY_SWABLU                  TRUE
#undef P_FAMILY_ZANGOOSE
#define P_FAMILY_ZANGOOSE                TRUE
#undef P_FAMILY_SEVIPER
#define P_FAMILY_SEVIPER                 TRUE
#undef P_FAMILY_LUNATONE
#define P_FAMILY_LUNATONE                TRUE
#undef P_FAMILY_SOLROCK
#define P_FAMILY_SOLROCK                 TRUE
#undef P_FAMILY_BARBOACH
#define P_FAMILY_BARBOACH                TRUE
#undef P_FAMILY_CORPHISH
#define P_FAMILY_CORPHISH                TRUE
#undef P_FAMILY_BALTOY
#define P_FAMILY_BALTOY                  TRUE
#undef P_FAMILY_LILEEP
#define P_FAMILY_LILEEP                  TRUE
#undef P_FAMILY_ANORITH
#define P_FAMILY_ANORITH                 TRUE
#undef P_FAMILY_FEEBAS
#define P_FAMILY_FEEBAS                  TRUE
#undef P_FAMILY_CASTFORM
#define P_FAMILY_CASTFORM                TRUE
#undef P_FAMILY_KECLEON
#define P_FAMILY_KECLEON                 TRUE
#undef P_FAMILY_SHUPPET
#define P_FAMILY_SHUPPET                 TRUE
#undef P_FAMILY_DUSKULL
#define P_FAMILY_DUSKULL                 TRUE
#undef P_FAMILY_TROPIUS
#define P_FAMILY_TROPIUS                 TRUE
#undef P_FAMILY_CHIMECHO
#define P_FAMILY_CHIMECHO                TRUE
#undef P_FAMILY_ABSOL
#define P_FAMILY_ABSOL                   TRUE
#undef P_FAMILY_SNORUNT
#define P_FAMILY_SNORUNT                 TRUE
#undef P_FAMILY_SPHEAL
#define P_FAMILY_SPHEAL                  TRUE
#undef P_FAMILY_CLAMPERL
#define P_FAMILY_CLAMPERL                TRUE
#undef P_FAMILY_RELICANTH
#define P_FAMILY_RELICANTH               TRUE
#undef P_FAMILY_LUVDISC
#define P_FAMILY_LUVDISC                 TRUE
#undef P_FAMILY_BAGON
#define P_FAMILY_BAGON                   TRUE
#undef P_FAMILY_BELDUM
#define P_FAMILY_BELDUM                  TRUE
#undef P_FAMILY_REGIROCK
#define P_FAMILY_REGIROCK                TRUE
#undef P_FAMILY_REGICE
#define P_FAMILY_REGICE                  TRUE
#undef P_FAMILY_REGISTEEL
#define P_FAMILY_REGISTEEL               TRUE
#undef P_FAMILY_LATIAS
#define P_FAMILY_LATIAS                  TRUE
#undef P_FAMILY_LATIOS
#define P_FAMILY_LATIOS                  TRUE
#undef P_FAMILY_KYOGRE
#define P_FAMILY_KYOGRE                  TRUE
#undef P_FAMILY_GROUDON
#define P_FAMILY_GROUDON                 TRUE
#undef P_FAMILY_RAYQUAZA
#define P_FAMILY_RAYQUAZA                TRUE
#undef P_FAMILY_JIRACHI
#define P_FAMILY_JIRACHI                 TRUE
#undef P_FAMILY_DEOXYS
#define P_FAMILY_DEOXYS                  TRUE

#undef P_FAMILY_TURTWIG
#define P_FAMILY_TURTWIG                 TRUE
#undef P_FAMILY_CHIMCHAR
#define P_FAMILY_CHIMCHAR                TRUE
#undef P_FAMILY_PIPLUP
#define P_FAMILY_PIPLUP                  TRUE
#undef P_FAMILY_STARLY
#define P_FAMILY_STARLY                  TRUE
#undef P_FAMILY_BIDOOF
#define P_FAMILY_BIDOOF                  TRUE
#undef P_FAMILY_KRICKETOT
#define P_FAMILY_KRICKETOT               TRUE
#undef P_FAMILY_SHINX
#define P_FAMILY_SHINX                   TRUE
#undef P_FAMILY_CRANIDOS
#define P_FAMILY_CRANIDOS                TRUE
#undef P_FAMILY_SHIELDON
#define P_FAMILY_SHIELDON                TRUE
#undef P_FAMILY_BURMY
#define P_FAMILY_BURMY                   TRUE
#undef P_FAMILY_COMBEE
#define P_FAMILY_COMBEE                  TRUE
#undef P_FAMILY_PACHIRISU
#define P_FAMILY_PACHIRISU               TRUE
#undef P_FAMILY_BUIZEL
#define P_FAMILY_BUIZEL                  TRUE
#undef P_FAMILY_CHERUBI
#define P_FAMILY_CHERUBI                 TRUE
#undef P_FAMILY_SHELLOS
#define P_FAMILY_SHELLOS                 TRUE
#undef P_FAMILY_DRIFLOON
#define P_FAMILY_DRIFLOON                TRUE
#undef P_FAMILY_BUNEARY
#define P_FAMILY_BUNEARY                 TRUE
#undef P_FAMILY_GLAMEOW
#define P_FAMILY_GLAMEOW                 TRUE
#undef P_FAMILY_STUNKY
#define P_FAMILY_STUNKY                  TRUE
#undef P_FAMILY_BRONZOR
#define P_FAMILY_BRONZOR                 TRUE
#undef P_FAMILY_CHATOT
#define P_FAMILY_CHATOT                  TRUE
#undef P_FAMILY_SPIRITOMB
#define P_FAMILY_SPIRITOMB               TRUE
#undef P_FAMILY_GIBLE
#define P_FAMILY_GIBLE                   TRUE
#undef P_FAMILY_RIOLU
#define P_FAMILY_RIOLU                   TRUE
#undef P_FAMILY_HIPPOPOTAS
#define P_FAMILY_HIPPOPOTAS              TRUE
#undef P_FAMILY_SKORUPI
#define P_FAMILY_SKORUPI                 TRUE
#undef P_FAMILY_CROAGUNK
#define P_FAMILY_CROAGUNK                TRUE
#undef P_FAMILY_CARNIVINE
#define P_FAMILY_CARNIVINE               TRUE
#undef P_FAMILY_FINNEON
#define P_FAMILY_FINNEON                 TRUE
#undef P_FAMILY_SNOVER
#define P_FAMILY_SNOVER                  TRUE
#undef P_FAMILY_ROTOM
#define P_FAMILY_ROTOM                   TRUE
#undef P_FAMILY_UXIE
#define P_FAMILY_UXIE                    TRUE
#undef P_FAMILY_MESPRIT
#define P_FAMILY_MESPRIT                 TRUE
#undef P_FAMILY_AZELF
#define P_FAMILY_AZELF                   TRUE
#undef P_FAMILY_DIALGA
#define P_FAMILY_DIALGA                  TRUE
#undef P_FAMILY_PALKIA
#define P_FAMILY_PALKIA                  TRUE
#undef P_FAMILY_HEATRAN
#define P_FAMILY_HEATRAN                 TRUE
#undef P_FAMILY_REGIGIGAS
#define P_FAMILY_REGIGIGAS               TRUE
#undef P_FAMILY_GIRATINA
#define P_FAMILY_GIRATINA                TRUE
#undef P_FAMILY_CRESSELIA
#define P_FAMILY_CRESSELIA               TRUE
#undef P_FAMILY_MANAPHY
#define P_FAMILY_MANAPHY                 TRUE
#undef P_FAMILY_DARKRAI
#define P_FAMILY_DARKRAI                 TRUE
#undef P_FAMILY_SHAYMIN
#define P_FAMILY_SHAYMIN                 TRUE
#undef P_FAMILY_ARCEUS
#define P_FAMILY_ARCEUS                  TRUE
#undef P_FAMILY_VICTINI
#define P_FAMILY_VICTINI                 TRUE
#undef P_FAMILY_SNIVY
#define P_FAMILY_SNIVY                   TRUE
#undef P_FAMILY_TEPIG
#define P_FAMILY_TEPIG                   TRUE
#undef P_FAMILY_OSHAWOTT
#define P_FAMILY_OSHAWOTT                TRUE
#undef P_FAMILY_PATRAT
#define P_FAMILY_PATRAT                  TRUE
#undef P_FAMILY_LILLIPUP
#define P_FAMILY_LILLIPUP                TRUE
#undef P_FAMILY_PURRLOIN
#define P_FAMILY_PURRLOIN                TRUE
#undef P_FAMILY_PANSAGE
#define P_FAMILY_PANSAGE                 TRUE
#undef P_FAMILY_PANSEAR
#define P_FAMILY_PANSEAR                 TRUE
#undef P_FAMILY_PANPOUR
#define P_FAMILY_PANPOUR                 TRUE
#undef P_FAMILY_MUNNA
#define P_FAMILY_MUNNA                   TRUE
#undef P_FAMILY_PIDOVE
#define P_FAMILY_PIDOVE                  TRUE
#undef P_FAMILY_BLITZLE
#define P_FAMILY_BLITZLE                 TRUE
#undef P_FAMILY_ROGGENROLA
#define P_FAMILY_ROGGENROLA              TRUE
#undef P_FAMILY_WOOBAT
#define P_FAMILY_WOOBAT                  TRUE
#undef P_FAMILY_DRILBUR
#define P_FAMILY_DRILBUR                 TRUE
#undef P_FAMILY_AUDINO
#define P_FAMILY_AUDINO                  TRUE
#undef P_FAMILY_TIMBURR
#define P_FAMILY_TIMBURR                 TRUE
#undef P_FAMILY_TYMPOLE
#define P_FAMILY_TYMPOLE                 TRUE
#undef P_FAMILY_THROH
#define P_FAMILY_THROH                   TRUE
#undef P_FAMILY_SAWK
#define P_FAMILY_SAWK                    TRUE
#undef P_FAMILY_SEWADDLE
#define P_FAMILY_SEWADDLE                TRUE
#undef P_FAMILY_VENIPEDE
#define P_FAMILY_VENIPEDE                TRUE
#undef P_FAMILY_COTTONEE
#define P_FAMILY_COTTONEE                TRUE
#undef P_FAMILY_PETILIL
#define P_FAMILY_PETILIL                 TRUE
#undef P_FAMILY_BASCULIN
#define P_FAMILY_BASCULIN                TRUE
#undef P_FAMILY_SANDILE
#define P_FAMILY_SANDILE                 TRUE
#undef P_FAMILY_DARUMAKA
#define P_FAMILY_DARUMAKA                TRUE
#undef P_FAMILY_MARACTUS
#define P_FAMILY_MARACTUS                TRUE
#undef P_FAMILY_DWEBBLE
#define P_FAMILY_DWEBBLE                 TRUE
#undef P_FAMILY_SCRAGGY
#define P_FAMILY_SCRAGGY                 TRUE
#undef P_FAMILY_SIGILYPH
#define P_FAMILY_SIGILYPH                TRUE
#undef P_FAMILY_YAMASK
#define P_FAMILY_YAMASK                  TRUE
#undef P_FAMILY_TIRTOUGA
#define P_FAMILY_TIRTOUGA                TRUE
#undef P_FAMILY_ARCHEN
#define P_FAMILY_ARCHEN                  TRUE
#undef P_FAMILY_TRUBBISH
#define P_FAMILY_TRUBBISH                TRUE
#undef P_FAMILY_ZORUA
#define P_FAMILY_ZORUA                   TRUE
#undef P_FAMILY_MINCCINO
#define P_FAMILY_MINCCINO                TRUE
#undef P_FAMILY_GOTHITA
#define P_FAMILY_GOTHITA                 TRUE
#undef P_FAMILY_SOLOSIS
#define P_FAMILY_SOLOSIS                 TRUE
#undef P_FAMILY_DUCKLETT
#define P_FAMILY_DUCKLETT                TRUE
#undef P_FAMILY_VANILLITE
#define P_FAMILY_VANILLITE               TRUE
#undef P_FAMILY_DEERLING
#define P_FAMILY_DEERLING                TRUE
#undef P_FAMILY_EMOLGA
#define P_FAMILY_EMOLGA                  TRUE
#undef P_FAMILY_KARRABLAST
#define P_FAMILY_KARRABLAST              TRUE
#undef P_FAMILY_FOONGUS
#define P_FAMILY_FOONGUS                 TRUE
#undef P_FAMILY_FRILLISH
#define P_FAMILY_FRILLISH                TRUE
#undef P_FAMILY_ALOMOMOLA
#define P_FAMILY_ALOMOMOLA               TRUE
#undef P_FAMILY_JOLTIK
#define P_FAMILY_JOLTIK                  TRUE
#undef P_FAMILY_FERROSEED
#define P_FAMILY_FERROSEED               TRUE
#undef P_FAMILY_KLINK
#define P_FAMILY_KLINK                   TRUE
#undef P_FAMILY_TYNAMO
#define P_FAMILY_TYNAMO                  TRUE
#undef P_FAMILY_ELGYEM
#define P_FAMILY_ELGYEM                  TRUE
#undef P_FAMILY_LITWICK
#define P_FAMILY_LITWICK                 TRUE
#undef P_FAMILY_AXEW
#define P_FAMILY_AXEW                    TRUE
#undef P_FAMILY_CUBCHOO
#define P_FAMILY_CUBCHOO                 TRUE
#undef P_FAMILY_CRYOGONAL
#define P_FAMILY_CRYOGONAL               TRUE
#undef P_FAMILY_SHELMET
#define P_FAMILY_SHELMET                 TRUE
#undef P_FAMILY_STUNFISK
#define P_FAMILY_STUNFISK                TRUE
#undef P_FAMILY_MIENFOO
#define P_FAMILY_MIENFOO                 TRUE
#undef P_FAMILY_DRUDDIGON
#define P_FAMILY_DRUDDIGON               TRUE
#undef P_FAMILY_GOLETT
#define P_FAMILY_GOLETT                  TRUE
#undef P_FAMILY_PAWNIARD
#define P_FAMILY_PAWNIARD                TRUE
#undef P_FAMILY_BOUFFALANT
#define P_FAMILY_BOUFFALANT              TRUE
#undef P_FAMILY_RUFFLET
#define P_FAMILY_RUFFLET                 TRUE
#undef P_FAMILY_VULLABY
#define P_FAMILY_VULLABY                 TRUE
#undef P_FAMILY_HEATMOR
#define P_FAMILY_HEATMOR                 TRUE
#undef P_FAMILY_DURANT
#define P_FAMILY_DURANT                  TRUE
#undef P_FAMILY_DEINO
#define P_FAMILY_DEINO                   TRUE
#undef P_FAMILY_LARVESTA
#define P_FAMILY_LARVESTA                TRUE
#undef P_FAMILY_COBALION
#define P_FAMILY_COBALION                TRUE
#undef P_FAMILY_TERRAKION
#define P_FAMILY_TERRAKION               TRUE
#undef P_FAMILY_VIRIZION
#define P_FAMILY_VIRIZION                TRUE
#undef P_FAMILY_TORNADUS
#define P_FAMILY_TORNADUS                TRUE
#undef P_FAMILY_THUNDURUS
#define P_FAMILY_THUNDURUS               TRUE
#undef P_FAMILY_RESHIRAM
#define P_FAMILY_RESHIRAM                TRUE
#undef P_FAMILY_ZEKROM
#define P_FAMILY_ZEKROM                  TRUE
#undef P_FAMILY_LANDORUS
#define P_FAMILY_LANDORUS                TRUE
#undef P_FAMILY_KYUREM
#define P_FAMILY_KYUREM                  TRUE
#undef P_FAMILY_KELDEO
#define P_FAMILY_KELDEO                  TRUE
#undef P_FAMILY_MELOETTA
#define P_FAMILY_MELOETTA                TRUE
#undef P_FAMILY_GENESECT
#define P_FAMILY_GENESECT                TRUE

#undef P_FAMILY_CHESPIN
#define P_FAMILY_CHESPIN                 TRUE
#undef P_FAMILY_FENNEKIN
#define P_FAMILY_FENNEKIN                TRUE
#undef P_FAMILY_FROAKIE
#define P_FAMILY_FROAKIE                 TRUE
#undef P_FAMILY_BUNNELBY
#define P_FAMILY_BUNNELBY                TRUE
#undef P_FAMILY_FLETCHLING
#define P_FAMILY_FLETCHLING              TRUE
#undef P_FAMILY_SCATTERBUG
#define P_FAMILY_SCATTERBUG              TRUE
#undef P_FAMILY_LITLEO
#define P_FAMILY_LITLEO                  TRUE
#undef P_FAMILY_FLABEBE
#define P_FAMILY_FLABEBE                 TRUE
#undef P_FAMILY_SKIDDO
#define P_FAMILY_SKIDDO                  TRUE
#undef P_FAMILY_PANCHAM
#define P_FAMILY_PANCHAM                 TRUE
#undef P_FAMILY_FURFROU
#define P_FAMILY_FURFROU                 TRUE
#undef P_FAMILY_ESPURR
#define P_FAMILY_ESPURR                  TRUE
#undef P_FAMILY_HONEDGE
#define P_FAMILY_HONEDGE                 TRUE
#undef P_FAMILY_SPRITZEE
#define P_FAMILY_SPRITZEE                TRUE
#undef P_FAMILY_SWIRLIX
#define P_FAMILY_SWIRLIX                 TRUE
#undef P_FAMILY_INKAY
#define P_FAMILY_INKAY                   TRUE
#undef P_FAMILY_BINACLE
#define P_FAMILY_BINACLE                 TRUE
#undef P_FAMILY_SKRELP
#define P_FAMILY_SKRELP                  TRUE
#undef P_FAMILY_CLAUNCHER
#define P_FAMILY_CLAUNCHER               TRUE
#undef P_FAMILY_HELIOPTILE
#define P_FAMILY_HELIOPTILE              TRUE
#undef P_FAMILY_TYRUNT
#define P_FAMILY_TYRUNT                  TRUE
#undef P_FAMILY_AMAURA
#define P_FAMILY_AMAURA                  TRUE
#undef P_FAMILY_HAWLUCHA
#define P_FAMILY_HAWLUCHA                TRUE
#undef P_FAMILY_DEDENNE
#define P_FAMILY_DEDENNE                 TRUE
#undef P_FAMILY_CARBINK
#define P_FAMILY_CARBINK                 TRUE
#undef P_FAMILY_GOOMY
#define P_FAMILY_GOOMY                   TRUE
#undef P_FAMILY_KLEFKI
#define P_FAMILY_KLEFKI                  TRUE
#undef P_FAMILY_PHANTUMP
#define P_FAMILY_PHANTUMP                TRUE
#undef P_FAMILY_PUMPKABOO
#define P_FAMILY_PUMPKABOO               TRUE
#undef P_FAMILY_BERGMITE
#define P_FAMILY_BERGMITE                TRUE
#undef P_FAMILY_NOIBAT
#define P_FAMILY_NOIBAT                  TRUE
#undef P_FAMILY_XERNEAS
#define P_FAMILY_XERNEAS                 TRUE
#undef P_FAMILY_YVELTAL
#define P_FAMILY_YVELTAL                 TRUE
#undef P_FAMILY_ZYGARDE
#define P_FAMILY_ZYGARDE                 TRUE
#undef P_FAMILY_DIANCIE
#define P_FAMILY_DIANCIE                 TRUE
#undef P_FAMILY_HOOPA
#define P_FAMILY_HOOPA                   TRUE
#undef P_FAMILY_VOLCANION
#define P_FAMILY_VOLCANION               TRUE

#undef P_FAMILY_ROWLET
#define P_FAMILY_ROWLET                  TRUE
#undef P_FAMILY_LITTEN
#define P_FAMILY_LITTEN                  TRUE
#undef P_FAMILY_POPPLIO
#define P_FAMILY_POPPLIO                 TRUE
#undef P_FAMILY_PIKIPEK
#define P_FAMILY_PIKIPEK                 TRUE
#undef P_FAMILY_YUNGOOS
#define P_FAMILY_YUNGOOS                 TRUE
#undef P_FAMILY_GRUBBIN
#define P_FAMILY_GRUBBIN                 TRUE
#undef P_FAMILY_CRABRAWLER
#define P_FAMILY_CRABRAWLER              TRUE
#undef P_FAMILY_ORICORIO
#define P_FAMILY_ORICORIO                TRUE
#undef P_FAMILY_CUTIEFLY
#define P_FAMILY_CUTIEFLY                TRUE
#undef P_FAMILY_ROCKRUFF
#define P_FAMILY_ROCKRUFF                TRUE
#undef P_FAMILY_WISHIWASHI
#define P_FAMILY_WISHIWASHI              TRUE
#undef P_FAMILY_MAREANIE
#define P_FAMILY_MAREANIE                TRUE
#undef P_FAMILY_MUDBRAY
#define P_FAMILY_MUDBRAY                 TRUE
#undef P_FAMILY_DEWPIDER
#define P_FAMILY_DEWPIDER                TRUE
#undef P_FAMILY_FOMANTIS
#define P_FAMILY_FOMANTIS                TRUE
#undef P_FAMILY_MORELULL
#define P_FAMILY_MORELULL                TRUE
#undef P_FAMILY_SALANDIT
#define P_FAMILY_SALANDIT                TRUE
#undef P_FAMILY_STUFFUL
#define P_FAMILY_STUFFUL                 TRUE
#undef P_FAMILY_BOUNSWEET
#define P_FAMILY_BOUNSWEET               TRUE
#undef P_FAMILY_COMFEY
#define P_FAMILY_COMFEY                  TRUE
#undef P_FAMILY_ORANGURU
#define P_FAMILY_ORANGURU                TRUE
#undef P_FAMILY_PASSIMIAN
#define P_FAMILY_PASSIMIAN               TRUE
#undef P_FAMILY_WIMPOD
#define P_FAMILY_WIMPOD                  TRUE
#undef P_FAMILY_SANDYGAST
#define P_FAMILY_SANDYGAST               TRUE
#undef P_FAMILY_PYUKUMUKU
#define P_FAMILY_PYUKUMUKU               TRUE
#undef P_FAMILY_TYPE_NULL
#define P_FAMILY_TYPE_NULL               TRUE
#undef P_FAMILY_MINIOR
#define P_FAMILY_MINIOR                  TRUE
#undef P_FAMILY_KOMALA
#define P_FAMILY_KOMALA                  TRUE
#undef P_FAMILY_TURTONATOR
#define P_FAMILY_TURTONATOR              TRUE
#undef P_FAMILY_TOGEDEMARU
#define P_FAMILY_TOGEDEMARU              TRUE
#undef P_FAMILY_MIMIKYU
#define P_FAMILY_MIMIKYU                 TRUE
#undef P_FAMILY_BRUXISH
#define P_FAMILY_BRUXISH                 TRUE
#undef P_FAMILY_DRAMPA
#define P_FAMILY_DRAMPA                  TRUE
#undef P_FAMILY_DHELMISE
#define P_FAMILY_DHELMISE                TRUE
#undef P_FAMILY_JANGMO_O
#define P_FAMILY_JANGMO_O                TRUE
#undef P_FAMILY_TAPU_KOKO
#define P_FAMILY_TAPU_KOKO               TRUE
#undef P_FAMILY_TAPU_LELE
#define P_FAMILY_TAPU_LELE               TRUE
#undef P_FAMILY_TAPU_BULU
#define P_FAMILY_TAPU_BULU               TRUE
#undef P_FAMILY_TAPU_FINI
#define P_FAMILY_TAPU_FINI               TRUE
#undef P_FAMILY_COSMOG
#define P_FAMILY_COSMOG                  TRUE
#undef P_FAMILY_NIHILEGO
#define P_FAMILY_NIHILEGO                TRUE
#undef P_FAMILY_BUZZWOLE
#define P_FAMILY_BUZZWOLE                TRUE
#undef P_FAMILY_PHEROMOSA
#define P_FAMILY_PHEROMOSA               TRUE
#undef P_FAMILY_XURKITREE
#define P_FAMILY_XURKITREE               TRUE
#undef P_FAMILY_CELESTEELA
#define P_FAMILY_CELESTEELA              TRUE
#undef P_FAMILY_KARTANA
#define P_FAMILY_KARTANA                 TRUE
#undef P_FAMILY_GUZZLORD
#define P_FAMILY_GUZZLORD                TRUE
#undef P_FAMILY_NECROZMA
#define P_FAMILY_NECROZMA                TRUE
#undef P_FAMILY_MAGEARNA
#define P_FAMILY_MAGEARNA                TRUE
#undef P_FAMILY_MARSHADOW
#define P_FAMILY_MARSHADOW               TRUE
#undef P_FAMILY_POIPOLE
#define P_FAMILY_POIPOLE                 TRUE
#undef P_FAMILY_STAKATAKA
#define P_FAMILY_STAKATAKA               TRUE
#undef P_FAMILY_BLACEPHALON
#define P_FAMILY_BLACEPHALON             TRUE
#undef P_FAMILY_ZERAORA
#define P_FAMILY_ZERAORA                 TRUE
#undef P_FAMILY_MELTAN
#define P_FAMILY_MELTAN                  TRUE

#undef P_FAMILY_GROOKEY
#define P_FAMILY_GROOKEY                 TRUE
#undef P_FAMILY_SCORBUNNY
#define P_FAMILY_SCORBUNNY               TRUE
#undef P_FAMILY_SOBBLE
#define P_FAMILY_SOBBLE                  TRUE
#undef P_FAMILY_SKWOVET
#define P_FAMILY_SKWOVET                 TRUE
#undef P_FAMILY_ROOKIDEE
#define P_FAMILY_ROOKIDEE                TRUE
#undef P_FAMILY_BLIPBUG
#define P_FAMILY_BLIPBUG                 TRUE
#undef P_FAMILY_NICKIT
#define P_FAMILY_NICKIT                  TRUE
#undef P_FAMILY_GOSSIFLEUR
#define P_FAMILY_GOSSIFLEUR              TRUE
#undef P_FAMILY_WOOLOO
#define P_FAMILY_WOOLOO                  TRUE
#undef P_FAMILY_CHEWTLE
#define P_FAMILY_CHEWTLE                 TRUE
#undef P_FAMILY_YAMPER
#define P_FAMILY_YAMPER                  TRUE
#undef P_FAMILY_ROLYCOLY
#define P_FAMILY_ROLYCOLY                TRUE
#undef P_FAMILY_APPLIN
#define P_FAMILY_APPLIN                  TRUE
#undef P_FAMILY_SILICOBRA
#define P_FAMILY_SILICOBRA               TRUE
#undef P_FAMILY_CRAMORANT
#define P_FAMILY_CRAMORANT               TRUE
#undef P_FAMILY_ARROKUDA
#define P_FAMILY_ARROKUDA                TRUE
#undef P_FAMILY_TOXEL
#define P_FAMILY_TOXEL                   TRUE
#undef P_FAMILY_SIZZLIPEDE
#define P_FAMILY_SIZZLIPEDE              TRUE
#undef P_FAMILY_CLOBBOPUS
#define P_FAMILY_CLOBBOPUS               TRUE
#undef P_FAMILY_SINISTEA
#define P_FAMILY_SINISTEA                TRUE
#undef P_FAMILY_HATENNA
#define P_FAMILY_HATENNA                 TRUE
#undef P_FAMILY_IMPIDIMP
#define P_FAMILY_IMPIDIMP                TRUE
#undef P_FAMILY_MILCERY
#define P_FAMILY_MILCERY                 TRUE
#undef P_FAMILY_FALINKS
#define P_FAMILY_FALINKS                 TRUE
#undef P_FAMILY_PINCURCHIN
#define P_FAMILY_PINCURCHIN              TRUE
#undef P_FAMILY_SNOM
#define P_FAMILY_SNOM                    TRUE
#undef P_FAMILY_STONJOURNER
#define P_FAMILY_STONJOURNER             TRUE
#undef P_FAMILY_EISCUE
#define P_FAMILY_EISCUE                  TRUE
#undef P_FAMILY_INDEEDEE
#define P_FAMILY_INDEEDEE                TRUE
#undef P_FAMILY_MORPEKO
#define P_FAMILY_MORPEKO                 TRUE
#undef P_FAMILY_CUFANT
#define P_FAMILY_CUFANT                  TRUE
#undef P_FAMILY_DRACOZOLT
#define P_FAMILY_DRACOZOLT               TRUE
#undef P_FAMILY_ARCTOZOLT
#define P_FAMILY_ARCTOZOLT               TRUE
#undef P_FAMILY_DRACOVISH
#define P_FAMILY_DRACOVISH               TRUE
#undef P_FAMILY_ARCTOVISH
#define P_FAMILY_ARCTOVISH               TRUE
#undef P_FAMILY_DURALUDON
#define P_FAMILY_DURALUDON               TRUE
#undef P_FAMILY_DREEPY
#define P_FAMILY_DREEPY                  TRUE
#undef P_FAMILY_ZACIAN
#define P_FAMILY_ZACIAN                  TRUE
#undef P_FAMILY_ZAMAZENTA
#define P_FAMILY_ZAMAZENTA               TRUE
#undef P_FAMILY_ETERNATUS
#define P_FAMILY_ETERNATUS               TRUE
#undef P_FAMILY_KUBFU
#define P_FAMILY_KUBFU                   TRUE
#undef P_FAMILY_ZARUDE
#define P_FAMILY_ZARUDE                  TRUE
#undef P_FAMILY_REGIELEKI
#define P_FAMILY_REGIELEKI               TRUE
#undef P_FAMILY_REGIDRAGO
#define P_FAMILY_REGIDRAGO               TRUE
#undef P_FAMILY_GLASTRIER
#define P_FAMILY_GLASTRIER               TRUE
#undef P_FAMILY_SPECTRIER
#define P_FAMILY_SPECTRIER               TRUE
#undef P_FAMILY_CALYREX
#define P_FAMILY_CALYREX                 TRUE
#undef P_FAMILY_ENAMORUS
#define P_FAMILY_ENAMORUS                TRUE

#undef P_FAMILY_SPRIGATITO
#define P_FAMILY_SPRIGATITO              TRUE
#undef P_FAMILY_FUECOCO
#define P_FAMILY_FUECOCO                 TRUE
#undef P_FAMILY_QUAXLY
#define P_FAMILY_QUAXLY                  TRUE
#undef P_FAMILY_LECHONK
#define P_FAMILY_LECHONK                 TRUE
#undef P_FAMILY_TAROUNTULA
#define P_FAMILY_TAROUNTULA              TRUE
#undef P_FAMILY_NYMBLE
#define P_FAMILY_NYMBLE                  TRUE
#undef P_FAMILY_PAWMI
#define P_FAMILY_PAWMI                   TRUE
#undef P_FAMILY_TANDEMAUS
#define P_FAMILY_TANDEMAUS               TRUE
#undef P_FAMILY_FIDOUGH
#define P_FAMILY_FIDOUGH                 TRUE
#undef P_FAMILY_SMOLIV
#define P_FAMILY_SMOLIV                  TRUE
#undef P_FAMILY_SQUAWKABILLY
#define P_FAMILY_SQUAWKABILLY            TRUE
#undef P_FAMILY_NACLI
#define P_FAMILY_NACLI                   TRUE
#undef P_FAMILY_CHARCADET
#define P_FAMILY_CHARCADET               TRUE
#undef P_FAMILY_TADBULB
#define P_FAMILY_TADBULB                 TRUE
#undef P_FAMILY_WATTREL
#define P_FAMILY_WATTREL                 TRUE
#undef P_FAMILY_MASCHIFF
#define P_FAMILY_MASCHIFF                TRUE
#undef P_FAMILY_SHROODLE
#define P_FAMILY_SHROODLE                TRUE
#undef P_FAMILY_BRAMBLIN
#define P_FAMILY_BRAMBLIN                TRUE
#undef P_FAMILY_TOEDSCOOL
#define P_FAMILY_TOEDSCOOL               TRUE
#undef P_FAMILY_KLAWF
#define P_FAMILY_KLAWF                   TRUE
#undef P_FAMILY_CAPSAKID
#define P_FAMILY_CAPSAKID                TRUE
#undef P_FAMILY_RELLOR
#define P_FAMILY_RELLOR                  TRUE
#undef P_FAMILY_FLITTLE
#define P_FAMILY_FLITTLE                 TRUE
#undef P_FAMILY_TINKATINK
#define P_FAMILY_TINKATINK               TRUE
#undef P_FAMILY_WIGLETT
#define P_FAMILY_WIGLETT                 TRUE
#undef P_FAMILY_BOMBIRDIER
#define P_FAMILY_BOMBIRDIER              TRUE
#undef P_FAMILY_FINIZEN
#define P_FAMILY_FINIZEN                 TRUE
#undef P_FAMILY_VAROOM
#define P_FAMILY_VAROOM                  TRUE
#undef P_FAMILY_CYCLIZAR
#define P_FAMILY_CYCLIZAR                TRUE
#undef P_FAMILY_ORTHWORM
#define P_FAMILY_ORTHWORM                TRUE
#undef P_FAMILY_GLIMMET
#define P_FAMILY_GLIMMET                 TRUE
#undef P_FAMILY_GREAVARD
#define P_FAMILY_GREAVARD                TRUE
#undef P_FAMILY_FLAMIGO
#define P_FAMILY_FLAMIGO                 TRUE
#undef P_FAMILY_CETODDLE
#define P_FAMILY_CETODDLE                TRUE
#undef P_FAMILY_VELUZA
#define P_FAMILY_VELUZA                  TRUE
#undef P_FAMILY_DONDOZO
#define P_FAMILY_DONDOZO                 TRUE
#undef P_FAMILY_TATSUGIRI
#define P_FAMILY_TATSUGIRI               TRUE
#undef P_FAMILY_GREAT_TUSK
#define P_FAMILY_GREAT_TUSK              TRUE
#undef P_FAMILY_SCREAM_TAIL
#define P_FAMILY_SCREAM_TAIL             TRUE
#undef P_FAMILY_BRUTE_BONNET
#define P_FAMILY_BRUTE_BONNET            TRUE
#undef P_FAMILY_FLUTTER_MANE
#define P_FAMILY_FLUTTER_MANE            TRUE
#undef P_FAMILY_SLITHER_WING
#define P_FAMILY_SLITHER_WING            TRUE
#undef P_FAMILY_SANDY_SHOCKS
#define P_FAMILY_SANDY_SHOCKS            TRUE
#undef P_FAMILY_IRON_TREADS
#define P_FAMILY_IRON_TREADS             TRUE
#undef P_FAMILY_IRON_BUNDLE
#define P_FAMILY_IRON_BUNDLE             TRUE
#undef P_FAMILY_IRON_HANDS
#define P_FAMILY_IRON_HANDS              TRUE
#undef P_FAMILY_IRON_JUGULIS
#define P_FAMILY_IRON_JUGULIS            TRUE
#undef P_FAMILY_IRON_MOTH
#define P_FAMILY_IRON_MOTH               TRUE
#undef P_FAMILY_IRON_THORNS
#define P_FAMILY_IRON_THORNS             TRUE
#undef P_FAMILY_FRIGIBAX
#define P_FAMILY_FRIGIBAX                TRUE
#undef P_FAMILY_GIMMIGHOUL
#define P_FAMILY_GIMMIGHOUL              TRUE
#undef P_FAMILY_WO_CHIEN
#define P_FAMILY_WO_CHIEN                TRUE
#undef P_FAMILY_CHIEN_PAO
#define P_FAMILY_CHIEN_PAO               TRUE
#undef P_FAMILY_TING_LU
#define P_FAMILY_TING_LU                 TRUE
#undef P_FAMILY_CHI_YU
#define P_FAMILY_CHI_YU                  TRUE
#undef P_FAMILY_ROARING_MOON
#define P_FAMILY_ROARING_MOON            TRUE
#undef P_FAMILY_IRON_VALIANT
#define P_FAMILY_IRON_VALIANT            TRUE
#undef P_FAMILY_KORAIDON
#define P_FAMILY_KORAIDON                TRUE
#undef P_FAMILY_MIRAIDON
#define P_FAMILY_MIRAIDON                TRUE
#undef P_FAMILY_WALKING_WAKE
#define P_FAMILY_WALKING_WAKE            TRUE
#undef P_FAMILY_IRON_LEAVES
#define P_FAMILY_IRON_LEAVES             TRUE
#undef P_FAMILY_POLTCHAGEIST
#define P_FAMILY_POLTCHAGEIST            TRUE
#undef P_FAMILY_SINISTCHA
#define P_FAMILY_SINISTCHA               TRUE
#undef P_FAMILY_OKIDOGI
#define P_FAMILY_OKIDOGI                 TRUE
#undef P_FAMILY_MUNKIDORI
#define P_FAMILY_MUNKIDORI               TRUE
#undef P_FAMILY_FEZANDIPITI
#define P_FAMILY_FEZANDIPITI             TRUE
#undef P_FAMILY_OGERPON
#define P_FAMILY_OGERPON                 TRUE
#undef P_FAMILY_GOUGING_FIRE
#define P_FAMILY_GOUGING_FIRE            TRUE
#undef P_FAMILY_RAGING_BOLT
#define P_FAMILY_RAGING_BOLT             TRUE
#undef P_FAMILY_IRON_BOULDER
#define P_FAMILY_IRON_BOULDER            TRUE
#undef P_FAMILY_IRON_CROWN
#define P_FAMILY_IRON_CROWN              TRUE
#undef P_FAMILY_TERAPAGOS
#define P_FAMILY_TERAPAGOS               TRUE
#undef P_FAMILY_PECHARUNT
#define P_FAMILY_PECHARUNT               TRUE

// Vars
#undef B_VAR_DIFFICULTY
#define B_VAR_DIFFICULTY                TESTING_VAR_DIFFICULTY

// Flags
#undef B_FLAG_SLEEP_CLAUSE
#define B_FLAG_SLEEP_CLAUSE              TESTING_FLAG_SLEEP_CLAUSE
#undef B_FLAG_INVERSE_BATTLE
#define B_FLAG_INVERSE_BATTLE            TESTING_FLAG_INVERSE_BATTLE

// Compression DebugPrintf switch
#define T_COMPRESSION_SHOULD_PRINT FALSE

//  Move animation testing
#define T_SHOULD_RUN_MOVE_ANIM  FALSE       //  If TRUE, enables the move animation tests, these are very computationally heavy and takes a long time to run.

#endif // GUARD_CONFIG_TEST_H
```

## text

[Source header](../engine/include/config/text.h)

```c
#ifndef GUARD_CONFIG_TEXT_H
#define GUARD_CONFIG_TEXT_H

// Text settings:
#define AUTO_SCROLL_TEXT             FALSE   // If TRUE, text will automatically scroll to the next line after NUM_FRAMES_AUTO_SCROLL_DELAY. Players can still press A_BUTTON or B_BUTTON to scroll on their own.
#define NUM_FRAMES_AUTO_SCROLL_DELAY 49

// A note on the modifiers: they are roughly multiplicative, so having them set at 1 is vanilla speed. They also are used to calculate frame delays for the speed of the scroll effect and the animated down arrow, so to that end, they are capped at 31 to prevent the text printing from desyncing with A/B button inputs.
// From testing, a value of 18 to 20 is essentially equivalent to instant text.
#define TEXT_SPEED_SLOW_MODIFIER     1       // How fast the SLOW text speed option prints
#define TEXT_SPEED_MEDIUM_MODIFIER   1       // How fast the MID text speed option prints
#define TEXT_SPEED_FAST_MODIFIER     1       // How fast the FAST text speed option prints
#define TEXT_SPEED_INSTANT_MODIFIER  12      // Needed only for the animation delays
#define TEXT_SPEED_INSTANT           TRUE // Renders all text as fast as it can, basically instant. Overrides FLAG_TEXT_SPEED_INSTANT and in-game player options menu setting.

// Text speed flag:
#define FLAG_TEXT_SPEED_INSTANT      0       // Use this if you want to toggle instant text speed

#endif // GUARD_CONFIG_TEXT_H
```

## wild_encounter

[Source header](../engine/include/config/wild_encounter.h)

```c
#ifndef GUARD_CONFIG_WILD_ENCOUNTER_H
#define GUARD_CONFIG_WILD_ENCOUNTER_H

// Vanilla
#define WE_VANILLA_RANDOM           TRUE    // If TRUE, Pokémon can randomly spawn on tiles that can trigger wild encounters, as in vanilla.
#define WE_FLAG_NO_ENCOUNTER        0       // If this flag is set, wild encounters will be disabled.

// Double Wild Battles
#define WE_DOUBLE_WILD_CHANCE            0          // % chance of encountering two Pokémon in a Wild Encounter.
#define WE_DOUBLE_WILD_REQUIRE_2_MONS    TRUE // If set to TRUE, Wild Double Battles will default to Single Battles when the player only has 1 usable Pokémon, ignoring WE_DOUBLE_WILD_CHANCE and WE_FLAG_FORCE_DOUBLE_WILD.
#define WE_WILD_NATURAL_ENEMIES          TRUE       // If set to TRUE, certain wild mon species will attack other species when partnered in double wild battles (eg. Zangoose vs Seviper)

// Wild Battle Flags
#define WE_FLAG_FORCE_DOUBLE_WILD    0     // If this flag is set, all land and surfing wild battles will be double battles.
#define WE_SMART_WILD_AI_FLAG        0     // If this flag is set, wild Pokémon will become smart, with all AI flags enabled.
#define WE_FLAG_NO_CATCHING          0     // If this flag is set, the ability to catch wild Pokémon is disabled.
#define WE_FLAG_NO_RUNNING           0     // If this flag is set, the ability to escape from wild battles is disabled. Also makes Roar/Whirlwind and Teleport (under Gen8) fail.

// Overworld Wild Encounters (OWEs)
#define WE_OW_ENCOUNTERS                        FALSE   // If TRUE, OW Pokémon can spawn as Overworld Wild Encounters on the current map. Requires OW_POKEMON_OBJECT_EVENTS.
                                                        // If WE_OW_ENCOUNTERS is TRUE, it is recommended that OW_GFX_COMPRESS be set to OGC_FAST or OGC_NONE to prevent VRAM issues.
#define WE_OWE_FLAG_DISABLED                    0       // Replace 0 with a flag to use it to enable/disable generated OWEs.
#define WE_OWE_SPECIAL_ONLY                     FALSE   // If TRUE, generated OWEs can only be special spawns.
#define WE_OWE_BATTLE_PIKE                      TRUE    // If TRUE, OWEs can spawn in the Battle Pike, if FALSE random encounters will be enabled instead. Requires WE_OW_ENCOUNTERS to be TRUE.
#define WE_OWE_BATTLE_PYRAMID                   TRUE    // If TRUE, OWEs can spawn in the Battle Pyramid, if FALSE random encounters will be enabled instead. Requires WE_OW_ENCOUNTERS to be TRUE.
#define WE_OWE_RESTRICT_METATILE                TRUE    // If TRUE, OWEs will stay within tiles with the same encounter metatile behavior as the one it is currently on, if any.
#define WE_OWE_RESTRICT_MAP                     TRUE    // If TRUE, OWEs will stay within their current map bounds.
#define WE_OWE_UNRESTRICT_SIGHT                 FALSE   // If TRUE, OWEs with movement behaviors that respond to the player, will ignore all movement restrictions when they can see the player.
#define WE_OWE_SPAWN_REPLACEMENT                FALSE   // If TRUE, the oldest OWE objects will despawn after a short time and be replaced with a new spawn if possible.
#define WE_OWE_FLEE_DESPAWN                     TRUE    // If TRUE, a fleeing OWE will despawn if it is unable to take a step for a short time.
#define WE_OWE_SHINY_SPARKLE                    FALSE   // If TRUE, shiny OWEs will spawn with a sparkle animation and play the shiny sound effect.
#define WE_OWE_FEEBAS_SPOTS                     FALSE   // If TRUE, any spot that could result in a Feebas fishing encounter can spawn a Feebas OWE.
#define WE_OWE_DESPAWN_SOUND                    FALSE   // If TRUE, plays SE_FLEE when an OWE despawns.
#define WE_OWE_APPROACH_FOR_BATTLE              TRUE    // If TRUE, OWEs will take steps to be right next to the player before the battle starts.
#define WE_OWE_PREVENT_SHINY_DESPAWN            FALSE   // If TRUE, shiny OWEs will not be despawned when off-screen if on the same map as the player, or be replaced if WE_OWE_SPAWN_REPLACEMENT is TRUE.
#define WE_OWE_PREVENT_FEEBAS_DESPAWN           FALSE   // If TRUE, Feebas OWEs spawned from special Feebas fishing spots (when WE_OWE_FEEBAS_SPOTS is TRUE) will not be despawned when off-screen if on the same map as the player, or be replaced if WE_OWE_SPAWN_REPLACEMENT is TRUE.
#define WE_OWE_PREVENT_SPECIAL_MOVEMENT_DESPAWN TRUE    // If TRUE, shiny OWEs (if WE_OWE_PREVENT_SHINY_DESPAWN is TRUE) or Feebas OWEs (if WE_OWE_PREVENT_FEEBAS_DESPAWN is TRUE) will not be despawned by their movement type (for example, OWE_DESPAWN_ON_NOTICE).
#define WE_OWE_DESPAWN_ON_ENTER_TOWN            TRUE    // If TRUE, despawns all OWEs upon entering a city (MAP_TYPE_CITY) or town (MAP_TYPE_TOWN).
#define WE_OWE_NO_REPEL_DEXNAV_COLLISION        FALSE   // If TRUE, OWEs cannot be triggered by a collision if a Repel or the DexNav is active.

#endif // GUARD_CONFIG_WILD_ENCOUNTER_H
```

