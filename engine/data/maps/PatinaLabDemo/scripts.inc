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
PatinaLabDemo_Relearner::
	lock
	faceplayer
	msgbox PatinaLabDemo_RelearnPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaLabDemo_RelearnEnd
PatinaLabDemo_RelearnPick:
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, PatinaLabDemo_RelearnEnd
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, PatinaLabDemo_RelearnEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, PatinaLabDemo_RelearnEmpty
	msgbox PatinaLabDemo_RelearnWhich, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_RESULT, FALSE, PatinaLabDemo_RelearnEnd
	msgbox PatinaLabDemo_RelearnAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PatinaLabDemo_RelearnEnd
	goto PatinaLabDemo_RelearnPick
PatinaLabDemo_RelearnEnd:
	release
	end
PatinaLabDemo_RelearnEgg:
	msgbox PatinaLabDemo_RelearnEggText, MSGBOX_DEFAULT
	goto PatinaLabDemo_RelearnPick
PatinaLabDemo_RelearnEmpty:
	msgbox PatinaLabDemo_RelearnEmptyText, MSGBOX_DEFAULT
	goto PatinaLabDemo_RelearnPick
PatinaLabDemo_RelearnPrompt:
	.string "I'm the Move Relearner!\n"
	.string "Want a free lesson?$"
PatinaLabDemo_RelearnWhich:
	.string "Which move should I teach?$"
PatinaLabDemo_RelearnAgain:
	.string "Want another free lesson?$"
PatinaLabDemo_RelearnEggText:
	.string "That Egg needs to hatch first!$"
PatinaLabDemo_RelearnEmptyText:
	.string "This POKéMON has no moves\n"
	.string "to remember right now.$"

PatinaLabDemo_Mart::
	lock
	faceplayer
	msgbox PatinaLabDemo_MartText, MSGBOX_DEFAULT
	pokemart PatinaLabDemo_MartItems
	release
	end
	.align 2
PatinaLabDemo_MartItems:
	.2byte ITEM_QUICK_CLAW
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_BRIGHT_POWDER
	.2byte ITEM_FOCUS_BAND
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_LEFTOVERS
	.2byte ITEM_SHELL_BELL
	.2byte ITEM_ROCKY_HELMET
	.2byte ITEM_EVIOLITE
	.2byte ITEM_ASSAULT_VEST
	.2byte ITEM_AIR_BALLOON
	.2byte ITEM_HEAVY_DUTY_BOOTS
	.2byte ITEM_SAFETY_GOGGLES
	.2byte ITEM_COVERT_CLOAK
	.2byte ITEM_CLEAR_AMULET
	.2byte ITEM_ABILITY_SHIELD
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_CHOICE_SPECS
	.2byte ITEM_CHOICE_SCARF
	.2byte ITEM_LIFE_ORB
	.2byte ITEM_EXPERT_BELT
	.2byte ITEM_MUSCLE_BAND
	.2byte ITEM_WISE_GLASSES
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_WIDE_LENS
	.2byte ITEM_ZOOM_LENS
	.2byte ITEM_LOADED_DICE
	.2byte ITEM_METRONOME
	.2byte ITEM_PUNCHING_GLOVE
	.2byte ITEM_THROAT_SPRAY
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_POWER_HERB
	.2byte ITEM_WEAKNESS_POLICY
	.2byte ITEM_RED_CARD
	.2byte ITEM_EJECT_BUTTON
	.2byte ITEM_EJECT_PACK
	.2byte ITEM_MIRROR_HERB
	.2byte ITEM_ROOM_SERVICE
	.2byte ITEM_BLUNDER_POLICY
	.2byte ITEM_FLAME_ORB
	.2byte ITEM_TOXIC_ORB
	.2byte ITEM_TOXIC_BEAKER
	.2byte ITEM_BLACK_SLUDGE
	.2byte ITEM_LIGHT_CLAY
	.2byte ITEM_DAMP_ROCK
	.2byte ITEM_HEAT_ROCK
	.2byte ITEM_SMOOTH_ROCK
	.2byte ITEM_ICY_ROCK
	.2byte ITEM_TERRAIN_EXTENDER
	.2byte ITEM_ELECTRIC_SEED
	.2byte ITEM_GRASSY_SEED
	.2byte ITEM_MISTY_SEED
	.2byte ITEM_PSYCHIC_SEED
	.2byte ITEM_TM_FLAMETHROWER
	.2byte ITEM_TM_THUNDERBOLT
	.2byte ITEM_TM_ICE_BEAM
	.2byte ITEM_TM_PROTECT
	.2byte ITEM_TM_SHADOW_BALL
	.2byte ITEM_ORAN_BERRY
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_FIGY_BERRY
	.2byte ITEM_WIKI_BERRY
	.2byte ITEM_MAGO_BERRY
	.2byte ITEM_AGUAV_BERRY
	.2byte ITEM_IAPAPA_BERRY
	.2byte ITEM_CHERI_BERRY
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_PECHA_BERRY
	.2byte ITEM_RAWST_BERRY
	.2byte ITEM_ASPEAR_BERRY
	.2byte ITEM_PERSIM_BERRY
	.2byte ITEM_LUM_BERRY
	.2byte ITEM_LEPPA_BERRY
	.2byte ITEM_NONE
