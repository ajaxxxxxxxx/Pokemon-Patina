LittlerootTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Town00_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Town00_OnFrame
	.byte 0

Town00_OnTransition:
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	setflag FLAG_HIDE_TOWN00_ENIGMA
	setflag FLAG_HIDE_TOWN00_OVERACHIEVER
	setflag FLAG_HIDE_TOWN00_NATURALIST
	setflag FLAG_HIDE_TOWN00_OPPORTUNIST
	setvar VAR_TEMP_0, 0
	goto_if_set FLAG_TOWN00_RIVALS_COMPLETE, Town00_End
	copyvar VAR_TEMP_0, VAR_PLAYER_ADVENTURE_READY
	copyvar VAR_TEMP_1, VAR_TOWN00_ENIGMA_PENDING
Town00_End:
	end

@ Door exits can finish without firing a normal step event.
Town00_OnFrame:
	map_script_2 VAR_TEMP_1, 1, Town00_CheckDoor
	.2byte 0

Town00_CheckDoor:
	setvar VAR_TEMP_1, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 7, Town00_End
	goto_if_ne VAR_0x8005, 17, Town00_End
Town00_HackXPShare::
	goto_if_ne VAR_TOWN00_ENIGMA_PENDING, 1, Town00_End
	goto_if_unset FLAG_PATINA_RECEIVED_EXP_SHARE, Town00_End
	lockall
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HIDE_TOWN00_ENIGMA
	addobject LOCALID_ENIGMA_XPHack
	applymovement LOCALID_ENIGMA_XPHack, Town00_Reveal
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_WEST
	turnobject LOCALID_ENIGMA_XPHack, DIR_EAST
	playse SE_PIN
	applymovement LOCALID_ENIGMA_XPHack, Common_Movement_ExclamationMark
	waitmovement 0
	special GenerateEnigmaCodename
	msgbox Town00_Greeting, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ENIGMA_XPHack, Town00_Question
	waitmovement 0
	msgbox Town00_Hack, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_LOGIN
	waitse
	setflag FLAG_PATINA_EXP_SHARE
	msgbox Town00_Goodbye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ENIGMA_XPHack, Town00_Escape
	waitmovement 0
	removeobject LOCALID_ENIGMA_XPHack
	setvar VAR_TOWN00_ENIGMA_PENDING, 0
	releaseall
	end

Town00_Reveal:
	reveal_trainer
	step_end

Town00_Question:
	emote_question_mark
	step_end

Town00_Escape:
	face_down
	walk_down
	face_right
	.rept 5
	walk_right
	.endr
	face_up
	.rept 8
	walk_up
	.endr
	step_end

Town00_Greeting:
	.string "ENIGMA: Psst! I've been waiting\n"
	.string "for you…\p"
	.string "My fellow secret agent…\n"
	.string "{FONT_NARROW}{STR_VAR_1}{FONT_NORMAL}\p"
	.string "Did you get your EXP. SHARE?\n"
	.string "Hand it here.$"

Town00_Hack:
	.string "ENIGMA: No, no, no… You haven't\n"
	.string "hacked it yet?\p"
	.string "I can do it. Just move the…$"

Town00_Goodbye:
	.string "ENIGMA: There! Now all that EXP.\n"
	.string "stays on your team.\p"
	.string "You'll need every bit of it\n"
	.string "for what's coming.\p"
	.string "I'd better go before they spot me.\n"
	.string "See you soon, agent!$"

Town00_FirstRivalBattle::
	goto_if_ne VAR_PLAYER_ADVENTURE_READY, 1, Town00_End
	goto_if_set FLAG_TOWN00_RIVALS_COMPLETE, Town00_End
	lockall
	setvar VAR_TEMP_0, 0
	clearflag FLAG_HIDE_TOWN00_OVERACHIEVER
	clearflag FLAG_HIDE_TOWN00_NATURALIST
	clearflag FLAG_HIDE_TOWN00_OPPORTUNIST
	addobject LOCALID_FirstRivalBattle01
	addobject LOCALID_FirstRivalBattle02
	addobject LOCALID_FirstRivalBattle03
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8005, 19, Town00_From19
	goto_if_eq VAR_0x8005, 18, Town00_From18
	applymovement LOCALID_PLAYER, Town00_Walk17
	goto Town00_Meet
Town00_From19:
	applymovement LOCALID_PLAYER, Town00_Walk19
	goto Town00_Meet
Town00_From18:
	applymovement LOCALID_PLAYER, Town00_Walk18
Town00_Meet:
	waitmovement LOCALID_PLAYER
	turnobject LOCALID_FirstRivalBattle01, DIR_SOUTH
	msgbox Town00_Introductions, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_TOWN00_OVERACHIEVER, RIVAL_BATTLE_HEAL_AFTER, Town00_StudyLoss, Town00_StudyWin
	special HealPlayerParty
	msgbox Town00_StudyPlan, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FirstRivalBattle01, Town00_ExitWest
	waitmovement 0
	removeobject LOCALID_FirstRivalBattle01
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_FirstRivalBattle02, DIR_SOUTH
	msgbox Town00_NatureIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_TOWN00_NATURALIST, RIVAL_BATTLE_HEAL_AFTER, Town00_NatureLoss, Town00_NatureWin
	special HealPlayerParty
	msgbox Town00_NaturePlan, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FirstRivalBattle02, Town00_ExitEast
	waitmovement 0
	removeobject LOCALID_FirstRivalBattle02
	msgbox Town00_RichIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_TOWN00_OPPORTUNIST, RIVAL_BATTLE_HEAL_AFTER, Town00_RichLoss, Town00_RichWin
	special HealPlayerParty
	msgbox Town00_RichPlan, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FirstRivalBattle03, Town00_ExitSouth
	waitmovement 0
	removeobject LOCALID_FirstRivalBattle03
	@ The north connection still has Hoenn's forced starter rescue.
	setvar VAR_ROUTE101_STATE, 3
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_TOWN00_RIVALS_COMPLETE
	removeobject BlockPlayerLeft
	removeobject BlockPlayerRight
	releaseall
	end

