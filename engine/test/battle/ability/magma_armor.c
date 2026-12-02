#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Magma Armor blocks Freeze and Frostbite")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ICE_BEAM; }
    PARAMETRIZE { move = MOVE_BLIZZARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CAMERUPT) { Ability(ABILITY_MAGMA_ARMOR); }
    } WHEN {
        TURN { MOVE(player, move); }
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}