PatinaLabDemo_MartText:
	.string "Battle items, TMs and BERRIES!$"

PatinaDemo2_ChooseBattle:
	lock
	faceplayer
	message PatinaDemo2_Welcome
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PatinaDemo2_SingleOption, PatinaDemo2_DoubleOption, PatinaDemo2_CancelOption
	closemessage
	return

PatinaDemo2_Cancel:
	release
	end

PatinaDemo2_Welcome:
	.string "Welcome! What kind of battle\n"
	.string "would you like?$"
PatinaDemo2_SingleOption:
	.string "Single Battle$"
PatinaDemo2_DoubleOption:
	.string "Double Battle$"
PatinaDemo2_CancelOption:
	.string "Cancel$"
PatinaDemo2_Intro:
	.string "Let's put your team to the test!$"
PatinaLabDemo_DemoDefeat:
	.string "Experiment complete.$"
PatinaLabDemo_NeedTwo:
	.string "Bring two usable POKéMON.$"

PatinaDemo2_AcidScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_AcidSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_AcidDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_AcidSingles:
	random 5
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_AcidS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_AcidS2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_AcidS3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_AcidS4
	goto PatinaDemo2_AcidS5
PatinaDemo2_AcidDoubles:
	random 5
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_AcidD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_AcidD2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_AcidD3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_AcidD4
	goto PatinaDemo2_AcidD5
PatinaDemo2_AcidS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidS4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidS5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_S5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidSign::
	signmsg
	msgbox PatinaDemo2_AcidSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_AcidSignText:
	.string "{FONT_NARROW}Acid corrodes its foes.\p"
	.string "Corroded lowers a random combat stat each\n"
	.string "turn. Contrary reverses these drops.\p"
	.string "Acid, Water, Ground and Poison types are\n"
	.string "immune to Corroded and Acid Rain damage.\p"
	.string "Acid attacks excel against Grass, Bug, Rock\n"
	.string "and Steel.\p"
	.string "Normal, Water, Ground, Dragon, Ghost, Cosmic\n"
	.string "and Poison resist Acid attacks.\p"
	.string "Acid resists Fighting, Poison, Rock and Steel.\n"
	.string "Water and Ground hit it hard.\p"
	.string "Acid is immune to Acid attacks.\p"
	.string "Corrosive Terrain blocks stat increases for\n"
	.string "grounded Pokemon and heals grounded Acid\l"
	.string "types.\p"
	.string "Toxic Beaker heals Acid types and corrodes\n"
	.string "eligible non-Acid types.\p"
	.string "Weather Ball becomes Acid in Acid Rain.$"

