@ Assembly equivalent of scripts.pory; preserve demo interactions.
PatinaLabDemo_MapScripts::
	.byte 0

PatinaLabDemo_Nurse::
	lock
	faceplayer
	setrespawn HEAL_LOCATION_PATINA_LAB_DEMO
	msgbox PatinaLabDemo_HealPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaLabDemo_NurseEnd
	special HealPlayerParty
	msgbox PatinaLabDemo_HealDone, MSGBOX_DEFAULT
PatinaLabDemo_NurseEnd:
	release
	end
PatinaLabDemo_HealPrompt:
	.string "Welcome! Shall I heal your POKéMON?$"
PatinaLabDemo_HealDone:
	.string "Your POKéMON are fully restored!$"
PatinaLabDemo_Mart::
	lock
	faceplayer
	msgbox PatinaLabDemo_MartText, MSGBOX_DEFAULT
	pokemart PatinaLabDemo_MartItems
	release
	end
	.align 2
PatinaLabDemo_MartItems:
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BEEDRILLITE
	.2byte ITEM_PIDGEOTITE
	.2byte ITEM_ALAKAZITE
	.2byte ITEM_SLOWBRONITE
	.2byte ITEM_GENGARITE
	.2byte ITEM_KANGASKHANITE
	.2byte ITEM_PINSIRITE
	.2byte ITEM_GYARADOSITE
	.2byte ITEM_AERODACTYLITE
	.2byte ITEM_MEWTWONITE_X
	.2byte ITEM_MEWTWONITE_Y
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_STEELIXITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_SABLENITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_AGGRONITE
	.2byte ITEM_MEDICHAMITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_ABSOLITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_LOPUNNITE
	.2byte ITEM_GARCHOMPITE
	.2byte ITEM_LUCARIONITE
	.2byte ITEM_ABOMASITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_AUDINITE
	.2byte ITEM_DIANCITE
	.2byte ITEM_CLEFABLITE
	.2byte ITEM_VICTREEBELITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_EMBOARITE
	.2byte ITEM_EXCADRITE
	.2byte ITEM_SCOLIPITE
	.2byte ITEM_SCRAFTINITE
	.2byte ITEM_EELEKTROSSITE
	.2byte ITEM_CHANDELURITE
	.2byte ITEM_CHESNAUGHTITE
	.2byte ITEM_DELPHOXITE
	.2byte ITEM_GRENINJITE
	.2byte ITEM_PYROARITE
	.2byte ITEM_FLOETTITE
	.2byte ITEM_MALAMARITE
	.2byte ITEM_BARBARACITE
	.2byte ITEM_DRAGALGITE
	.2byte ITEM_HAWLUCHANITE
	.2byte ITEM_ZYGARDITE
	.2byte ITEM_DRAMPANITE
	.2byte ITEM_FALINKSITE
	.2byte ITEM_HEATRANITE
	.2byte ITEM_DARKRANITE
	.2byte ITEM_ZERAORITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_STARAPTITE
	.2byte ITEM_GARCHOMPITE_Z
	.2byte ITEM_LUCARIONITE_Z
	.2byte ITEM_GOLURKITE
	.2byte ITEM_MEOWSTICITE
	.2byte ITEM_CRABOMINITE
	.2byte ITEM_GOLISOPITE
	.2byte ITEM_MAGEARNITE
	.2byte ITEM_SCOVILLAINITE
	.2byte ITEM_BAXCALIBRITE
	.2byte ITEM_TATSUGIRINITE
	.2byte ITEM_GLIMMORANITE
	.2byte ITEM_BUTTERITE
	.2byte ITEM_EEVEEITE
	.2byte ITEM_CRUCIBELLITE
	.2byte ITEM_STRANGE_BALL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_MASTER_BALL
	.2byte ITEM_PREMIER_BALL
	.2byte ITEM_HEAL_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_NEST_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_TIMER_BALL
	.2byte ITEM_QUICK_BALL
	.2byte ITEM_REPEAT_BALL
	.2byte ITEM_LUXURY_BALL
	.2byte ITEM_LEVEL_BALL
	.2byte ITEM_LURE_BALL
	.2byte ITEM_MOON_BALL
	.2byte ITEM_FRIEND_BALL
	.2byte ITEM_LOVE_BALL
	.2byte ITEM_FAST_BALL
	.2byte ITEM_HEAVY_BALL
	.2byte ITEM_DREAM_BALL
	.2byte ITEM_SAFARI_BALL
	.2byte ITEM_SPORT_BALL
	.2byte ITEM_PARK_BALL
	.2byte ITEM_BEAST_BALL
	.2byte ITEM_CHERISH_BALL
	.2byte ITEM_TM_FOCUS_PUNCH
	.2byte ITEM_TM_DRAGON_CLAW
	.2byte ITEM_TM_WATER_PULSE
	.2byte ITEM_TM_CALM_MIND
	.2byte ITEM_TM_ROAR
	.2byte ITEM_TM_TOXIC
	.2byte ITEM_TM_HAIL
	.2byte ITEM_TM_BULK_UP
	.2byte ITEM_TM_BULLET_SEED
	.2byte ITEM_TM_HIDDEN_POWER
	.2byte ITEM_TM_SUNNY_DAY
	.2byte ITEM_TM_TAUNT
	.2byte ITEM_TM_ICE_BEAM
	.2byte ITEM_TM_BLIZZARD
	.2byte ITEM_TM_HYPER_BEAM
	.2byte ITEM_TM_LIGHT_SCREEN
	.2byte ITEM_TM_PROTECT
	.2byte ITEM_TM_RAIN_DANCE
	.2byte ITEM_TM_GIGA_DRAIN
	.2byte ITEM_TM_SAFEGUARD
	.2byte ITEM_TM_FRUSTRATION
	.2byte ITEM_TM_SOLAR_BEAM
	.2byte ITEM_TM_IRON_TAIL
	.2byte ITEM_TM_THUNDERBOLT
	.2byte ITEM_TM_THUNDER
	.2byte ITEM_TM_EARTHQUAKE
	.2byte ITEM_TM_RETURN
	.2byte ITEM_TM_DIG
	.2byte ITEM_TM_PSYCHIC
	.2byte ITEM_TM_SHADOW_BALL
	.2byte ITEM_TM_BRICK_BREAK
	.2byte ITEM_TM_DOUBLE_TEAM
	.2byte ITEM_TM_REFLECT
	.2byte ITEM_TM_SHOCK_WAVE
	.2byte ITEM_TM_FLAMETHROWER
	.2byte ITEM_TM_SLUDGE_BOMB
	.2byte ITEM_TM_SANDSTORM
	.2byte ITEM_TM_FIRE_BLAST
	.2byte ITEM_TM_ROCK_TOMB
	.2byte ITEM_TM_AERIAL_ACE
	.2byte ITEM_TM_TORMENT
	.2byte ITEM_TM_FACADE
	.2byte ITEM_TM_SECRET_POWER
	.2byte ITEM_TM_REST
	.2byte ITEM_TM_ATTRACT
	.2byte ITEM_TM_THIEF
	.2byte ITEM_TM_STEEL_WING
	.2byte ITEM_TM_SKILL_SWAP
	.2byte ITEM_TM_SNATCH
	.2byte ITEM_TM_OVERHEAT
	.2byte ITEM_TM_CORROSIVE_JET
	.2byte ITEM_TM_CHEMICAL_TORRENT
	.2byte ITEM_TM_CAUSTIC_BEAM
	.2byte ITEM_TM_CHEMICAL_BARRAGE
	.2byte ITEM_TM_CHEMICAL_CONTAMINATION
	.2byte ITEM_TM_ACID_RAIN
	.2byte ITEM_HP_UP
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	.2byte ITEM_PP_UP
	.2byte ITEM_PP_MAX
	.2byte ITEM_HEALTH_FEATHER
	.2byte ITEM_MUSCLE_FEATHER
	.2byte ITEM_RESIST_FEATHER
	.2byte ITEM_GENIUS_FEATHER
	.2byte ITEM_CLEVER_FEATHER
	.2byte ITEM_SWIFT_FEATHER
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_ABILITY_PATCH
	.2byte ITEM_LONELY_MINT
	.2byte ITEM_ADAMANT_MINT
	.2byte ITEM_NAUGHTY_MINT
	.2byte ITEM_BRAVE_MINT
	.2byte ITEM_BOLD_MINT
	.2byte ITEM_IMPISH_MINT
	.2byte ITEM_LAX_MINT
	.2byte ITEM_RELAXED_MINT
	.2byte ITEM_MODEST_MINT
	.2byte ITEM_MILD_MINT
	.2byte ITEM_RASH_MINT
	.2byte ITEM_QUIET_MINT
	.2byte ITEM_CALM_MINT
	.2byte ITEM_GENTLE_MINT
	.2byte ITEM_CAREFUL_MINT
	.2byte ITEM_SASSY_MINT
	.2byte ITEM_TIMID_MINT
	.2byte ITEM_HASTY_MINT
	.2byte ITEM_JOLLY_MINT
	.2byte ITEM_NAIVE_MINT
	.2byte ITEM_SERIOUS_MINT
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_POKE_TOY
	.2byte ITEM_MAX_MUSHROOMS
	.2byte ITEM_BOTTLE_CAP
	.2byte ITEM_GOLD_BOTTLE_CAP
	.2byte ITEM_FLAME_PLATE
	.2byte ITEM_SPLASH_PLATE
	.2byte ITEM_ZAP_PLATE
	.2byte ITEM_MEADOW_PLATE
	.2byte ITEM_ICICLE_PLATE
	.2byte ITEM_FIST_PLATE
	.2byte ITEM_TOXIC_PLATE
	.2byte ITEM_EARTH_PLATE
	.2byte ITEM_SKY_PLATE
	.2byte ITEM_MIND_PLATE
	.2byte ITEM_INSECT_PLATE
	.2byte ITEM_STONE_PLATE
	.2byte ITEM_SPOOKY_PLATE
	.2byte ITEM_DRACO_PLATE
	.2byte ITEM_DREAD_PLATE
	.2byte ITEM_IRON_PLATE
	.2byte ITEM_PIXIE_PLATE
	.2byte ITEM_DOUSE_DRIVE
	.2byte ITEM_SHOCK_DRIVE
	.2byte ITEM_BURN_DRIVE
	.2byte ITEM_CHILL_DRIVE
	.2byte ITEM_FIRE_MEMORY
	.2byte ITEM_WATER_MEMORY
	.2byte ITEM_ELECTRIC_MEMORY
	.2byte ITEM_GRASS_MEMORY
	.2byte ITEM_ICE_MEMORY
	.2byte ITEM_FIGHTING_MEMORY
	.2byte ITEM_POISON_MEMORY
	.2byte ITEM_GROUND_MEMORY
	.2byte ITEM_FLYING_MEMORY
	.2byte ITEM_PSYCHIC_MEMORY
	.2byte ITEM_BUG_MEMORY
	.2byte ITEM_ROCK_MEMORY
	.2byte ITEM_GHOST_MEMORY
	.2byte ITEM_DRAGON_MEMORY
	.2byte ITEM_DARK_MEMORY
	.2byte ITEM_STEEL_MEMORY
	.2byte ITEM_FAIRY_MEMORY
	.2byte ITEM_RUSTED_SWORD
	.2byte ITEM_RUSTED_SHIELD
	.2byte ITEM_RED_ORB
	.2byte ITEM_BLUE_ORB
	.2byte ITEM_NORMAL_GEM
	.2byte ITEM_FIRE_GEM
	.2byte ITEM_WATER_GEM
	.2byte ITEM_ELECTRIC_GEM
	.2byte ITEM_GRASS_GEM
	.2byte ITEM_ICE_GEM
	.2byte ITEM_FIGHTING_GEM
	.2byte ITEM_POISON_GEM
	.2byte ITEM_GROUND_GEM
	.2byte ITEM_FLYING_GEM
	.2byte ITEM_PSYCHIC_GEM
	.2byte ITEM_BUG_GEM
	.2byte ITEM_ROCK_GEM
	.2byte ITEM_GHOST_GEM
	.2byte ITEM_DRAGON_GEM
	.2byte ITEM_DARK_GEM
	.2byte ITEM_STEEL_GEM
	.2byte ITEM_FAIRY_GEM
	.2byte ITEM_NORMALIUM_Z
	.2byte ITEM_FIRIUM_Z
	.2byte ITEM_WATERIUM_Z
	.2byte ITEM_ELECTRIUM_Z
	.2byte ITEM_GRASSIUM_Z
	.2byte ITEM_ICIUM_Z
	.2byte ITEM_FIGHTINIUM_Z
	.2byte ITEM_POISONIUM_Z
	.2byte ITEM_GROUNDIUM_Z
	.2byte ITEM_FLYINIUM_Z
	.2byte ITEM_PSYCHIUM_Z
	.2byte ITEM_BUGINIUM_Z
	.2byte ITEM_ROCKIUM_Z
	.2byte ITEM_GHOSTIUM_Z
	.2byte ITEM_DRAGONIUM_Z
	.2byte ITEM_DARKINIUM_Z
	.2byte ITEM_STEELIUM_Z
	.2byte ITEM_FAIRIUM_Z
	.2byte ITEM_PIKANIUM_Z
	.2byte ITEM_EEVIUM_Z
	.2byte ITEM_SNORLIUM_Z
	.2byte ITEM_MEWNIUM_Z
	.2byte ITEM_DECIDIUM_Z
	.2byte ITEM_INCINIUM_Z
	.2byte ITEM_PRIMARIUM_Z
	.2byte ITEM_LYCANIUM_Z
	.2byte ITEM_MIMIKIUM_Z
	.2byte ITEM_KOMMONIUM_Z
	.2byte ITEM_TAPUNIUM_Z
	.2byte ITEM_SOLGANIUM_Z
	.2byte ITEM_LUNALIUM_Z
	.2byte ITEM_MARSHADIUM_Z
	.2byte ITEM_ALORAICHIUM_Z
	.2byte ITEM_PIKASHUNIUM_Z
	.2byte ITEM_ULTRANECROZIUM_Z
	.2byte ITEM_LIGHT_BALL
	.2byte ITEM_LEEK
	.2byte ITEM_THICK_CLUB
	.2byte ITEM_LUCKY_PUNCH
	.2byte ITEM_METAL_POWDER
	.2byte ITEM_QUICK_POWDER
	.2byte ITEM_DEEP_SEA_SCALE
	.2byte ITEM_DEEP_SEA_TOOTH
	.2byte ITEM_SOUL_DEW
	.2byte ITEM_ADAMANT_ORB
	.2byte ITEM_LUSTROUS_ORB
	.2byte ITEM_GRISEOUS_ORB
	.2byte ITEM_SEA_INCENSE
	.2byte ITEM_LAX_INCENSE
	.2byte ITEM_ODD_INCENSE
	.2byte ITEM_ROCK_INCENSE
	.2byte ITEM_FULL_INCENSE
	.2byte ITEM_WAVE_INCENSE
	.2byte ITEM_ROSE_INCENSE
	.2byte ITEM_LUCK_INCENSE
	.2byte ITEM_PURE_INCENSE
	.2byte ITEM_MACHO_BRACE
	.2byte ITEM_POWER_WEIGHT
	.2byte ITEM_POWER_BRACER
	.2byte ITEM_POWER_BELT
	.2byte ITEM_POWER_LENS
	.2byte ITEM_POWER_BAND
	.2byte ITEM_POWER_ANKLET
	.2byte ITEM_SILK_SCARF
	.2byte ITEM_CHARCOAL
	.2byte ITEM_MYSTIC_WATER
	.2byte ITEM_MAGNET
	.2byte ITEM_MIRACLE_SEED
	.2byte ITEM_NEVER_MELT_ICE
	.2byte ITEM_BLACK_BELT
	.2byte ITEM_POISON_BARB
	.2byte ITEM_SOFT_SAND
	.2byte ITEM_SHARP_BEAK
	.2byte ITEM_TWISTED_SPOON
	.2byte ITEM_SILVER_POWDER
	.2byte ITEM_HARD_STONE
	.2byte ITEM_SPELL_TAG
	.2byte ITEM_DRAGON_FANG
	.2byte ITEM_BLACK_GLASSES
	.2byte ITEM_METAL_COAT
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_CHOICE_SPECS
	.2byte ITEM_CHOICE_SCARF
	.2byte ITEM_FLAME_ORB
	.2byte ITEM_TOXIC_BEAKER
	.2byte ITEM_TOXIC_ORB
	.2byte ITEM_DAMP_ROCK
	.2byte ITEM_HEAT_ROCK
	.2byte ITEM_SMOOTH_ROCK
	.2byte ITEM_ICY_ROCK
	.2byte ITEM_ELECTRIC_SEED
	.2byte ITEM_PSYCHIC_SEED
	.2byte ITEM_MISTY_SEED
	.2byte ITEM_GRASSY_SEED
	.2byte ITEM_ABSORB_BULB
	.2byte ITEM_CELL_BATTERY
	.2byte ITEM_LUMINOUS_MOSS
	.2byte ITEM_SNOWBALL
	.2byte ITEM_BRIGHT_POWDER
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_QUICK_CLAW
	.2byte ITEM_SOOTHE_BELL
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_AMULET_COIN
	.2byte ITEM_CLEANSE_TAG
	.2byte ITEM_SMOKE_BALL
	.2byte ITEM_FOCUS_BAND
	.2byte ITEM_LUCKY_EGG
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_LEFTOVERS
	.2byte ITEM_SHELL_BELL
	.2byte ITEM_WIDE_LENS
	.2byte ITEM_MUSCLE_BAND
	.2byte ITEM_WISE_GLASSES
	.2byte ITEM_EXPERT_BELT
	.2byte ITEM_LIGHT_CLAY
	.2byte ITEM_LIFE_ORB
	.2byte ITEM_POWER_HERB
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_ZOOM_LENS
	.2byte ITEM_METRONOME
	.2byte ITEM_IRON_BALL
	.2byte ITEM_LAGGING_TAIL
	.2byte ITEM_DESTINY_KNOT
	.2byte ITEM_BLACK_SLUDGE
	.2byte ITEM_GRIP_CLAW
	.2byte ITEM_STICKY_BARB
	.2byte ITEM_SHED_SHELL
	.2byte ITEM_BIG_ROOT
	.2byte ITEM_RAZOR_CLAW
	.2byte ITEM_RAZOR_FANG
	.2byte ITEM_EVIOLITE
	.2byte ITEM_FLOAT_STONE
	.2byte ITEM_ROCKY_HELMET
	.2byte ITEM_AIR_BALLOON
	.2byte ITEM_RED_CARD
	.2byte ITEM_RING_TARGET
	.2byte ITEM_BINDING_BAND
	.2byte ITEM_EJECT_BUTTON
	.2byte ITEM_WEAKNESS_POLICY
	.2byte ITEM_ASSAULT_VEST
	.2byte ITEM_SAFETY_GOGGLES
	.2byte ITEM_ADRENALINE_ORB
	.2byte ITEM_TERRAIN_EXTENDER
	.2byte ITEM_PROTECTIVE_PADS
	.2byte ITEM_THROAT_SPRAY
	.2byte ITEM_EJECT_PACK
	.2byte ITEM_HEAVY_DUTY_BOOTS
	.2byte ITEM_BLUNDER_POLICY
	.2byte ITEM_ROOM_SERVICE
	.2byte ITEM_UTILITY_UMBRELLA
	.2byte ITEM_ABILITY_SHIELD
	.2byte ITEM_CLEAR_AMULET
	.2byte ITEM_PUNCHING_GLOVE
	.2byte ITEM_COVERT_CLOAK
	.2byte ITEM_LOADED_DICE
	.2byte ITEM_BOOSTER_ENERGY
	.2byte ITEM_MIRROR_HERB
	.2byte ITEM_BERSERK_GENE
	.2byte ITEM_FAIRY_FEATHER
	.2byte ITEM_CORNERSTONE_MASK
	.2byte ITEM_WELLSPRING_MASK
	.2byte ITEM_HEARTHFLAME_MASK
	.2byte ITEM_HEALTH_MOCHI
	.2byte ITEM_MUSCLE_MOCHI
	.2byte ITEM_RESIST_MOCHI
	.2byte ITEM_GENIUS_MOCHI
	.2byte ITEM_CLEVER_MOCHI
	.2byte ITEM_SWIFT_MOCHI
	.2byte ITEM_FRESH_START_MOCHI
	.2byte ITEM_CHERI_BERRY
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_PECHA_BERRY
	.2byte ITEM_RAWST_BERRY
	.2byte ITEM_ASPEAR_BERRY
	.2byte ITEM_LEPPA_BERRY
	.2byte ITEM_ORAN_BERRY
	.2byte ITEM_PERSIM_BERRY
	.2byte ITEM_LUM_BERRY
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_FIGY_BERRY
	.2byte ITEM_WIKI_BERRY
	.2byte ITEM_MAGO_BERRY
	.2byte ITEM_AGUAV_BERRY
	.2byte ITEM_IAPAPA_BERRY
	.2byte ITEM_RAZZ_BERRY
	.2byte ITEM_BLUK_BERRY
	.2byte ITEM_NANAB_BERRY
	.2byte ITEM_WEPEAR_BERRY
	.2byte ITEM_PINAP_BERRY
	.2byte ITEM_POMEG_BERRY
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_QUALOT_BERRY
	.2byte ITEM_HONDEW_BERRY
	.2byte ITEM_GREPA_BERRY
	.2byte ITEM_TAMATO_BERRY
	.2byte ITEM_CORNN_BERRY
	.2byte ITEM_MAGOST_BERRY
	.2byte ITEM_RABUTA_BERRY
	.2byte ITEM_NOMEL_BERRY
	.2byte ITEM_SPELON_BERRY
	.2byte ITEM_PAMTRE_BERRY
	.2byte ITEM_WATMEL_BERRY
	.2byte ITEM_DURIN_BERRY
	.2byte ITEM_BELUE_BERRY
	.2byte ITEM_CHILAN_BERRY
	.2byte ITEM_OCCA_BERRY
	.2byte ITEM_PASSHO_BERRY
	.2byte ITEM_WACAN_BERRY
	.2byte ITEM_RINDO_BERRY
	.2byte ITEM_YACHE_BERRY
	.2byte ITEM_CHOPLE_BERRY
	.2byte ITEM_KEBIA_BERRY
	.2byte ITEM_SHUCA_BERRY
	.2byte ITEM_COBA_BERRY
	.2byte ITEM_PAYAPA_BERRY
	.2byte ITEM_TANGA_BERRY
	.2byte ITEM_CHARTI_BERRY
	.2byte ITEM_KASIB_BERRY
	.2byte ITEM_HABAN_BERRY
	.2byte ITEM_COLBUR_BERRY
	.2byte ITEM_BABIRI_BERRY
	.2byte ITEM_ROSELI_BERRY
	.2byte ITEM_LIECHI_BERRY
	.2byte ITEM_GANLON_BERRY
	.2byte ITEM_SALAC_BERRY
	.2byte ITEM_PETAYA_BERRY
	.2byte ITEM_APICOT_BERRY
	.2byte ITEM_LANSAT_BERRY
	.2byte ITEM_STARF_BERRY
	.2byte ITEM_ENIGMA_BERRY
	.2byte ITEM_MICLE_BERRY
	.2byte ITEM_CUSTAP_BERRY
	.2byte ITEM_JABOCA_BERRY
	.2byte ITEM_ROWAP_BERRY
	.2byte ITEM_KEE_BERRY
	.2byte ITEM_MARANGA_BERRY
	.2byte ITEM_ENIGMA_BERRY_E_READER
	.2byte ITEM_NONE
