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
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_BERRY_JUICE
	.2byte ITEM_EVERSTONE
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
	.2byte ITEM_EXP_SHARE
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
	.2byte ITEM_ADAMANT_CRYSTAL
	.2byte ITEM_GRISEOUS_CORE
	.2byte ITEM_LUSTROUS_GLOBE
	.2byte ITEM_BERSERK_GENE
	.2byte ITEM_FAIRY_FEATHER
	.2byte ITEM_CORNERSTONE_MASK
	.2byte ITEM_WELLSPRING_MASK
	.2byte ITEM_HEARTHFLAME_MASK
	.2byte ITEM_TOXIC_BEAKER
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_ABILITY_PATCH
	.2byte ITEM_TM_DRAGON_CLAW
	.2byte ITEM_TM_WATER_PULSE
	.2byte ITEM_TM_CALM_MIND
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
	.2byte ITEM_TM_FACADE
	.2byte ITEM_TM_SECRET_POWER
	.2byte ITEM_TM_REST
	.2byte ITEM_TM_STEEL_WING
	.2byte ITEM_TM_SKILL_SWAP
	.2byte ITEM_TM_OVERHEAT
	.2byte ITEM_TM_CORROSIVE_JET
	.2byte ITEM_TM_CHEMICAL_TORRENT
	.2byte ITEM_TM_CAUSTIC_BEAM
	.2byte ITEM_TM_CHEMICAL_BARRAGE
	.2byte ITEM_TM_CHEMICAL_CONTAMINATION
	.2byte ITEM_TM_ACID_RAIN
	.2byte ITEM_NONE
PatinaLabDemo_MartText:
	.string "Battle items, TMs and ULTRA BALLS for 1 each!$"
PatinaLabDemo_Stones::
	lock
	faceplayer
	msgbox PatinaLabDemo_StonesText, MSGBOX_DEFAULT
	pokemart PatinaLabDemo_StonesItems
	release
	end
	.align 2
PatinaLabDemo_StonesItems:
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
	.2byte ITEM_BUTTERFREEITE
	.2byte ITEM_EEVEEITE
	.2byte ITEM_CRUCIBELLITE
	.2byte ITEM_NONE
PatinaLabDemo_StonesText:
	.string "MEGA STONES for 1 each!$"
PatinaLabDemo_Berries::
	lock
	faceplayer
	msgbox PatinaLabDemo_BerriesText, MSGBOX_DEFAULT
	pokemart PatinaLabDemo_BerriesItems
	release
	end
	.align 2
PatinaLabDemo_BerriesItems:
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
	.2byte ITEM_NONE
PatinaLabDemo_BerriesText:
	.string "BERRIES for 1 each!$"


PatinaLabDemo_DemoDefeat:
	.string "Experiment complete!$"
PatinaLabDemo_NeedTwo:
	.string "Bring two usable POKéMON.$"
PatinaLabDemo_Battle_ACID_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_ACID_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_ACID_A::
	msgbox PatinaLabDemo_Sign_ACID_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_ACID_AText:
	.string "Acid typing: offense. Acid\n"
	.string "hits Grass hard. Water, Fire,\p"
	.string "Ground, Poison and Normal\n"
	.string "resist it. Try switching to a\p"
	.string "resistant partner.$"

PatinaLabDemo_Battle_ACID_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_ACID_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_ACID_B::
	msgbox PatinaLabDemo_Sign_ACID_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_ACID_BText:
	.string "Acid typing: defense. Acid\n"
	.string "resists Grass, Fighting and\p"
	.string "Poison. Water and Ground hit\n"
	.string "it hard. Acid attacks do not\p"
	.string "affect Acid types.$"

PatinaLabDemo_Battle_CORRODE_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_CORRODE_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_CORRODE_A::
	msgbox PatinaLabDemo_Sign_CORRODE_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_CORRODE_AText:
	.string "Corrode Scientist A. Corroded\n"
	.string "lowers a random combat stat\p"
	.string "each turn. Protect and\n"
	.string "recovery buy time for those\p"
	.string "reductions to accumulate.$"

PatinaLabDemo_Battle_CORRODE_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_CORRODE_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_CORRODE_B::
	msgbox PatinaLabDemo_Sign_CORRODE_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_CORRODE_BText:
	.string "Corrode Scientist B.\n"
	.string "Corrosive Touch may corrode a\p"
	.string "foe on contact. Contrary\n"
	.string "reverses stat drops, so a\p"
	.string "corroded Contrary user can\n"
	.string "gain stats.$"

PatinaLabDemo_Battle_RAIN_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_RAIN_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_RAIN_A::
	msgbox PatinaLabDemo_Sign_RAIN_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_RAIN_AText:
	.string "Acid Rain Lover A. Acidic\n"
	.string "Atmosphere starts Acid Rain.\p"
	.string "Acid, Water, Ground and\n"
	.string "Poison avoid its residual\p"
	.string "damage. This team uses an\n"
	.string "automatic setter.$"

