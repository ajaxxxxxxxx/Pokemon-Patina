#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Patina Insistent blocks ally and opponent field moves but permits its own")
{
    enum Move own, other;
    PARAMETRIZE { own = MOVE_RAIN_DANCE; other = MOVE_SUNNY_DAY; }
    PARAMETRIZE { own = MOVE_ELECTRIC_TERRAIN; other = MOVE_MISTY_TERRAIN; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_INSISTENT); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(80); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(60); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(40); }
    } WHEN {
        TURN { MOVE(playerLeft, own, hit: TRUE); MOVE(playerRight, other, hit: TRUE); MOVE(opponentLeft, other, hit: TRUE); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_INSISTENT);
        MESSAGE("Wobbuffet insists on this battle!");
        ANIMATION(ANIM_TYPE_MOVE, own, playerLeft);
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, other, playerRight);
            ANIMATION(ANIM_TYPE_MOVE, other, opponentLeft);
        }
        MESSAGE("Wobbuffet's Insistent prevented the field from changing!");
        MESSAGE("Wobbuffet's Insistent prevented the field from changing!");
    }
}

SINGLE_BATTLE_TEST("Patina Persistent extends weather from five to seven turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_PERSISTENT); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_DANCE, hit: TRUE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        for (u32 turn = 0; turn < 6; turn++)
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        MESSAGE("The rain stopped.");
    }
}

SINGLE_BATTLE_TEST("Patina Persistent extends terrain from five to seven turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_PERSISTENT); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_ENCHANTED_TERRAIN, hit: TRUE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        for (u32 turn = 0; turn < 7; turn++)
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        MESSAGE("The magic terrain faded.");
    }
}

SINGLE_BATTLE_TEST("Patina Insistent recognizes terrain removal at the new effect timing")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_INSISTENT; }
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_ICE_SPINNER, MOVE_EFFECT_REMOVE_TERRAIN));
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); Speed(100); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_ENCHANTED_TERRAIN); }
        TURN { MOVE(opponent, MOVE_ICE_SPINNER, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ((u32)gFieldTimers.terrain, ability == ABILITY_INSISTENT ? B_TERRAIN_ENCHANTED : B_TERRAIN_NONE);
    }
}