PatinaLabDemo_MartText:
	.string "BATTLE ITEMS, TMs and BERRIES!$"

PatinaLabDemo_Intro_CORRODED:
	.string "Let this experiment teach you\n"
	.string "the effects of corrosion.$"
PatinaLabDemo_Intro_FROSTBITE:
	.string "Let this experiment teach you\n"
	.string "the effects of frostbite.$"
PatinaLabDemo_Intro_FROZEN:
	.string "Let this experiment teach you\n"
	.string "how freezing works.$"
PatinaLabDemo_Intro_EEVEE:
	.string "Let this experiment teach you\n"
	.string "about Eeveelutions.$"
PatinaLabDemo_Intro_REGIONAL:
	.string "Let this experiment teach you\n"
	.string "about regional adaptations.$"
PatinaLabDemo_Intro_CAPMON:
	.string "Let this experiment teach you\n"
	.string "about newly found species.$"
PatinaLabDemo_Intro_TOXRAIN:
	.string "Let this experiment teach you\n"
	.string "about Acid Rain.$"
PatinaLabDemo_Intro_TRICKROOM:
	.string "Let this experiment teach you\n"
	.string "how Trick Room works.$"
PatinaLabDemo_Intro_INVERSE:
	.string "Let this experiment teach you\n"
	.string "about inverse battles.$"

