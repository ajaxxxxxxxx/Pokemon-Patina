#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Corrosive Terrain prevents grounded Acid status")
{
    enum Species species;
    enum Item item;
    bool32 protected;
    PARAMETRIZE { species = SPECIES_VITRIOL; item = ITEM_NONE; protected = TRUE; }
    PARAMETRIZE { species = SPECIES_VITRIOL; item = ITEM_AIR_BALLOON; protected = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; item = ITEM_NONE; protected = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Item(item); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORROSIVE_TERRAIN); }
        TURN { MOVE(player, MOVE_THUNDER_WAVE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_PARALYSIS), !protected);
    }
}

SINGLE_BATTLE_TEST("Patina Corrosive Terrain blocks stat increases on both sides")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CORROSIVE_TERRAIN); }
        TURN { MOVE(player, MOVE_HARDEN); MOVE(opponent, MOVE_HARDEN); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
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
        TURN { MOVE(player, MOVE_CORRODE); }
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
