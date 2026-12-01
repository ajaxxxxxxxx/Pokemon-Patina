@ Assembly equivalent of scripts.pory; preserve demo interactions.
PatinaWilddemo_MapScripts::
	.byte 0

PatinaWilddemo_Defeat:
	.string "Well played!$"
PatinaWilddemo_NeedTwo:
	.string "Bring two usable POKéMON.$"
PatinaWilddemo_Battle_01::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_01, PatinaWilddemo_Battle_01Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_01Intro:
	.string "You'll never make it in the\n"
	.string "real Patina!$"

PatinaWilddemo_Battle_02::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_02, PatinaWilddemo_Battle_02Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_02Intro:
	.string "I can't wait to be in a full\n"
	.string "game build!$"

PatinaWilddemo_Battle_03::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_03, PatinaWilddemo_Battle_03Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_03Intro:
	.string "Let's see what you've got!$"

PatinaWilddemo_Battle_04::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_04, PatinaWilddemo_Battle_04Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_04Intro:
	.string "My team is ready for the full\n"
	.string "game!$"

PatinaWilddemo_Battle_05::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_05, PatinaWilddemo_Battle_05Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_05Intro:
	.string "Think you can beat this\n"
	.string "lineup?$"

PatinaWilddemo_Battle_06::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_06, PatinaWilddemo_Battle_06Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_06Intro:
	.string "This demo is just the\n"
	.string "beginning!$"

PatinaWilddemo_Battle_07::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_07, PatinaWilddemo_Battle_07Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_07Intro:
	.string "No excuses! Give me your best\n"
	.string "battle!$"

PatinaWilddemo_Battle_08::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_08, PatinaWilddemo_Battle_08Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_08Intro:
	.string "I hope I get a spot in the\n"
	.string "final game!$"

PatinaWilddemo_Battle_09::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_09, PatinaWilddemo_Battle_09Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_09Intro:
	.string "You call that a competitive\n"
	.string "team?$"

PatinaWilddemo_Battle_10::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_10, PatinaWilddemo_Battle_10Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_10Intro:
	.string "I've been waiting for a worthy\n"
	.string "opponent!$"

PatinaWilddemo_Battle_11::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_11, PatinaWilddemo_Battle_11Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_11Intro:
	.string "Show me what Patina can do!$"

PatinaWilddemo_Battle_12::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_12, PatinaWilddemo_Battle_12Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_12Intro:
	.string "Don't underestimate my team!$"

PatinaWilddemo_Battle_13::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_13, PatinaWilddemo_Battle_13Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_13Intro:
	.string "You'll never make it in the\n"
	.string "real Patina!$"

PatinaWilddemo_Battle_14::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_14, PatinaWilddemo_Battle_14Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_14Intro:
	.string "I can't wait to be in a full\n"
	.string "game build!$"

PatinaWilddemo_Battle_15::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_15, PatinaWilddemo_Battle_15Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_15Intro:
	.string "Let's see what you've got!$"

PatinaWilddemo_Battle_16::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_16, PatinaWilddemo_Battle_16Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_16Intro:
	.string "My team is ready for the full\n"
	.string "game!$"

PatinaWilddemo_Battle_17::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_17, PatinaWilddemo_Battle_17Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_17Intro:
	.string "Think you can beat this\n"
	.string "lineup?$"

PatinaWilddemo_Battle_18::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_18, PatinaWilddemo_Battle_18Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_18Intro:
	.string "This demo is just the\n"
	.string "beginning!$"

PatinaWilddemo_Battle_19::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_19, PatinaWilddemo_Battle_19Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_19Intro:
	.string "No excuses! Give me your best\n"
	.string "battle!$"

PatinaWilddemo_Battle_20::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_20, PatinaWilddemo_Battle_20Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_20Intro:
	.string "I hope I get a spot in the\n"
	.string "final game!$"

PatinaWilddemo_Battle_21::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_21, PatinaWilddemo_Battle_21Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_21Intro:
	.string "You call that a competitive\n"
	.string "team?$"

PatinaWilddemo_Battle_22::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_22, PatinaWilddemo_Battle_22Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_22Intro:
	.string "I've been waiting for a worthy\n"
	.string "opponent!$"