PatinaDemo2_MagicScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_MagicSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_MagicDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_MagicSingles:
	random 4
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_MagicS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_MagicS2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_MagicS3
	goto PatinaDemo2_MagicS4
PatinaDemo2_MagicDoubles:
	random 4
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_MagicD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_MagicD2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_MagicD3
	goto PatinaDemo2_MagicD4
PatinaDemo2_MagicS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicS4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_S4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicSign::
	signmsg
	msgbox PatinaDemo2_MagicSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_MagicSignText:
	.string "{FONT_NARROW}Magic Pokemon gain extra effects from\n"
	.string "certain Spell moves, even of other types.\p"
	.string "Mystical Fire breaks screens. Magical Leaf\n"
	.string "bypasses Protect. Confuse Ray can also\l"
	.string "Disable.\p"
	.string "Enchanted Terrain boosts Magic and Spell\n"
	.string "accuracy for grounded users.\p"
	.string "It doubles eligible secondary effect chances,\n"
	.string "except flinching.\p"
	.string "Spooky Terrain hurts grounded sleeping or\n"
	.string "Comatose Pokemon.\p"
	.string "It also lets Ghost attacks hit grounded\n"
	.string "Normal types.\p"
	.string "Magic attacks excel against Dragon and\n"
	.string "Crystal.\p"
	.string "Normal, Psychic, Ghost, Dark, Fairy and Steel\n"
	.string "resist Magic attacks.\p"
	.string "Magic resists Normal, Psychic, Ghost, Dark and\n"
	.string "Fairy. Crystal is its only weakness.\p"
	.string "Meteor Shower boosts Magic Sp. Def.$"

PatinaDemo2_SoundScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_SoundSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_SoundDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_SoundSingles:
	random 5
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_SoundS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_SoundS2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_SoundS3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_SoundS4
	goto PatinaDemo2_SoundS5
PatinaDemo2_SoundDoubles:
	random 4
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_SoundD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_SoundD2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_SoundD3
	goto PatinaDemo2_SoundD4
PatinaDemo2_SoundS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundS4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundS5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_S5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundSign::
	signmsg
	msgbox PatinaDemo2_SoundSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_SoundSignText:
	.string "{FONT_NARROW}Sound represents music, noise and\n"
	.string "destructive vibrations.\p"
	.string "Bug Buzz and Hyper Voice are sound-based, but\n"
	.string "are not Sound-type moves.\p"
	.string "Sound-based moves bypass Substitute but are\n"
	.string "blocked by Soundproof.\p"
	.string "Sound attacks excel against Psychic, Ice,\n"
	.string "Rock and Crystal.\p"
	.string "Cosmic, Flying, Dragon, Dark, Poison, Bug and\n"
	.string "Sound resist Sound attacks.\p"
	.string "Ghost is immune to Sound attacks.\p"
	.string "Sound resists Fighting and Sound. Fairy and\n"
	.string "Flying hit it hard.\p"
	.string "Ground and Sound deal neutral damage to each\n"
	.string "other.\p"
	.string "Rain, Sandstorm and Strong Winds weaken\n"
	.string "Sound-type attacks by 10%.$"

PatinaDemo2_CrystalScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CrystalSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CrystalDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_CrystalSingles:
	random 5
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CrystalS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CrystalS2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_CrystalS3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_CrystalS4
	goto PatinaDemo2_CrystalS5
PatinaDemo2_CrystalDoubles:
	random 5
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CrystalD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CrystalD2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_CrystalD3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_CrystalD4
	goto PatinaDemo2_CrystalD5
