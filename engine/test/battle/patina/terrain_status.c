#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Corrosive Terrain blocks grounded stat increases on either side")
{
    enum Item playerItem, opponentItem;
    PARAMETRIZE { playerItem = ITEM_NONE; opponentItem = ITEM_NONE; }
    PARAMETRIZE { playerItem = ITEM_AIR_BALLOON; opponentItem = ITEM_NONE; }
    PARAMETRIZE { playerItem = ITEM_NONE; opponentItem = ITEM_AIR_BALLOON; }
    PARAMETRIZE { playerItem = ITEM_AIR_BALLOON; opponentItem = ITEM_AIR_BALLOON; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(playerItem); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(opponentItem); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORROSIVE_TERRAIN, hit: TRUE); }
        TURN { MOVE(player, MOVE_HARDEN, hit: TRUE); MOVE(opponent, MOVE_HARDEN, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (playerItem == ITEM_AIR_BALLOON));
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (opponentItem == ITEM_AIR_BALLOON));
    }
}

SINGLE_BATTLE_TEST("Patina Corrosive Terrain preserves existing boosts and permits stat decreases")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HARDEN, hit: TRUE); }
        TURN { MOVE(player, MOVE_CORROSIVE_TERRAIN, hit: TRUE); }
        TURN { MOVE(opponent, MOVE_GROWL, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Patina Corroded respects type immunity")
{
    enum Species species;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_VITRIOL; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_VAPOREON; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_SANDSLASH; immune = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_CORRODED), !immune);
    }
}

SINGLE_BATTLE_TEST("Patina Corroded reduces one stat and Contrary reverses it")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_CONTRARY; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Status1(STATUS1_CORRODED); }
    } WHEN {
        TURN {}
    } THEN {
        s32 total = 0;
        for (u32 stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
            total += (s32)opponent->statStages[stat] - DEFAULT_STAT_STAGE;
        EXPECT_EQ(total, ability == ABILITY_CONTRARY ? 1 : -1);
    }
}
