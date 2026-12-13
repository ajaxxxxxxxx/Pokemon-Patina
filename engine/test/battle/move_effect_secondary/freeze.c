#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Powder Snow inflicts Frostbite in Patina")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_POWDER_SNOW, MOVE_EFFECT_FROSTBITE));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER_SNOW, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, STATUS1_FROSTBITE);
    }
}

SINGLE_BATTLE_TEST("Powder Snow cannot inflict Frostbite on Ice types")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SNORUNT);
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER_SNOW, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, 0);
    }
}

SINGLE_BATTLE_TEST("Frozen and Frostbite cannot be inflicted in Sunlight")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_BLIZZARD; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY, hit: TRUE); MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, 0);
    }
}

SINGLE_BATTLE_TEST("Freezing Glare inflicts Frozen on Psychic types in Patina")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_FREEZING_GLARE, MOVE_EFFECT_FREEZE));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FREEZING_GLARE, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, STATUS1_FREEZE);
    }
}