PatinaLabDemo_DemoDefeat:
	.string "Experiment complete.$"
PatinaLabDemo_NeedTwo:
	.string "Bring two usable POKéMON.$"

PatinaLabDemo_Battle_CORRODED::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_CORRODED, PatinaLabDemo_Intro_CORRODED, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_CORRODED::
	msgbox PatinaLabDemo_Sign_CORRODEDText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_CORRODEDText:
	.string "Corroded lowers a random stat\n"
	.string "each turn. Acid-type moves\p"
	.string "often inflict this condition.$"

PatinaLabDemo_Battle_FROSTBITE::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_FROSTBITE, PatinaLabDemo_Intro_FROSTBITE, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_FROSTBITE::
	msgbox PatinaLabDemo_Sign_FROSTBITEText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_FROSTBITEText:
	.string "Frostbite is Ice's version of\n"
	.string "Burn. It lowers Sp. Atk and\p"
	.string "deals damage each turn.$"

PatinaLabDemo_Battle_FROZEN::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_FROZEN, PatinaLabDemo_Intro_FROZEN, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_FROZEN::
	msgbox PatinaLabDemo_Sign_FROZENText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_FROZENText:
	.string "Frozen is Ice's version of\n"
	.string "Paralysis. It reduces Speed\p"
	.string "and may prevent a move.$"

