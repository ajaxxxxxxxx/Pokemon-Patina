#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Eerie Surge sets Spooky Terrain on entry and lets Ghost hit grounded Normal")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_EERIE_SURGE); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_SHADOW_BALL); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_EERIE_SURGE);
        MESSAGE("The ground became spooky!");
        HP_BAR(opponent);
    }
}

DOUBLE_BATTLE_TEST("Herd Mentality shields both partners from each other's spread attacks")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_HERD_MENTALITY); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE); MOVE(playerRight, MOVE_SURF); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, playerLeft->maxHP);
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
        EXPECT_LT(opponentLeft->hp, opponentLeft->maxHP);
        EXPECT_LT(opponentRight->hp, opponentRight->maxHP);
    }
}

DOUBLE_BATTLE_TEST("Herd Mentality improves only the partner's accuracy")
{
    bool32 partner;
    PARAMETRIZE { partner = TRUE; }
    PARAMETRIZE { partner = FALSE; }
    PASSES_RANDOMLY(partner ? 99 : 90, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_ROCK_THROW) == 90);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_HERD_MENTALITY); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            if (partner) { MOVE(playerRight, MOVE_ROCK_THROW, target: opponentLeft); }
            else MOVE(playerLeft, MOVE_ROCK_THROW, target: opponentLeft);
        }
    } SCENE {
        HP_BAR(opponentLeft);
    }
}

DOUBLE_BATTLE_TEST("Herd Mentality copies a new burn before the partner's berry cures it")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_HERD_MENTALITY); }
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_LUM_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_WILL_O_WISP, target: playerRight); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_HERD_MENTALITY);
    } THEN {
        EXPECT_EQ(playerLeft->status1, STATUS1_BURN);
        EXPECT_EQ(playerRight->status1, 0);
    }
}

DOUBLE_BATTLE_TEST("Herd Mentality respects Electric immunity to paralysis")
{
    GIVEN {
        PLAYER(SPECIES_ZEBSTRIKA) { Ability(ABILITY_HERD_MENTALITY); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_THUNDER_WAVE, target: playerRight); }
    } THEN {
        EXPECT_EQ(playerLeft->status1, 0);
        EXPECT_EQ(playerRight->status1, STATUS1_PARALYSIS);
    }
}

DOUBLE_BATTLE_TEST("Herd Mentality ignores a status brought in from the bench")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_HERD_MENTALITY); }
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerRight, 2); }
    } THEN {
        EXPECT_EQ(playerLeft->status1, 0);
        EXPECT_EQ(playerRight->status1, STATUS1_BURN);
    }
}

DOUBLE_BATTLE_TEST("Herd Mentality keeps an existing status when its ally activates Flame Orb")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_HERD_MENTALITY); Status1(STATUS1_POISON); }
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_FLAME_ORB); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_EQ(playerLeft->status1, STATUS1_POISON);
        EXPECT_EQ(playerRight->status1, STATUS1_BURN);
    }
}
