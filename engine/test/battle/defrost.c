#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Patina Frozen: Fire spread moves do not thaw either target")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_FREEZE); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_FREEZE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_HEAT_WAVE, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HEAT_WAVE, playerLeft);
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
    } THEN {
        EXPECT_EQ(opponentLeft->status1 & STATUS1_FREEZE, STATUS1_FREEZE);
        EXPECT_EQ(opponentRight->status1 & STATUS1_FREEZE, STATUS1_FREEZE);
    }
}

SINGLE_BATTLE_TEST("Defrost: Scald does not thaw targets if user is asleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_FROSTBITE); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCALD); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCALD, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        HP_BAR(player);
    }
}