PatinaLabDemo_Battle_EEVEE::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_EEVEE, PatinaLabDemo_Intro_EEVEE, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_EEVEE::
	msgbox PatinaLabDemo_Sign_EEVEEText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_EEVEEText:
	.string "Patina has an Eeveelution for\n"
	.string "every type, including the new\p"
	.string "Acid type!$"

PatinaLabDemo_Battle_REGIONAL::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_REGIONAL, PatinaLabDemo_Intro_REGIONAL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_REGIONAL::
	msgbox PatinaLabDemo_Sign_REGIONALText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_REGIONALText:
	.string "Pollution and heavy industry\n"
	.string "have changed Patina's ecology.\p"
	.string "Many POKéMON now specialize\n"
	.string "in new environments.$"

PatinaLabDemo_Battle_CAPmon::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_CAPMON, PatinaLabDemo_Intro_CAPMON, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_CAPmon::
	msgbox PatinaLabDemo_Sign_CAPmonText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_CAPmonText:
	.string "Many species once thought to\n"
	.string "be rumors have recently been\p"
	.string "discovered in Patina.$"

PatinaLabDemo_Battle_ToxRain::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_TOXRAIN, PatinaLabDemo_Intro_TOXRAIN, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_ToxRain::
	msgbox PatinaLabDemo_Sign_ToxRainText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_ToxRainText:
	.string "Acid Rain damages POKéMON\n"
	.string "each turn. Acid, Poison, Water\p"
	.string "and Ground types are immune.$"

