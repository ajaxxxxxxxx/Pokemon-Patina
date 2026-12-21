#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveTarget(MOVE_MILK_DRINK) == TARGET_USER_OR_ALLY);
    ASSUME(GetMoveEffect(MOVE_MILK_DRINK) == EFFECT_HEAL_PULSE);
}

SINGLE_BATTLE_TEST("Milk Drink heals the user for 50% HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_MILK_DRINK, target: player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MILK_DRINK, player);
        HP_BAR(player);
    } THEN {
        EXPECT(player->hp == 51);
    }
}

DOUBLE_BATTLE_TEST("Milk Drink heals the partner for 50% HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_MILK_DRINK, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MILK_DRINK, playerLeft);
        HP_BAR(playerRight);
    } THEN {
        EXPECT(playerRight->hp == 51);
    }
}

DOUBLE_BATTLE_TEST("Milk Drink heals the partner through protect")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerRight, MOVE_PROTECT); MOVE(playerLeft, MOVE_MILK_DRINK, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, playerRight);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MILK_DRINK, playerLeft);
        HP_BAR(playerRight);
    } THEN {
        EXPECT(playerRight->hp == 51);
    }
}

AI_SINGLE_BATTLE_TEST("AI considers Milk Drink for self recovery in singles")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MILTANK) { MaxHP(200); HP(40); Moves(MOVE_MILK_DRINK, MOVE_SPLASH); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_MILK_DRINK, target: opponent); }
    }
}

AI_DOUBLE_BATTLE_TEST("AI can target an injured partner with Milk Drink")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_DOUBLE_BATTLE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(5); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(6); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MILTANK) { Speed(50); Moves(MOVE_MILK_DRINK, MOVE_SPLASH); }
        OPPONENT(SPECIES_TAUROS) { Speed(30); MaxHP(200); HP(40); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponentLeft, MOVE_MILK_DRINK, target: opponentRight); }
    }
}
