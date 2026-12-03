PatinaWilddemo_MapScripts::
	.byte 0

PatinaWilddemo_Defeat:
	.string "Well played!$"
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
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_03, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_04::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_04, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_05::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_05, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_06::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_06, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_07::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_07, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_08::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_08, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Battle_09::
	trainerbattle LOCALID_NONE, TRAINER_PATINA_WILD_09, PatinaWilddemo_Intro, PatinaWilddemo_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, PatinaWilddemo_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end

PatinaWilddemo_Intro:
	.string "Ready for a battle?$"