PatinaLabDemo_Battle_TrickRoom::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_TRICKROOM, PatinaLabDemo_Intro_TRICKROOM, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_TrickRoom::
	msgbox PatinaLabDemo_Sign_TrickRoomText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_TrickRoomText:
	.string "Trick Room reverses Speed\n"
	.string "order within move priority.\p"
	.string "Slow POKéMON move first!$"

PatinaLabDemo_Battle_Inverse::
	setflag FLAG_TEMP_10
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_INVERSE, PatinaLabDemo_Intro_INVERSE, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	clearflag FLAG_TEMP_10
	release
	end
PatinaLabDemo_Sign_Inverse::
	msgbox PatinaLabDemo_Sign_InverseText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_InverseText:
	.string "This is an Inverse Battle!\n"
	.string "Weaknesses become resistances,\p"
	.string "and resistances and type\n"
	.string "immunities become weaknesses.$"

PatinaDemo2_AcidScientist::
	lock
	faceplayer
	msgbox PatinaDemo2_AcidFormat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PatinaDemo2_AcidSingles
	msgbox PatinaDemo2_AcidDoublePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaDemo2_AcidCancel
	goto PatinaDemo2_AcidDoubles
PatinaDemo2_AcidCancel:
	release
	end
PatinaDemo2_AcidSingles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_AcidS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_AcidS2
	goto PatinaDemo2_AcidS3
