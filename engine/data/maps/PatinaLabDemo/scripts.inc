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
	.2byte ITEM_BUTTERFREEITE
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
	.string "MEGA STONES, BALLS and TMs!$"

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
