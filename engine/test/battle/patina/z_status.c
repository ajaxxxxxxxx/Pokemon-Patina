#include "global.h"
#include "test/battle.h"
#include "battle_z_move.h"

SINGLE_BATTLE_TEST("Patina Z-Concentrate applies its boost to the original Sp. Atk before clearing remaining drops")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ACIDIUM_Z); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_CONFIDE); }
        TURN { MOVE(opponent, MOVE_TAIL_WHIP); }
        TURN { MOVE(player, MOVE_CONCENTRATE, gimmick: GIMMICK_Z_MOVE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Z-Liquefy clears old drops but retains both of its own defense drops")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ACIDIUM_Z); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TAIL_WHIP); }
        TURN { MOVE(opponent, MOVE_SCARY_FACE, hit: TRUE); }
        TURN { MOVE(player, MOVE_LIQUEFY, gimmick: GIMMICK_Z_MOVE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_EVASION], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Patina Z-Leach drains two distinct stats and only rewards successful changes")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ACIDIUM_Z); Speed(200); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Attack(150); Defense(60); SpAttack(50); SpDefense(40); Speed(130); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEACH, gimmick: GIMMICK_Z_MOVE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (ability == ABILITY_TELEPATHY));
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - (ability == ABILITY_TELEPATHY));
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Z-Neutralize cures its user and changes Poison typing to Normal")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ACIDIUM_Z); Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_EKANS) { Ability(ABILITY_SHED_SKIN); }
    } WHEN {
        TURN { MOVE(player, MOVE_NEUTRALIZE, gimmick: GIMMICK_Z_MOVE); }
    } THEN {
        EXPECT_EQ(player->status1, 0);
        EXPECT_EQ(opponent->types[0], TYPE_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Patina Unown Z-Metronome calls one ordinary attack or status move after changing five stats")
{
    enum Move called;
    PARAMETRIZE { called = MOVE_SCRATCH; }
    PARAMETRIZE { called = MOVE_SWORDS_DANCE; }
    GIVEN {
        PLAYER(SPECIES_UNOWN) { Item(ITEM_MAGICIUM_Z); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_METRONOME, gimmick: GIMMICK_Z_MOVE, WITH_RNG(RNG_METRONOME, called)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ZMOVE_ACTIVATE, player);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_BREAKNECK_BLITZ, player);
        ANIMATION(ANIM_TYPE_MOVE, called, player);
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, called, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_BREAKNECK_BLITZ, player);
        }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (called == MOVE_SWORDS_DANCE ? 4 : 2));
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("Patina Z-Transmutation swaps positive and negative stages along with types and abilities")
{
    GIVEN {
        PLAYER(SPECIES_VAPOREON) { Ability(ABILITY_WATER_ABSORB); Item(ITEM_MAGICIUM_Z); }
        OPPONENT(SPECIES_JOLTEON) { Ability(ABILITY_VOLT_ABSORB); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SAND_ATTACK); }
        TURN { MOVE(player, MOVE_TRANSMUTATION, gimmick: GIMMICK_Z_MOVE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_VOLT_ABSORB);
        EXPECT_EQ(player->types[0], TYPE_ELECTRIC);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE - 1);
    }
}

DOUBLE_BATTLE_TEST("Patina Z-Secret Ward heals the ally but charges the user half of maximum HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_MAGICIUM_Z); MaxHP(200); HP(150); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(180); HP(20); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SECRET_WARD, target: playerRight, gimmick: GIMMICK_Z_MOVE); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, 50);
        EXPECT_EQ(playerRight->hp, 180);
        EXPECT_EQ(playerRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 3);
        EXPECT_EQ(playerRight->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("Patina Z-Same Tempo copies status without removing it and respects immunity")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_IMMUNITY; }
    PARAMETRIZE { ability = ABILITY_OWN_TEMPO; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_SOUNDIUM_Z); Speed(100); Status1(STATUS1_POISON); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_SAME_TEMPO, gimmick: GIMMICK_Z_MOVE); }
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_POISON);
        EXPECT_EQ(opponent->status1, ability == ABILITY_TELEPATHY ? STATUS1_POISON : 0);
        EXPECT_EQ(opponent->speed, ability == ABILITY_OWN_TEMPO ? 50 : 75);
    }
}

SINGLE_BATTLE_TEST("Patina Cosmic sacrifice bonuses wait for the replacement that consumes the stored heal")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_HEALING_WISH; }
    PARAMETRIZE { move = MOVE_LUNAR_DANCE; }
    GIVEN {
        WITH_CONFIG(B_HEALING_WISH_SWITCH, GEN_9);
        PLAYER(SPECIES_CRESSELIA) { Item(ITEM_COSMIUM_Z); }
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WYNAUT) { HP(10); MaxHP(100); Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_Z_MOVE); SEND_OUT(player, 1); }
        TURN { SWITCH(player, 2); }
    } THEN {
        EXPECT_EQ(player->hp, 100);
        EXPECT_EQ(player->status1, 0);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (move == MOVE_LUNAR_DANCE));
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + (move == MOVE_LUNAR_DANCE));
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + (move == MOVE_LUNAR_DANCE));
    }
}
