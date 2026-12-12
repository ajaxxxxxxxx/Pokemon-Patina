InsideOfTruck_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, InsideOfTruck_OnLoad
	map_script MAP_SCRIPT_ON_RESUME, InsideOfTruck_OnResume
	.byte 0

InsideOfTruck_OnLoad:
	setmetatile 4, 1, METATILE_InsideOfTruck_ExitLight_Top, FALSE
	setmetatile 4, 2, METATILE_InsideOfTruck_ExitLight_Mid, FALSE
	setmetatile 4, 3, METATILE_InsideOfTruck_ExitLight_Bottom, FALSE
	end

InsideOfTruck_OnResume:
	setstepcallback STEP_CB_TRUCK
	end

InsideOfTruck_EventScript_SetIntroFlags::
	lockall
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setrespawn HEAL_LOCATION_PATINA_LAB_DEMO
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_PC_LANETTE
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	giveitem ITEM_MEGA_RING, 1
	giveitem ITEM_Z_POWER_RING, 1
	giveitem ITEM_EXP_SHARE, 1
	setflag FLAG_PATINA_EXP_SHARE
	giveitem ITEM_TM_CASE, 1
	@ Starting party (3): level 50, neutral nature, perfect IVs, zero EVs.
	givemon SPECIES_DELPHOX, 50, ITEM_DELPHOXITE, ITEM_POKE_BALL, NATURE_HARDY, 0, MON_GENDER_RANDOM, 0, 0, 0, 0, 0, 0, 31, 31, 31, 31, 31, 31, MOVE_MYSTICAL_FIRE, MOVE_EERIE_SPELL, MOVE_WILL_O_WISP, MOVE_MAGICAL_LEAF
	givemon SPECIES_BLASTOISE, 50, ITEM_BLASTOISINITE, ITEM_POKE_BALL, NATURE_HARDY, 0, MON_GENDER_RANDOM, 0, 0, 0, 0, 0, 0, 31, 31, 31, 31, 31, 31, MOVE_WATER_PULSE, MOVE_FLASH_CANNON, MOVE_DARK_PULSE, MOVE_PROTECT
	givemon SPECIES_RILLABOOM, 50, ITEM_SOUNDIUM_Z, ITEM_POKE_BALL, NATURE_HARDY, 2, MON_GENDER_RANDOM, 0, 0, 0, 0, 0, 0, 31, 31, 31, 31, 31, 31, MOVE_DRUM_BEATING, MOVE_SONIC_SLAM, MOVE_GRASSY_GLIDE, MOVE_KNOCK_OFF
	setvar VAR_LITTLEROOT_INTRO_STATE, 1
	setdynamicwarp MAP_PATINA_LAB_DEMO, 6, 12
	releaseall
	end

InsideOfTruck_EventScript_MovingBox::
	msgbox InsideOfTruck_Text_BoxPrintedWithMonLogo, MSGBOX_SIGN
	end

InsideOfTruck_Text_BoxPrintedWithMonLogo:
	.string "The box is printed with a POKéMON logo.\p"
	.string "It's a POKéMON brand moving and\n"
	.string "delivery service.$"