PatinaDemo2_AcidDoubles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_AcidD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_AcidD2
	goto PatinaDemo2_AcidD3
PatinaDemo2_AcidS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S1, PatinaDemo2_AcidIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S2, PatinaDemo2_AcidIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S3, PatinaDemo2_AcidIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D1, PatinaDemo2_AcidIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D2, PatinaDemo2_AcidIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D3, PatinaDemo2_AcidIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidFormat:
	.string "Would you like a singles battle?$"
PatinaDemo2_AcidDoublePrompt:
	.string "How about a doubles battle?$"
PatinaDemo2_AcidIntro:
	.string "Let us put Acid to the test!$"

PatinaDemo2_MagicScientist::
	lock
	faceplayer
	msgbox PatinaDemo2_MagicFormat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PatinaDemo2_MagicSingles
	msgbox PatinaDemo2_MagicDoublePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaDemo2_MagicCancel
	goto PatinaDemo2_MagicDoubles
PatinaDemo2_MagicCancel:
	release
	end
PatinaDemo2_MagicSingles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_MagicS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_MagicS2
	goto PatinaDemo2_MagicS3
PatinaDemo2_MagicDoubles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_MagicD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_MagicD2
	goto PatinaDemo2_MagicD3
PatinaDemo2_MagicS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S1, PatinaDemo2_MagicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S2, PatinaDemo2_MagicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S3, PatinaDemo2_MagicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D1, PatinaDemo2_MagicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D2, PatinaDemo2_MagicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D3, PatinaDemo2_MagicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicFormat:
	.string "Would you like a singles battle?$"
