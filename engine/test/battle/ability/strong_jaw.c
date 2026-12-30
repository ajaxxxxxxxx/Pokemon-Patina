#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Strong Jaw boosts Crystal Fang and Caustic Fang by 50%", s16 damage)
{
    enum Move move;
    enum Ability ability;
    PARAMETRIZE { move = MOVE_CRYSTAL_FANG; ability = ABILITY_STATIC; }
    PARAMETRIZE { move = MOVE_CRYSTAL_FANG; ability = ABILITY_STRONG_JAW; }
    PARAMETRIZE { move = MOVE_CAUSTIC_FANG; ability = ABILITY_STATIC; }
    PARAMETRIZE { move = MOVE_CAUSTIC_FANG; ability = ABILITY_STRONG_JAW; }

    GIVEN {
        PLAYER(SPECIES_RATAVOLT) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, FALSE), hit: TRUE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.5), results[3].damage);
    }
}
