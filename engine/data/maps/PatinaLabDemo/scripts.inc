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
PatinaDemo2_AcidD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_ACID_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_AcidSign::
	signmsg
	msgbox PatinaDemo2_AcidSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_AcidSignText:
	.string "{FONT_NARROW}Acid corrodes its foes.\p"
	.string "Corroded lowers a random\n"
	.string "combat stat each turn.\l"
	.string "Contrary reverses these drops.\p"
	.string "Acid, Water, Ground and Poison\n"
	.string "types are immune to Corroded\l"
	.string "and Acid Rain damage.\p"
	.string "Acid attacks excel against\n"
	.string "Grass, Bug, Rock and Steel.\p"
	.string "Normal, Water, Ground, Dragon,\n"
	.string "Ghost, Cosmic and Poison\l"
	.string "resist Acid attacks.\p"
	.string "Acid resists Fighting, Poison,\n"
	.string "Rock and Steel. Water and\l"
	.string "Ground hit it hard.\p"
	.string "Acid is immune to Acid\n"
	.string "attacks.\p"
	.string "Corrosive Terrain blocks stat\n"
	.string "increases for grounded Pokemon\l"
	.string "and heals grounded Acid types.\p"
	.string "Toxic Beaker heals Acid types\n"
	.string "and corrodes eligible non-Acid\l"
	.string "types.\p"
	.string "Weather Ball becomes Acid in\n"
	.string "Acid Rain.$"

PatinaDemo2_MagicScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_MagicSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_MagicDoubles
	goto PatinaDemo2_Cancel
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
PatinaDemo2_MagicD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_MAGIC_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_MagicSign::
	signmsg
	msgbox PatinaDemo2_MagicSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_MagicSignText:
	.string "{FONT_NARROW}Magic Pokemon gain extra\n"
	.string "effects from certain Spell\l"
	.string "moves, even of other types.\p"
	.string "Mystical Fire breaks screens.\n"
	.string "Magical Leaf bypasses Protect.\l"
	.string "Confuse Ray can also Disable.\p"
	.string "Enchanted Terrain boosts Magic\n"
	.string "and Spell accuracy for\l"
	.string "grounded users.\p"
	.string "It doubles eligible secondary\n"
	.string "effect chances, except\l"
	.string "flinching.\p"
	.string "Spooky Terrain hurts grounded\n"
	.string "sleeping or Comatose Pokemon.\p"
	.string "It also lets Ghost attacks hit\n"
	.string "grounded Normal types.\p"
	.string "Magic attacks excel against\n"
	.string "Dragon and Crystal.\p"
	.string "Normal, Psychic, Ghost, Dark,\n"
	.string "Fairy and Steel resist Magic\l"
	.string "attacks.\p"
	.string "Magic resists Normal, Psychic,\n"
	.string "Ghost, Dark and Fairy. Crystal\l"
	.string "is its only weakness.\p"
	.string "Meteor Shower boosts Magic Sp.\n"
	.string "Def.$"

PatinaDemo2_SoundScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_SoundSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_SoundDoubles
	goto PatinaDemo2_Cancel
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
PatinaDemo2_SoundD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_SOUND_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_SoundSign::
	signmsg
	msgbox PatinaDemo2_SoundSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_SoundSignText:
	.string "{FONT_NARROW}Sound represents music, noise\n"
	.string "and destructive vibrations.\p"
	.string "Bug Buzz and Hyper Voice are\n"
	.string "sound-based, but are not\l"
	.string "Sound-type moves.\p"
	.string "Sound-based moves bypass\n"
	.string "Substitute but are blocked by\l"
	.string "Soundproof.\p"
	.string "Sound attacks excel against\n"
	.string "Psychic, Ice, Rock and\l"
	.string "Crystal.\p"
	.string "Cosmic, Flying, Dragon, Dark,\n"
	.string "Poison, Bug and Sound resist\l"
	.string "Sound attacks.\p"
	.string "Ghost is immune to Sound\n"
	.string "attacks.\p"
	.string "Sound resists Fighting and\n"
	.string "Sound. Fairy and Flying hit it\l"
	.string "hard.\p"
	.string "Ground and Sound deal neutral\n"
	.string "damage to each other.\p"
	.string "Rain, Sandstorm and Strong\n"
	.string "Winds weaken Sound-type\l"
	.string "attacks by 10%.$"