PatinaDemo2_MagicDoublePrompt:
	.string "How about a doubles battle?$"
PatinaDemo2_MagicIntro:
	.string "Let us put Magic to the test!$"

PatinaDemo2_MagicSign::
	msgbox PatinaDemo2_MagicSignText, MSGBOX_SIGN
	end
PatinaDemo2_MagicSignText:
	.string "Magic specialists enhance\n"
	.string "familiar spells and alter\p"
	.string "the battlefield.$"

PatinaDemo2_SoundScientist::
	lock
	faceplayer
	msgbox PatinaDemo2_SoundFormat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PatinaDemo2_SoundSingles
	msgbox PatinaDemo2_SoundDoublePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaDemo2_SoundCancel
	goto PatinaDemo2_SoundDoubles
PatinaDemo2_SoundCancel:
	release
	end
PatinaDemo2_SoundSingles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_SoundS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_SoundS2
	goto PatinaDemo2_SoundS3
PatinaDemo2_SoundDoubles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_SoundD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_SoundD2
	goto PatinaDemo2_SoundD3
PatinaDemo2_SoundS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S1, PatinaDemo2_SoundIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S2, PatinaDemo2_SoundIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S3, PatinaDemo2_SoundIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D1, PatinaDemo2_SoundIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D2, PatinaDemo2_SoundIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D3, PatinaDemo2_SoundIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundFormat:
	.string "Would you like a singles battle?$"
