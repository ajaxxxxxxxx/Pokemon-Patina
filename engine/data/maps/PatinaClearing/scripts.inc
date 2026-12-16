PatinaClearing_MapScripts::
	.byte 0

PatinaClearing_Overachiever::
	lock
	faceplayer
	trainerbattle LOCALID_NONE, TRAINER_PATINA_CLEARING_OVERACHIEVER, PatinaClearing_OverachieverIntro, PatinaClearing_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaClearing_OverachieverIntro:
	.string "I'm your rival, the\n"
	.string "Overachiever Trainer!\p"
	.string "I'm going to prove I'm the\n"
	.string "best kid for the Professor's\l"
	.string "job, and beat the Elite Four!$"

PatinaClearing_Naturalist::
	lock
	faceplayer
	trainerbattle LOCALID_NONE, TRAINER_PATINA_CLEARING_NATURALIST, PatinaClearing_NaturalistIntro, PatinaClearing_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaClearing_NaturalistIntro:
	.string "I'm your rival, the\n"
	.string "Naturalist Trainer!\p"
	.string "I'm going to prove I'm the\n"
	.string "best kid for the Professor's\l"
	.string "job, and beat the Elite Four!$"

PatinaClearing_Opportunist::
	lock
	faceplayer
	trainerbattle LOCALID_NONE, TRAINER_PATINA_CLEARING_OPPORTUNIST, PatinaClearing_OpportunistIntro, PatinaClearing_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaClearing_OpportunistIntro:
	.string "I'm your rival, the\n"
	.string "Opportunist Trainer!\p"
	.string "I'm going to prove I'm the\n"
	.string "best kid for the Professor's\l"
	.string "job, and beat the Elite Four!$"

PatinaClearing_Enigma::
	lock
	faceplayer
	special GenerateEnigmaCodename
	msgbox PatinaClearing_EnigmaGreeting, MSGBOX_DEFAULT
	trainerbattle LOCALID_NONE, TRAINER_PATINA_CLEARING_ENIGMA, PatinaClearing_EnigmaIntro, PatinaClearing_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	release
	end
PatinaClearing_EnigmaGreeting:
	.string "Aha! I've caught you...\n"
	.string "{FONT_NARROW}{STR_VAR_1}{FONT_NORMAL}$"
PatinaClearing_EnigmaIntro:
	.string "You can\'t fool me!\n"
	.string "Show me what you\'ve got!$"

PatinaClearing_Defeat:
	.string "Good battle!$"
