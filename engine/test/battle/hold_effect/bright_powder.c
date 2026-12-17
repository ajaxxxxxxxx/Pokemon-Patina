#include "global.h"
#include "test/battle.h"
#include "battle_util.h"

SINGLE_BATTLE_TEST("Bright Powder increases evasion")
{
    PASSES_RANDOMLY(1, 10, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_BRIGHT_POWDER); }
        OPPONENT(SPECIES_WOBBUFFET) {};
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        ITEM_POPUP(player, ITEM_BRIGHT_POWDER);
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Bright Powder stacks with Sand Veil (Bright Powder popup)")
{
    PASSES_RANDOMLY(8, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_SANDSHREW) { Item(ITEM_BRIGHT_POWDER); Ability(ABILITY_SAND_VEIL); }
        OPPONENT(SPECIES_TYRANITAR) { Ability(ABILITY_SAND_STREAM); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        ITEM_POPUP(player, ITEM_BRIGHT_POWDER);
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Bright Powder stacks with Sand Veil (Sand Veil popup)")
{
    PASSES_RANDOMLY(1, 5, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_SANDSHREW) { Item(ITEM_BRIGHT_POWDER); Ability(ABILITY_SAND_VEIL); }
        OPPONENT(SPECIES_TYRANITAR) { Ability(ABILITY_SAND_STREAM); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SAND_VEIL);
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Bright Powder stacks with Snow Cloak (Bright Powder popup)")
{
    PASSES_RANDOMLY(8, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_GLACEON) { Item(ITEM_BRIGHT_POWDER); Ability(ABILITY_SNOW_CLOAK); }
        OPPONENT(SPECIES_ABOMASNOW) { Ability(ABILITY_SNOW_WARNING); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        ITEM_POPUP(player, ITEM_BRIGHT_POWDER);
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Bright Powder stacks with Snow Cloak (Snow Cloak popup)")
{
    PASSES_RANDOMLY(1, 5, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_GLACEON) { Item(ITEM_BRIGHT_POWDER); Ability(ABILITY_SNOW_CLOAK); }
        OPPONENT(SPECIES_ABOMASNOW) { Ability(ABILITY_SNOW_WARNING); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SNOW_CLOAK);
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Patina: Burning Brightly retains its accuracy bonus and ignores evasion items")
{
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_ROCK_SLIDE) == 90);
        ASSUME(GetItemHoldEffect(ITEM_BRIGHT_POWDER) == HOLD_EFFECT_EVASION_UP);
        ASSUME(GetItemHoldEffectParam(ITEM_BRIGHT_POWDER) == 10);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_BRIGHT_POWDER); }
    } WHEN {
        TURN {}
    } THEN {
        struct BattleCalcValues cv = {0};
        cv.battlerAtk = B_BATTLER_0;
        cv.battlerDef = B_BATTLER_1;
        cv.move = MOVE_ROCK_SLIDE;
        cv.holdEffects[cv.battlerDef] = HOLD_EFFECT_EVASION_UP;
        struct AccuracyCalc acc = GetTotalAccuracy(&cv, 0);
        EXPECT_EQ((u32)acc.totalAccuracy, 81);
        cv.abilities[cv.battlerAtk] = ABILITY_BURNING_BRIGHTLY;
        acc = GetTotalAccuracy(&cv, 0);
        EXPECT_EQ((u32)acc.totalAccuracy, 99);
        EXPECT_EQ(acc.defenderHeldItem, acc.totalAccuracy);
    }
}