PatinaDemo2_CrystalS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalS4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalS5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_S5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalSign::
	signmsg
	msgbox PatinaDemo2_CrystalSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_CrystalSignText:
	.string "{FONT_NARROW}Crystal represents gems and naturally\n"
	.string "ordered structures.\p"
	.string "Crystal attacks excel against Magic, Dark,\n"
	.string "Ghost and Psychic.\p"
	.string "Fire, Water, Grass and Steel resist Crystal\n"
	.string "attacks.\p"
	.string "Crystal resists Normal, Flying, Bug, Fire and\n"
	.string "Ice. Poison attacks do not affect it.\p"
	.string "Magic, Dark, Ghost, Psychic and Sound hit\n"
	.string "Crystal hard.\p"
	.string "Sandstorm boosts Crystal Sp. Def by 50% and\n"
	.string "does not damage it.\p"
	.string "Solar Prism skips charging in harsh sunlight\n"
	.string "or Meteor Shower.$"

PatinaDemo2_CosmicScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CosmicSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CosmicDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_CosmicSingles:
	random 4
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CosmicS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CosmicS2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_CosmicS3
	goto PatinaDemo2_CosmicS4
PatinaDemo2_CosmicDoubles:
	random 4
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CosmicD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CosmicD2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_CosmicD3
	goto PatinaDemo2_CosmicD4
PatinaDemo2_CosmicS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicS4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_S4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicSign::
	signmsg
	msgbox PatinaDemo2_CosmicSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_CosmicSignText:
	.string "{FONT_NARROW}Cosmic represents space, time and the laws of\n"
	.string "nature.\p"
	.string "Cosmic attacks excel against Dragon and\n"
	.string "Cosmic. Normal and Steel resist them.\p"
	.string "Cosmic resists Normal, Fire, Electric, Ice,\n"
	.string "Sound and Acid.\p"
	.string "Bug, Poison and Cosmic hit it hard.\p"
	.string "Meteor Shower boosts Cosmic and Magic Sp. Def\n"
	.string "by 50%.\p"
	.string "Cosmic Pokemon receive 12.5% more healing\n"
	.string "during Meteor Shower.\p"
	.string "Weather Ball becomes Cosmic and Moonlight\n"
	.string "heals more in Meteor Shower.\p"
	.string "Gravity, Future Sight and Doom Desire are\n"
	.string "Cosmic moves.$"

PatinaDemo2_RegionalScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_RegionalSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_RegionalDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_RegionalSingles:
	random 6
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_RegionalS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_RegionalS2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_RegionalS3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_RegionalS4
	goto_if_eq VAR_RESULT, 4, PatinaDemo2_RegionalS5
	goto PatinaDemo2_RegionalS6
PatinaDemo2_RegionalDoubles:
	random 6
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_RegionalD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_RegionalD2
	goto_if_eq VAR_RESULT, 2, PatinaDemo2_RegionalD3
	goto_if_eq VAR_RESULT, 3, PatinaDemo2_RegionalD4
	goto_if_eq VAR_RESULT, 4, PatinaDemo2_RegionalD5
	goto PatinaDemo2_RegionalD6
PatinaDemo2_RegionalS1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_S1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalS2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_S2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalS3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_S3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalS4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_S4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalS5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_S5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalS6:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_S6, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD4:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D4, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD5:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D5, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD6:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D6, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalSign::
	signmsg
	msgbox PatinaDemo2_RegionalSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_RegionalSignText:
	.string "{FONT_NARROW}Patina regional forms may have new types,\n"
	.string "stats, moves, abilities and evolutions.\p"
	.string "Even familiar Pokemon may have been improved\n"
	.string "or retyped.\p"
	.string "This trainer also showcases rehabilitated\n"
	.string "Pokemon and fan-made CAP Pokemon.\p"
	.string "Do not assume familiar weaknesses!\p"
	.string "Frozen works like paralysis. It reduces Speed\n"
	.string "and can prevent actions.\p"
	.string "Frozen does not wear off or thaw from Fire\n"
	.string "moves.\p"
	.string "Frostbite works like a special burn. It halves\n"
	.string "Sp. Atk and damages HP each turn.\p"
	.string "Ice types and Pokemon with Magma Armor are\n"
	.string "immune to both.$"