PatinaDemo2_CrystalScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CrystalSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CrystalDoubles
	goto PatinaDemo2_Cancel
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
PatinaDemo2_CrystalD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_CRYSTAL_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CrystalSign::
	signmsg
	msgbox PatinaDemo2_CrystalSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_CrystalSignText:
	.string "{FONT_NARROW}Crystal represents gems and\n"
	.string "naturally ordered structures.\p"
	.string "Crystal attacks excel against\n"
	.string "Magic, Dark, Ghost and\l"
	.string "Psychic.\p"
	.string "Fire, Water, Grass and Steel\n"
	.string "resist Crystal attacks.\p"
	.string "Crystal resists Normal,\n"
	.string "Flying, Bug, Fire and Ice.\l"
	.string "Poison attacks do not affect\l"
	.string "it.\p"
	.string "Magic, Dark, Ghost, Psychic\n"
	.string "and Sound hit Crystal hard.\p"
	.string "Sandstorm boosts Crystal Sp.\n"
	.string "Def by 50% and does not damage\l"
	.string "it.\p"
	.string "Solar Prism skips charging in\n"
	.string "harsh sunlight or Meteor\l"
	.string "Shower.$"

PatinaDemo2_CosmicScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_CosmicSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_CosmicDoubles
	goto PatinaDemo2_Cancel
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
PatinaDemo2_CosmicD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_COSMIC_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_CosmicSign::
	signmsg
	msgbox PatinaDemo2_CosmicSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_CosmicSignText:
	.string "{FONT_NARROW}Cosmic represents space, time\n"
	.string "and the laws of nature.\p"
	.string "Cosmic attacks excel against\n"
	.string "Dragon and Cosmic. Normal and\l"
	.string "Steel resist them.\p"
	.string "Cosmic resists Normal, Fire,\n"
	.string "Electric, Ice, Sound and Acid.\p"
	.string "Bug, Poison and Cosmic hit it\n"
	.string "hard.\p"
	.string "Meteor Shower boosts Cosmic\n"
	.string "and Magic Sp. Def by 50%.\p"
	.string "Cosmic Pokemon receive 12.5%\n"
	.string "more healing during Meteor\l"
	.string "Shower.\p"
	.string "Weather Ball becomes Cosmic\n"
	.string "and Moonlight heals more in\l"
	.string "Meteor Shower.\p"
	.string "Gravity, Future Sight and Doom\n"
	.string "Desire are Cosmic moves.$"

PatinaDemo2_RegionalScientist::
	call PatinaDemo2_ChooseBattle
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_RegionalSingles
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_RegionalDoubles
	goto PatinaDemo2_Cancel
PatinaDemo2_RegionalSingles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_RegionalS1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_RegionalS2
	goto PatinaDemo2_RegionalS3
PatinaDemo2_RegionalDoubles:
	random 3
	goto_if_eq VAR_RESULT, 0, PatinaDemo2_RegionalD1
	goto_if_eq VAR_RESULT, 1, PatinaDemo2_RegionalD2
	goto PatinaDemo2_RegionalD3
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
PatinaDemo2_RegionalD1:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D1, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD2:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D2, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalD3:
	trainerbattle LOCALID_NONE, TRAINER_PATINADEMO2_REGIONAL_D3, PatinaDemo2_Intro, PatinaLabDemo_DemoDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaLabDemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaDemo2_RegionalSign::
	signmsg
	msgbox PatinaDemo2_RegionalSignText, MSGBOX_SIGN
	normalmsg
	end
PatinaDemo2_RegionalSignText:
	.string "{FONT_NARROW}Patina regional forms may have\n"
	.string "new types, stats, moves,\l"
	.string "abilities and evolutions.\p"
	.string "Even familiar Pokemon may have\n"
	.string "been improved or retyped.\p"
	.string "This trainer also showcases\n"
	.string "rehabilitated Pokemon and\l"
	.string "fan-made CAP Pokemon.\p"
	.string "Do not assume familiar\n"
	.string "weaknesses!\p"
	.string "Frozen works like paralysis.\n"
	.string "It reduces Speed and can\l"
	.string "prevent actions.\p"
	.string "Frozen does not wear off or\n"
	.string "thaw from Fire moves.\p"
	.string "Frostbite works like a special\n"
	.string "burn. It halves Sp. Atk and\l"
	.string "damages HP each turn.\p"
	.string "Ice types and Pokemon with\n"
	.string "Magma Armor are immune to\l"
	.string "both.$"
