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

SINGLE_BATTLE_TEST("Patina Frozen uses paralysis action RNG and cannot be thawed by fire moves")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_FREEZE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FLAME_WHEEL, WITH_RNG(RNG_PARALYSIS, TRUE)); }
        TURN { MOVE(opponent, MOVE_EMBER, hit: TRUE); MOVE(player, MOVE_FLAME_WHEEL, WITH_RNG(RNG_PARALYSIS, FALSE)); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_FLAME_WHEEL, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLAME_WHEEL, player);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_FREEZE, STATUS1_FREEZE);
    }
}
