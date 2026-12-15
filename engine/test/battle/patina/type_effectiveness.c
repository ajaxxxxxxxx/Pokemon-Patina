#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "event_data.h"
#include "test/battle.h"

// Approved modern Patina chart (v1.2). Independent fixture: do not derive
// expected values from gTypeEffectivenessTable at runtime.
// Entries are twice the ordinary multiplier: 0, 1, 2, 4.
// Update this fixture deliberately when approving a new chart.
static const enum Type sTypes[] = {
    TYPE_NORMAL,
    TYPE_FIGHTING,
    TYPE_FLYING,
    TYPE_POISON,
    TYPE_GROUND,
    TYPE_ROCK,
    TYPE_BUG,
    TYPE_GHOST,
    TYPE_STEEL,
    TYPE_FIRE,
    TYPE_WATER,
    TYPE_GRASS,
    TYPE_ELECTRIC,
    TYPE_PSYCHIC,
    TYPE_ICE,
    TYPE_DRAGON,
    TYPE_DARK,
    TYPE_FAIRY,
    TYPE_ACID,
    TYPE_MAGIC,
    TYPE_SOUND,
    TYPE_CRYSTAL,
    TYPE_COSMIC,
};

static const u8 sExpected[][ARRAY_COUNT(sTypes)] = {
    { 2, 2, 2, 2, 2, 1, 2, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 1 }, // NORMAL
    { 4, 2, 1, 1, 2, 4, 1, 0, 4, 2, 2, 2, 2, 1, 4, 2, 4, 1, 1, 2, 1, 2, 2 }, // FIGHTING
    { 2, 4, 2, 2, 2, 1, 4, 2, 1, 2, 2, 4, 1, 2, 2, 2, 2, 2, 2, 2, 4, 1, 2 }, // FLYING
    { 2, 2, 2, 1, 1, 1, 2, 1, 0, 2, 2, 4, 2, 2, 2, 2, 2, 4, 1, 2, 2, 0, 4 }, // POISON
    { 2, 2, 0, 4, 2, 4, 1, 2, 4, 4, 2, 1, 4, 2, 2, 2, 2, 2, 4, 2, 2, 2, 2 }, // GROUND
    { 2, 1, 4, 2, 1, 2, 4, 2, 1, 4, 2, 2, 2, 2, 4, 2, 2, 2, 1, 2, 2, 2, 2 }, // ROCK
    { 2, 1, 1, 1, 2, 2, 2, 1, 1, 1, 2, 4, 2, 4, 2, 2, 4, 1, 2, 2, 2, 1, 4 }, // BUG
    { 0, 2, 2, 2, 2, 2, 2, 4, 2, 2, 2, 2, 2, 4, 2, 2, 1, 2, 2, 1, 2, 4, 2 }, // GHOST
    { 2, 2, 2, 2, 2, 4, 2, 2, 1, 1, 1, 2, 1, 2, 4, 2, 2, 4, 1, 2, 2, 2, 2 }, // STEEL
    { 2, 2, 2, 2, 2, 1, 4, 2, 4, 1, 1, 4, 2, 2, 4, 1, 2, 2, 2, 2, 2, 1, 1 }, // FIRE
    { 2, 2, 2, 2, 4, 4, 2, 2, 2, 4, 1, 1, 2, 2, 2, 1, 2, 2, 4, 2, 2, 2, 2 }, // WATER
    { 2, 2, 1, 1, 4, 4, 1, 2, 1, 1, 4, 1, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2 }, // GRASS
    { 2, 2, 4, 2, 0, 2, 2, 2, 2, 2, 4, 1, 1, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1 }, // ELECTRIC
    { 2, 4, 2, 4, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 2, 2, 0, 2, 2, 1, 2, 4, 2 }, // PSYCHIC
    { 2, 2, 4, 2, 4, 2, 2, 2, 1, 1, 1, 4, 2, 2, 1, 4, 2, 2, 2, 2, 2, 1, 1 }, // ICE
    { 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 4, 2, 0, 2, 2, 2, 2, 2 }, // DRAGON
    { 2, 1, 2, 2, 2, 2, 2, 4, 2, 2, 2, 2, 2, 4, 2, 2, 1, 1, 2, 1, 2, 4, 2 }, // DARK
    { 2, 4, 2, 1, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 4, 4, 2, 2, 1, 4, 2, 2 }, // FAIRY
    { 1, 2, 2, 1, 1, 4, 4, 1, 4, 2, 1, 4, 2, 2, 2, 1, 2, 2, 0, 2, 2, 2, 1 }, // ACID
    { 1, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 1, 2, 4, 1, 1, 2, 2, 2, 4, 2 }, // MAGIC
    { 2, 2, 1, 1, 2, 4, 1, 0, 2, 2, 2, 2, 2, 4, 4, 1, 1, 2, 2, 2, 1, 4, 1 }, // SOUND
    { 2, 2, 2, 2, 2, 2, 2, 4, 1, 1, 1, 1, 2, 4, 2, 2, 4, 2, 2, 4, 2, 2, 2 }, // CRYSTAL
    { 1, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 4, 2, 2, 2, 2, 2, 2, 4 }, // COSMIC
};

