#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Magic Curse respects Protect and Substitute, with Infiltrator bypassing only Substitute")
{
    bool32 infiltrator, protect;
    PARAMETRIZE { infiltrator = FALSE; protect = FALSE; }
    PARAMETRIZE { infiltrator = FALSE; protect = TRUE; }
    PARAMETRIZE { infiltrator = TRUE; protect = FALSE; }
    PARAMETRIZE { infiltrator = TRUE; protect = TRUE; }

    GIVEN {
        PLAYER(SPECIES_DELPHOX) { Ability(ABILITY_BLAZE); }
        OPPONENT(SPECIES_CROBAT) { Ability(ABILITY_INFILTRATOR); }
    } WHEN {
        TURN {
            MOVE(player, infiltrator ? MOVE_ROLE_PLAY : MOVE_CELEBRATE);
            MOVE(opponent, MOVE_CELEBRATE);
        }
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            MOVE(opponent, protect ? MOVE_CELEBRATE : MOVE_SUBSTITUTE);
        }
        TURN {
            MOVE(player, MOVE_CURSE);
            MOVE(opponent, protect ? MOVE_PROTECT : MOVE_CELEBRATE);
        }
    } THEN {
        EXPECT_EQ(player->ability, infiltrator ? ABILITY_INFILTRATOR : ABILITY_BLAZE);
        if (infiltrator && !protect)
            EXPECT_NE(opponent->ability, ABILITY_INFILTRATOR);
        else
            EXPECT_EQ(opponent->ability, ABILITY_INFILTRATOR);
    }
}

SINGLE_BATTLE_TEST("Magic Bounce returns the ability change even from a Psychic or Ghost reflector")
{
    bool32 sableye;
    PARAMETRIZE { sableye = FALSE; }
    PARAMETRIZE { sableye = TRUE; }

    GIVEN {
        PLAYER(SPECIES_DELPHOX) { Ability(ABILITY_BLAZE); }
        if (sableye) {
            OPPONENT(SPECIES_SABLEYE) { Item(ITEM_SABLENITE); }
        } else {
            OPPONENT(SPECIES_ESPEON) { Ability(ABILITY_MAGIC_BOUNCE); }
        }
    } WHEN {
        TURN {
            if (sableye)
                MOVE(opponent, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
            else
                MOVE(opponent, MOVE_CELEBRATE);
            MOVE(player, MOVE_CURSE);
        }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_MAGIC_BOUNCE);
    } THEN {
        EXPECT_NE(player->ability, ABILITY_BLAZE);
        EXPECT_EQ(opponent->ability, ABILITY_MAGIC_BOUNCE);
        EXPECT_EQ(opponent->hp, opponent->maxHP);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Mold Breaker bypasses Magic Bounce for Magic Curse and switching restores the target's ability")
{
    bool32 switchBack;
    PARAMETRIZE { switchBack = FALSE; }
    PARAMETRIZE { switchBack = TRUE; }

    GIVEN {
        PLAYER(SPECIES_DELPHOX) { Ability(ABILITY_BLAZE); }
        OPPONENT(SPECIES_HAXORUS) { Ability(ABILITY_MOLD_BREAKER); }
        OPPONENT(SPECIES_ESPEON) { Ability(ABILITY_MAGIC_BOUNCE); }
    } WHEN {
        TURN { MOVE(player, MOVE_ROLE_PLAY); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CURSE); }
        if (switchBack) {
            TURN { SWITCH(opponent, 0); MOVE(player, MOVE_CELEBRATE); }
            TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
        }
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_MOLD_BREAKER);
        if (switchBack)
            EXPECT_EQ(opponent->ability, ABILITY_MAGIC_BOUNCE);
        else
            EXPECT_NE(opponent->ability, ABILITY_MAGIC_BOUNCE);
    }
}

SINGLE_BATTLE_TEST("Protect and Magic Bounce do not change ordinary or Ghost Curse")
{
    enum Species user;
    PARAMETRIZE { user = SPECIES_SNORLAX; }
    PARAMETRIZE { user = SPECIES_GENGAR; }

    GIVEN {
        PLAYER(user);
        OPPONENT(SPECIES_ESPEON) { Ability(ABILITY_MAGIC_BOUNCE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_PROTECT); MOVE(player, MOVE_CURSE); }
    } THEN {
        EXPECT_EQ(opponent->ability, ABILITY_MAGIC_BOUNCE);
        if (user == SPECIES_GENGAR) {
            EXPECT_EQ((bool32)opponent->volatiles.cursed, TRUE);
        } else {
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        }
    }
}
