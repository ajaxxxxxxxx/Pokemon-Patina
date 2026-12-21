#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Frozen status does not expire over successive turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_FREEZE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 turn = 0; turn < 8; turn++)
            TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_FREEZE, STATUS1_FREEZE);
    }
}

SINGLE_BATTLE_TEST("Patina Frozen uses paralysis action RNG")
{
    PASSES_RANDOMLY(1, 4, RNG_PARALYSIS);
    GIVEN {
        WITH_CONFIG(B_PARALYSIS_CHANCE, GEN_9);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_FREEZE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Wobbuffet is frozen solid!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("Patina Frozen does not thaw from using or taking Fire moves")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_FREEZE); Speed(20); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_EMBER, hit: TRUE); MOVE(player, MOVE_FLAME_WHEEL, hit: TRUE, WITH_RNG(RNG_PARALYSIS, FALSE)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLAME_WHEEL, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_FREEZE, STATUS1_FREEZE);
    }
}
