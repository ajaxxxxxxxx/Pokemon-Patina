#include "global.h"
#include "test/battle.h"
#include "caps.h"
#include "event_data.h"

// Use unscaled Gen 3 opponent-relative XP to isolate Patina's progression
// and allocation rules. The production trainer/split settings remain active.
#define BASE_XP (gSpeciesInfo[SPECIES_CATERPIE].expYield * 28 / 7)

static u32 PatinaExpGain(u32 slot, u32 startingLevel)
{
    return GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_EXP)
        - gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][startingLevel];
}

TEST("Patina XP cap follows badge count and Champion flag")
{
    u32 previous = 0;
    bool32 wasChampion = FlagGet(FLAG_IS_CHAMPION);
    for (u32 j = 0; j < 8; j++)
    {
        if (FlagGet(FLAG_BADGE01_GET + j))
            previous |= 1u << j;
        FlagClear(FLAG_BADGE01_GET + j);
    }
    FlagClear(FLAG_IS_CHAMPION);
    u32 caps[10];
    caps[0] = GetCurrentLevelCap();
    for (u32 j = 0; j < 8; j++)
    {
        // Reverse order verifies count rather than first missing badge.
        FlagSet(FLAG_BADGE08_GET - j);
        caps[j + 1] = GetCurrentLevelCap();
    }
    FlagSet(FLAG_IS_CHAMPION);
    caps[9] = GetCurrentLevelCap();
    for (u32 j = 0; j < 8; j++)
    {
        FlagClear(FLAG_BADGE01_GET + j);
        if (previous & (1u << j))
            FlagSet(FLAG_BADGE01_GET + j);
    }
    if (!wasChampion)
        FlagClear(FLAG_IS_CHAMPION);
    const u32 expected[] = {20, 30, 40, 50, 60, 70, 80, 90, 90, 100};
    for (u32 j = 0; j < ARRAY_COUNT(expected); j++)
        EXPECT_EQ(caps[j], expected[j]);
}

WILD_BATTLE_TEST("Patina XP wild award respects strict soft cap boundaries")
{
    u32 level, numerator;
    PARAMETRIZE { level = 9; numerator = 3; }
    PARAMETRIZE { level = 10; numerator = 2; }
    PARAMETRIZE { level = 19; numerator = 2; }
    PARAMETRIZE { level = 20; numerator = 2; }
    PARAMETRIZE { level = 21; numerator = 1; }
    PARAMETRIZE { level = 50; numerator = 1; }
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(level); Speed(200); }
        OPPONENT(SPECIES_CATERPIE) { Level(28); HP(1); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(PatinaExpGain(0, level), BASE_XP * numerator / 2);
    }
}

AI_SINGLE_BATTLE_TEST("Patina XP trainer battles multiply the pool by 1.5")
{
    u32 level, numerator;
    PARAMETRIZE { level = 9; numerator = 3; }
    PARAMETRIZE { level = 20; numerator = 2; }
    PARAMETRIZE { level = 21; numerator = 1; }
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(level); Speed(200); }
        OPPONENT(SPECIES_CATERPIE) { Level(28); HP(1); Speed(1); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(PatinaExpGain(0, level), (BASE_XP * 3 / 2) * numerator / 2);
    }
}

WILD_BATTLE_TEST("Patina XP Share scales each recipient after combining allocations")
{
    u32 leadLevel, benchLevel, leadNumerator, benchNumerator;
    PARAMETRIZE { leadLevel = 21; benchLevel = 9; leadNumerator = 1; benchNumerator = 3; }
    PARAMETRIZE { leadLevel = 9; benchLevel = 21; leadNumerator = 3; benchNumerator = 1; }
    PARAMETRIZE { leadLevel = 20; benchLevel = 10; leadNumerator = 2; benchNumerator = 2; }
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        FLAG_SET(FLAG_PATINA_EXP_SHARE);
        PLAYER(SPECIES_WOBBUFFET) { Level(leadLevel); Speed(200); }
        PLAYER(SPECIES_WOBBUFFET) { Level(benchLevel); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Level(15); HP(0); Speed(50); }
        OPPONENT(SPECIES_CATERPIE) { Level(28); HP(1); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(PatinaExpGain(0, leadLevel), (BASE_XP / 2 + BASE_XP / 4) * leadNumerator / 2);
        EXPECT_EQ(PatinaExpGain(1, benchLevel), (BASE_XP / 4) * benchNumerator / 2);
        EXPECT_EQ(PatinaExpGain(2, 15), 0);
    }
}

