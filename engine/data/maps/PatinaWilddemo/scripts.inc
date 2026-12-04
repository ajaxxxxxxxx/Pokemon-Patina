PatinaWilddemo_MapScripts::
	.byte 0

PatinaWilddemo_Intro:
	.string "Welcome to Patina!\n"
	.string "Let's battle!$"
PatinaWilddemo_Defeat:
	.string "I hope to see you in the\n"
	.string "next demo!$"
PatinaWilddemo_AceIntro:
	.string "Think you're the best?\n"
	.string "You've got to beat me first!$"
PatinaWilddemo_AceDefeat:
	.string "Good match, kid. See you\n"
	.string "in the full game.$"
PatinaWilddemo_NeedTwo:
	.string "Bring two usable POKéMON.$"

PatinaWilddemo_Battle_01::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_01, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_02::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_02, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_03::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_03, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_04::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_04, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_05::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_05, PatinaWilddemo_AceIntro, PatinaWilddemo_AceDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_06::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_06, PatinaWilddemo_AceIntro, PatinaWilddemo_AceDefeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