static u32 ExpectedFactor(u32 attack, u32 defense, bool32 inverse)
{
    u32 factor = sExpected[attack][defense];
    if (inverse)
    {
        if (factor == 0 || factor == 1)
            return 4;
        if (factor == 4)
            return 1;
    }
    return factor;
}

// One battle per attacking type and battle mode, not per defending pair.
// A repeated defensive type represents a monotype. All unordered pairs
// include combinations that no species currently possesses.
SINGLE_BATTLE_TEST("Patina exhaustive standard and inverse type effectiveness")
{
    u32 attack = 0;
    bool32 inverse = FALSE;
    for (u32 a = 0; a < ARRAY_COUNT(sTypes); a++)
    {
        PARAMETRIZE { attack = a; inverse = FALSE; }
        PARAMETRIZE { attack = a; inverse = TRUE; }
    }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SHADOW_TAG); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SHADOW_TAG); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        // The runner resets its flag bookkeeping between parameters; set
        // and restore the flag explicitly around these direct calculations.
        bool32 previousInverse = FlagGet(B_FLAG_INVERSE_BATTLE);
        if (inverse)
            FlagSet(B_FLAG_INVERSE_BATTLE);
        else
            FlagClear(B_FLAG_INVERSE_BATTLE);
        struct DamageContext ctx = {0};
        ctx.battlerAtk = B_BATTLER_0;
        ctx.battlerDef = B_BATTLER_1;
        // Ordinary damaging move; override its resolved elemental type only.
        ctx.move = ctx.chosenMove = ctx.baseMove = MOVE_POUND;
        ctx.moveType = sTypes[attack];
        ctx.abilities[B_BATTLER_0] = ABILITY_SHADOW_TAG;
        ctx.abilities[B_BATTLER_1] = ABILITY_SHADOW_TAG;
        u8 oldTypes[3] = {
            gBattleMons[B_BATTLER_1].types[0],
            gBattleMons[B_BATTLER_1].types[1],
            gBattleMons[B_BATTLER_1].types[2],
        };
        gBattleMons[B_BATTLER_1].types[2] = TYPE_MYSTERY;
        for (u32 d1 = 0; d1 < ARRAY_COUNT(sTypes); d1++)
        {
            // Check the raw approved chart independently of inverse rules.
            EXPECT_EQ(gTypeEffectivenessTable[sTypes[attack]][sTypes[d1]],
                      sExpected[attack][d1] * UQ_4_12(0.5));
            for (u32 d2 = d1; d2 < ARRAY_COUNT(sTypes); d2++)
            {
                u32 first = ExpectedFactor(attack, d1, inverse);
                u32 second = d1 == d2 ? 2 : ExpectedFactor(attack, d2, inverse);
                uq4_12_t expected = first * second * UQ_4_12(0.25);
                gBattleMons[B_BATTLER_1].types[0] = sTypes[d1];
                gBattleMons[B_BATTLER_1].types[1] = sTypes[d2];
                uq4_12_t actual = CalcTypeEffectivenessMultiplier(&ctx);
                if (actual != expected)
                    Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__,
                        "Type matchup atk=%d def=%d/%d inverse=%d: expected %d got %d",
                        sTypes[attack], sTypes[d1], sTypes[d2], inverse, expected, actual);
            }
        }
        for (u32 t = 0; t < 3; t++)
            gBattleMons[B_BATTLER_1].types[t] = oldTypes[t];
        if (previousInverse)
            FlagSet(B_FLAG_INVERSE_BATTLE);
        else
            FlagClear(B_FLAG_INVERSE_BATTLE);
    }
}