WILD_BATTLE_TEST("Patina XP Share off splits only among participants")
{
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(21); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Level(9); Speed(200); }
        PLAYER(SPECIES_WOBBUFFET) { Level(10); Speed(50); }
        OPPONENT(SPECIES_CATERPIE) { Level(28); HP(1); Speed(1); }
    } WHEN {
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(PatinaExpGain(0, 21), (BASE_XP / 2) / 2);
        EXPECT_EQ(PatinaExpGain(1, 9), (BASE_XP / 2) * 3 / 2);
        EXPECT_EQ(PatinaExpGain(2, 10), 0);
    }
}

WILD_BATTLE_TEST("Patina XP permits leveling beyond the soft cap")
{
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Speed(200); }
        OPPONENT(SPECIES_BLISSEY) { Level(100); HP(1); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 20);
        EXPECT_EQ(PatinaExpGain(0, 20), gSpeciesInfo[SPECIES_BLISSEY].expYield * 100 / 7);
    }
}

WILD_BATTLE_TEST("Patina XP badge and Champion flags change catch-up threshold")
{
    u32 flag, level, numerator;
    PARAMETRIZE { flag = FLAG_BADGE01_GET; level = 14; numerator = 3; }
    PARAMETRIZE { flag = FLAG_BADGE01_GET; level = 15; numerator = 2; }
    PARAMETRIZE { flag = FLAG_IS_CHAMPION; level = 49; numerator = 3; }
    PARAMETRIZE { flag = FLAG_IS_CHAMPION; level = 50; numerator = 2; }
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        FLAG_SET(flag);
        PLAYER(SPECIES_WOBBUFFET) { Level(level); Speed(200); }
        OPPONENT(SPECIES_CATERPIE) { Level(28); HP(1); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(PatinaExpGain(0, level), BASE_XP * numerator / 2);
    }
}

AI_SINGLE_BATTLE_TEST("Patina XP trainer pool is multiplied before splitting and recipient bonuses")
{
    u32 leadLevel, benchLevel, leadNumerator, benchNumerator;
    PARAMETRIZE { leadLevel = 21; benchLevel = 9; leadNumerator = 1; benchNumerator = 3; }
    PARAMETRIZE { leadLevel = 9; benchLevel = 21; leadNumerator = 3; benchNumerator = 1; }
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        FLAG_SET(FLAG_PATINA_EXP_SHARE);
        PLAYER(SPECIES_WOBBUFFET) { Level(leadLevel); Speed(200); Item(ITEM_LUCKY_EGG); }
        PLAYER(SPECIES_WOBBUFFET) { Level(benchLevel); Speed(100); }
        OPPONENT(SPECIES_CATERPIE) { Level(29); HP(1); Speed(1); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, hit: TRUE); }
    } THEN {
        // Base pool -> trainer bonus -> split -> combined allocation -> Lucky Egg -> recipient cap.
        // Non-divisible pool and unequal levels distinguish integer rounding and lead-based scaling.
        u32 pool = (gSpeciesInfo[SPECIES_CATERPIE].expYield * 29 / 7) * 3 / 2;
        u32 lead = pool / 2 + pool / 2 / 2;
        u32 bench = pool / 2 / 2;
        lead = lead * 3 / 2;
        EXPECT_EQ(PatinaExpGain(0, leadLevel), lead * leadNumerator / 2);
        EXPECT_EQ(PatinaExpGain(1, benchLevel), bench * benchNumerator / 2);
    }
}