PatinaWilddemo_Battle_23::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_23, PatinaWilddemo_Battle_23Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_23Intro:
	.string "Show me what Patina can do!$"

PatinaWilddemo_Battle_24::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_24, PatinaWilddemo_Battle_24Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_24Intro:
	.string "Don't underestimate my team!$"

PatinaWilddemo_Battle_25::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_25, PatinaWilddemo_Battle_25Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_25Intro:
	.string "You'll never make it in the\n"
	.string "real Patina!$"

PatinaWilddemo_Battle_26::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_26, PatinaWilddemo_Battle_26Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_26Intro:
	.string "I can't wait to be in a full\n"
	.string "game build!$"

PatinaWilddemo_Battle_27::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_27, PatinaWilddemo_Battle_27Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_27Intro:
	.string "Let's see what you've got!$"

PatinaWilddemo_Battle_28::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_28, PatinaWilddemo_Battle_28Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_28Intro:
	.string "My team is ready for the full\n"
	.string "game!$"

PatinaWilddemo_Battle_29::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_29, PatinaWilddemo_Battle_29Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_29Intro:
	.string "Think you can beat this\n"
	.string "lineup?$"

PatinaWilddemo_Battle_30::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_30, PatinaWilddemo_Battle_30Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_30Intro:
	.string "This demo is just the\n"
	.string "beginning!$"

PatinaWilddemo_Battle_31::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_31, PatinaWilddemo_Battle_31Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_31Intro:
	.string "No excuses! Give me your best\n"
	.string "battle!$"

PatinaWilddemo_Battle_32::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_32, PatinaWilddemo_Battle_32Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_32Intro:
	.string "I hope I get a spot in the\n"
	.string "final game!$"

PatinaWilddemo_Battle_33::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_33, PatinaWilddemo_Battle_33Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_33Intro:
	.string "You call that a competitive\n"
	.string "team?$"

PatinaWilddemo_Battle_34::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_34, PatinaWilddemo_Battle_34Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_34Intro:
	.string "I've been waiting for a worthy\n"
	.string "opponent!$"

PatinaWilddemo_Battle_35::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_35, PatinaWilddemo_Battle_35Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_35Intro:
	.string "Show me what Patina can do!$"

PatinaWilddemo_Battle_36::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_36, PatinaWilddemo_Battle_36Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_36Intro:
	.string "Don't underestimate my team!$"

PatinaWilddemo_Battle_37::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_37, PatinaWilddemo_Battle_37Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_37Intro:
	.string "You'll never make it in the\n"
	.string "real Patina!$"

PatinaWilddemo_Battle_38::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_38, PatinaWilddemo_Battle_38Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_38Intro:
	.string "I can't wait to be in a full\n"
	.string "game build!$"

PatinaWilddemo_Battle_39::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_39, PatinaWilddemo_Battle_39Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_39Intro:
	.string "Let's see what you've got!$"

PatinaWilddemo_Battle_40::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_40, PatinaWilddemo_Battle_40Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_40Intro:
	.string "My team is ready for the full\n"
	.string "game!$"

PatinaWilddemo_Battle_41::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_41, PatinaWilddemo_Battle_41Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_41Intro:
	.string "Think you can beat this\n"
	.string "lineup?$"

PatinaWilddemo_Battle_42::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_42, PatinaWilddemo_Battle_42Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_42Intro:
	.string "This demo is just the\n"
	.string "beginning!$"

PatinaWilddemo_Battle_43::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_43, PatinaWilddemo_Battle_43Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_43Intro:
	.string "No excuses! Give me your best\n"
	.string "battle!$"

PatinaWilddemo_Battle_44::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_44, PatinaWilddemo_Battle_44Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_44Intro:
	.string "I hope I get a spot in the\n"
	.string "final game!$"

PatinaWilddemo_Battle_45::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_45, PatinaWilddemo_Battle_45Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_45Intro:
	.string "You call that a competitive\n"
	.string "team?$"

PatinaWilddemo_Battle_46::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_46, PatinaWilddemo_Battle_46Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_46Intro:
	.string "I've been waiting for a worthy\n"
	.string "opponent!$"

PatinaWilddemo_Battle_47::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_47, PatinaWilddemo_Battle_47Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaWilddemo_Battle_47Intro:
	.string "Show me what Patina can do!$"