PatinaDemo2_SoundDoublePrompt:
	.string "How about a doubles battle?$"
PatinaDemo2_SoundIntro:
	.string "Let us put Sound to the test!$"

PatinaDemo2_SoundSign::
	msgbox PatinaDemo2_SoundSignText, MSGBOX_SIGN
	end
PatinaDemo2_SoundSignText:
	.string "Sound moves can coordinate\n"
	.string "allies and overwhelm foes.$"

PatinaDemo2_CrystalScientist::
	lock
	faceplayer
	msgbox PatinaDemo2_CrystalFormat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PatinaDemo2_CrystalSingles
	msgbox PatinaDemo2_CrystalDoublePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaDemo2_CrystalCancel
	goto PatinaDemo2_CrystalDoubles
PatinaDemo2_CrystalCancel:
	release
	end
PatinaDemo2_CrystalSingles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CrystalS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CrystalS2
	goto PatinaDemo2_CrystalS3
PatinaDemo2_CrystalDoubles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CrystalD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CrystalD2
	goto PatinaDemo2_CrystalD3
PatinaDemo2_CrystalS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S1, PatinaDemo2_CrystalIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S2, PatinaDemo2_CrystalIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S3, PatinaDemo2_CrystalIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D1, PatinaDemo2_CrystalIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D2, PatinaDemo2_CrystalIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D3, PatinaDemo2_CrystalIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalFormat:
	.string "Would you like a singles battle?$"
PatinaDemo2_CrystalDoublePrompt:
	.string "How about a doubles battle?$"
PatinaDemo2_CrystalIntro:
	.string "Let us test Crystal structures!$"

PatinaDemo2_CrystalSign::
	msgbox PatinaDemo2_CrystalSignText, MSGBOX_SIGN
	end
PatinaDemo2_CrystalSignText:
	.string "Sand raises Crystal Sp. Def.\n"
	.string "Meteor Shower lets Solar\p"
	.string "Prism strike without charging.$"

PatinaDemo2_CosmicScientist::
	lock
	faceplayer
	msgbox PatinaDemo2_CosmicFormat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PatinaDemo2_CosmicSingles
	msgbox PatinaDemo2_CosmicDoublePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaDemo2_CosmicCancel
	goto PatinaDemo2_CosmicDoubles
PatinaDemo2_CosmicCancel:
	release
	end
PatinaDemo2_CosmicSingles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CosmicS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CosmicS2
	goto PatinaDemo2_CosmicS3
PatinaDemo2_CosmicDoubles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CosmicD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CosmicD2
	goto PatinaDemo2_CosmicD3
PatinaDemo2_CosmicS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S1, PatinaDemo2_CosmicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S2, PatinaDemo2_CosmicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S3, PatinaDemo2_CosmicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D1, PatinaDemo2_CosmicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D2, PatinaDemo2_CosmicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D3, PatinaDemo2_CosmicIntro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicFormat:
	.string "Would you like a singles battle?$"
PatinaDemo2_CosmicDoublePrompt:
	.string "How about a doubles battle?$"
PatinaDemo2_CosmicIntro:
	.string "Let us explore the cosmos!$"

PatinaDemo2_CosmicSign::
	msgbox PatinaDemo2_CosmicSignText, MSGBOX_SIGN
	end
PatinaDemo2_CosmicSignText:
	.string "Cosmic moves bend space and\n"
	.string "time. Meteor Shower enhances\p"
	.string "Cosmic recovery.$"
