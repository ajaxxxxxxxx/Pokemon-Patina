#include "global.h"
#include "test/battle.h"
#include "battle_util.h"

SINGLE_BATTLE_TEST("Patina Extremophile blocks burn, Frozen and Frostbite but permits poison")
{
    enum MoveEffect effect;
    PARAMETRIZE { effect = MOVE_EFFECT_BURN; }
    PARAMETRIZE { effect = MOVE_EFFECT_FREEZE; }
    PARAMETRIZE { effect = MOVE_EFFECT_FROSTBITE; }

    GIVEN {
        PLAYER(SPECIES_CRADILY) { Ability(ABILITY_EXTREMOPHILE); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(opponent, MOVE_WILL_O_WISP, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
        EXPECT(CanSetNonVolatileStatus(B_BATTLER_1, B_BATTLER_0, ABILITY_NONE, ABILITY_NONE, effect, CHECK_TRIGGER));
        EXPECT(!CanSetNonVolatileStatus(B_BATTLER_1, B_BATTLER_0, ABILITY_NONE, player->ability, effect, CHECK_TRIGGER));
        EXPECT(CanSetNonVolatileStatus(B_BATTLER_1, B_BATTLER_0, ABILITY_NONE, player->ability, MOVE_EFFECT_POISON, CHECK_TRIGGER));
    }
}

SINGLE_BATTLE_TEST("Patina Extremophile cures burn, Frozen and Frostbite when acquired")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_FREEZE; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(status); Speed(100); }
        OPPONENT(SPECIES_TURTONATOR) { Ability(ABILITY_EXTREMOPHILE); Speed(200); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SKILL_SWAP); }
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_EXTREMOPHILE);
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Patina Extremophile blocks rolled and guaranteed critical hits unless bypassed")
{
    enum Move move;
    bool32 bypass;
    PARAMETRIZE { move = MOVE_SCRATCH; bypass = FALSE; }
    PARAMETRIZE { move = MOVE_FROST_BREATH; bypass = FALSE; }
    PARAMETRIZE { move = MOVE_FROST_BREATH; bypass = TRUE; }

    GIVEN {
        PLAYER(SPECIES_PINSIR) { Ability(bypass ? ABILITY_MOLD_BREAKER : ABILITY_HYPER_CUTTER); }
        OPPONENT(SPECIES_CRADILY) { Ability(ABILITY_EXTREMOPHILE); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE, criticalHit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        if (bypass) {
            MESSAGE("A critical hit!");
        } else {
            NOT MESSAGE("A critical hit!");
        }
    }
}