PatinaLabDemo_Battle_RAIN_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_RAIN_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_RAIN_B::
	msgbox PatinaLabDemo_Sign_RAIN_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_RAIN_BText:
	.string "Acid Rain Lover B. Acid Rain\n"
	.string "can also be set by a move.\p"
	.string "Persistent can extend field\n"
	.string "effects. Weather Ball becomes\p"
	.string "Acid during Acid Rain.$"

PatinaLabDemo_Battle_BODY_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_BODY_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_BODY_A::
	msgbox PatinaLabDemo_Sign_BODY_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_BODY_AText:
	.string "Contact Defense A. Caustic\n"
	.string "Body may poison contact\p"
	.string "attackers. Corrosive Body may\n"
	.string "corrode them instead.\p"
	.string "Noncontact moves avoid both\n"
	.string "triggers.$"

PatinaLabDemo_Battle_BODY_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_BODY_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_BODY_B::
	msgbox PatinaLabDemo_Sign_BODY_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_BODY_BText:
	.string "Contact Offense B. Corrosive\n"
	.string "Touch rewards making contact.\p"
	.string "Caustic Rush strikes first;\n"
	.string "repeated contact can pressure\p"
	.string "targets with corrosion.$"

PatinaLabDemo_Battle_FIELD_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_FIELD_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_FIELD_A::
	msgbox PatinaLabDemo_Sign_FIELD_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_FIELD_AText:
	.string "Persistent Scientist A.\n"
	.string "Persistent extends supported\p"
	.string "field effects by two turns.\n"
	.string "Fidgit uses Trick Room to\p"
	.string "give slower partners the\n"
	.string "first move.$"

PatinaLabDemo_Battle_FIELD_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_FIELD_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_FIELD_B::
	msgbox PatinaLabDemo_Sign_FIELD_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_FIELD_BText:
	.string "Insistent Scientist B.\n"
	.string "Insistent blocks other\p"
	.string "Pokemon's field-changing\n"
	.string "moves. This team sets up a\p"
	.string "field effect first, then uses\n"
	.string "Shuckle to protect it.$"

PatinaLabDemo_Battle_LIGHT_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_LIGHT_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_LIGHT_A::
	msgbox PatinaLabDemo_Sign_LIGHT_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_LIGHT_AText:
	.string "Burning Brightly Technician\n"
	.string "A. Burning Brightly boosts\p"
	.string "its user's and ally's\n"
	.string "accuracy by 10 percent and\p"
	.string "protects their accuracy. Try\n"
	.string "powerful inaccurate attacks.$"

PatinaLabDemo_Battle_LIGHT_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_LIGHT_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_LIGHT_B::
	msgbox PatinaLabDemo_Sign_LIGHT_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_LIGHT_BText:
	.string "Burning Brightly Technician\n"
	.string "B. Burning Brightly can\p"
	.string "support physical attacks too.\n"
	.string "It helps against accuracy\p"
	.string "reduction and evasion\n"
	.string "effects, but moves can still\p"
	.string "miss.$"

PatinaLabDemo_Battle_MEGA_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_MEGA_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_MEGA_A::
	msgbox PatinaLabDemo_Sign_MEGA_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_MEGA_AText:
	.string "Mega Scientist A. Mega\n"
	.string "Jolteon gains Huge Power,\p"
	.string "changing a familiar special\n"
	.string "attacker into a physical or\p"
	.string "mixed threat. Priority\n"
	.string "bypasses its high Speed.$"

PatinaLabDemo_Battle_MEGA_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_MEGA_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_MEGA_B::
	msgbox PatinaLabDemo_Sign_MEGA_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_MEGA_BText:
	.string "Mega Scientist B. Mega\n"
	.string "Patinian Beedrill uses\p"
	.string "Precision Sting to boost weak\n"
	.string "attacks and secondary\p"
	.string "effects. Small attacks can\n"
	.string "become dangerous.$"

PatinaLabDemo_Battle_LEGEND_A::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_LEGEND_A, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_LEGEND_A::
	msgbox PatinaLabDemo_Sign_LEGEND_AText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_LEGEND_AText:
	.string "Legendary Scientist A.\n"
	.string "Vitriol is a pure Acid\p"
	.string "legendary with Acidic\n"
	.string "Atmosphere. Its rain puts\p"
	.string "steady pressure on nonimmune\n"
	.string "targets.$"

PatinaLabDemo_Battle_LEGEND_B::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_LAB_LEGEND_B, NULL, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaLabDemo_Sign_LEGEND_B::
	msgbox PatinaLabDemo_Sign_LEGEND_BText, MSGBOX_SIGN
	end
PatinaLabDemo_Sign_LEGEND_BText:
	.string "Legendary Scientist B.\n"
	.string "Solarceny uses Dark Aura to\p"
	.string "empower Dark attacks, while\n"
	.string "corrupted Celebi uses Acid\p"
	.string "coverage. These are different\n"
	.string "legendary threats.$"