Town00_Walk19:
	walk_up
Town00_Walk18:
	walk_up
Town00_Walk17:
	.rept 5
	walk_right
	.endr
	.rept 3
	walk_up
	.endr
	step_end

@ Join at (14,12), then take the clear lane at x=11 beyond the camera.
Town00_ExitSouth:
	walk_up
	walk_up
Town00_ExitEast:
	walk_left
	walk_left
Town00_ExitWest:
	.rept 3
	walk_left
	.endr
	.rept 5
	walk_up
	.endr
	step_end

Town00_Introductions:
	.string "YOUNGSTER: You must be {PLAYER}!\n"
	.string "HEMLOCK recruited us, too.\p"
	.string "LASS: GROOKEY and I were hoping\n"
	.string "you'd practice with us.\p"
	.string "RICH BOY: SQUIRTLE and I make\n"
	.string "three. Think you can take us all?\p"
	.string "LASS: One at a time! We'll heal\n"
	.string "everyone after each battle.\p"
	.string "YOUNGSTER: FENNEKIN and I call\n"
	.string "first match!$"

Town00_StudyLoss:
	.string "I didn't study that one!$"
Town00_StudyWin:
	.string "Just like in the book!$"
Town00_StudyPlan:
	.string "YOUNGSTER: I'm keeping notes on\n"
	.string "every battle, starting with ours.\p"
	.string "By the time I reach the LEAGUE,\n"
	.string "I'll have a plan for everyone!$"

Town00_NatureIntro:
	.string "LASS: GROOKEY's been drumming on\n"
	.string "my bag since you got here.\p"
	.string "All right, little guy. Our turn!$"
Town00_NatureLoss:
	.string "Still drumming, huh?$"
Town00_NatureWin:
	.string "Now that's a victory dance!$"
Town00_NaturePlan:
	.string "LASS: I'm heading for the woods.\n"
	.string "I want to hear what GROOKEY plays\l"
	.string "when the BUG POKéMON sing along.$"

Town00_RichIntro:
	.string "RICH BOY: My turn! SQUIRTLE,\n"
	.string "let's give our sponsors a show!$"
Town00_RichLoss:
	.string "We can edit that bit out.$"
Town00_RichWin:
	.string "Did anyone get that on film?$"
Town00_RichPlan:
	.string "RICH BOY: Well, potential sponsors.\p"
	.string "By my first BADGE, I'll have a\n"
	.string "company paying for my POKé BALLS!$"

Town00_Officer::
	msgbox Town00_Stop, MSGBOX_NPC
	end
Town00_Stop:
	.string "You'll need a partner and battle\n"
	.string "practice before you can leave.$"

LittlerootTown_EventScript_Boy::
	msgbox Town00_Boy, MSGBOX_NPC
	end
Town00_Boy:
	.string "PROF. HEMLOCK's lab is just west\n"
	.string "of here.$"

LittlerootTown_EventScript_Twin::
	msgbox LittlerootTown_Text_IfYouGoInGrassPokemonWillJumpOut, MSGBOX_NPC
	end

LittlerootTown_EventScript_BirchsLabSign::
	msgbox LittlerootTown_Text_ProfBirchsLab, MSGBOX_SIGN
	end

LittlerootTown_EventScript_BrendansHouseSign::
	lockall
	checkplayergender
	call_if_eq VAR_RESULT, TRAINER_GENDER_MALE, LittlerootTown_EventScript_PlayersHouseSignMale
	call_if_eq VAR_RESULT, TRAINER_GENDER_FEMALE, LittlerootTown_EventScript_BirchsHouseSignFemale
	releaseall
	end

LittlerootTown_EventScript_PlayersHouseSignMale::
	msgbox LittlerootTown_Text_PlayersHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_BirchsHouseSignFemale::
	msgbox LittlerootTown_Text_ProfBirchsHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_MaysHouseSign::
	lockall
	checkplayergender
	call_if_eq VAR_RESULT, TRAINER_GENDER_MALE, LittlerootTown_EventScript_BirchsHouseSignMale
	call_if_eq VAR_RESULT, TRAINER_GENDER_FEMALE, LittlerootTown_EventScript_PlayersHouseSignFemale
	releaseall
	end

LittlerootTown_EventScript_BirchsHouseSignMale::
	msgbox LittlerootTown_Text_ProfBirchsHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_PlayersHouseSignFemale::
	msgbox LittlerootTown_Text_PlayersHouse, MSGBOX_DEFAULT
	return

LittlerootTown_Text_IfYouGoInGrassPokemonWillJumpOut:
	.string "Um, um, um!\p"
	.string "If you go outside and go in the grass,\n"
	.string "wild POKéMON will jump out!$"

LittlerootTown_Text_ProfBirchsLab:
	.string "PROF. HEMLOCK'S LAB$"

LittlerootTown_Text_PlayersHouse:
	.string "{PLAYER}'s HOUSE$"

LittlerootTown_Text_ProfBirchsHouse:
	.string "PROF. BIRCH'S HOUSE$"

