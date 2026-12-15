#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Corroded respects Poison and dual type immunity and Clear Body")
{
    enum Species species;
    enum Ability ability;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_ARBOK; ability = ABILITY_INTIMIDATE; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_GASTRODON; ability = ABILITY_STICKY_HOLD; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_CLEAR_BODY; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_SHADOW_TAG; immune = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_CORRODED), !immune);
    }
}

SINGLE_BATTLE_TEST("Patina Synchronize reflects Corroded unless the source is immune")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { species = SPECIES_VITRIOL; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SYNCHRONIZE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } THEN {
        EXPECT(opponent->status1 & STATUS1_CORRODED);
        EXPECT_EQ(!!(player->status1 & STATUS1_CORRODED), species == SPECIES_WOBBUFFET);
    }
}

SINGLE_BATTLE_TEST("Patina Magic Will-O-Wisp inflicts Frostbite on Fire types")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_CHARMANDER) { Ability(ABILITY_BLAZE); MaxHP(320); HP(320); }
    } WHEN {
        TURN { MOVE(player, MOVE_WILL_O_WISP, hit: TRUE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_FROSTBITE), species == SPECIES_DELPHOX);
        EXPECT_EQ(!!(opponent->status1 & STATUS1_BURN), FALSE);
    }
}

SINGLE_BATTLE_TEST("Patina Ice types cannot receive icy status from Ice Beam")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_CRYOGONAL; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_BEAM, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_ICY_ANY), species == SPECIES_WOBBUFFET);
    }
}

SINGLE_BATTLE_TEST("Patina Frozen secondary effects inflict exactly Frozen when triggered")
{
    enum Move move;
    bool32 proc;
    PARAMETRIZE { move = MOVE_BLIZZARD; proc = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_FANG; proc = TRUE; }
    PARAMETRIZE { move = MOVE_FREEZING_GLARE; proc = TRUE; }
    PARAMETRIZE { move = MOVE_FREEZE_DRY; proc = TRUE; }
    PARAMETRIZE { move = MOVE_FREEZING_GLARE; proc = FALSE; }
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(move, MOVE_EFFECT_FREEZE));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, proc), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, proc ? STATUS1_FREEZE : 0);
    }
}

SINGLE_BATTLE_TEST("Patina Frostbite secondary effects inflict exactly Frostbite when triggered")
{
    enum Move move;
    bool32 proc;
    PARAMETRIZE { move = MOVE_ICE_PUNCH; proc = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; proc = TRUE; }
    PARAMETRIZE { move = MOVE_POWDER_SNOW; proc = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_BURN; proc = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; proc = FALSE; }
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(move, MOVE_EFFECT_FROSTBITE));
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_POWER_HERB); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, proc), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, proc ? STATUS1_FROSTBITE : 0);
    }
}

SINGLE_BATTLE_TEST("Patina Synchronize reflects Frozen unless the source is immune")
{
    enum Species species;
    enum Ability ability;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_SHADOW_TAG; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_CRYOGONAL; ability = ABILITY_LEVITATE; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_THICK_FAT; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_MAGMA_ARMOR; immune = TRUE; }
    GIVEN {
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SYNCHRONIZE); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_BLIZZARD, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, STATUS1_FREEZE);
        EXPECT_EQ(player->status1 & STATUS1_ICY_ANY, immune ? 0 : STATUS1_FREEZE);
    }
}

SINGLE_BATTLE_TEST("Patina Synchronize reflects Frostbite unless the source is immune")
{
    enum Species species;
    enum Ability ability;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_SHADOW_TAG; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_CRYOGONAL; ability = ABILITY_LEVITATE; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_THICK_FAT; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_MAGMA_ARMOR; immune = TRUE; }
    GIVEN {
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SYNCHRONIZE); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_BEAM, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, STATUS1_FROSTBITE);
        EXPECT_EQ(player->status1 & STATUS1_ICY_ANY, immune ? 0 : STATUS1_FROSTBITE);
    }
}

SINGLE_BATTLE_TEST("Patina Frozen and Frostbite share vanilla ability immunities")
{
    enum Ability ability = ABILITY_NONE;
    enum Move move = MOVE_NONE;
    bool32 immune = FALSE;
    PARAMETRIZE { ability = ABILITY_MAGMA_ARMOR; move = MOVE_BLIZZARD; immune = TRUE; }
    PARAMETRIZE { ability = ABILITY_MAGMA_ARMOR; move = MOVE_ICE_BEAM; immune = TRUE; }
    PARAMETRIZE { ability = ABILITY_COMATOSE; move = MOVE_BLIZZARD; immune = TRUE; }
    PARAMETRIZE { ability = ABILITY_COMATOSE; move = MOVE_ICE_BEAM; immune = TRUE; }
    PARAMETRIZE { ability = ABILITY_PURIFYING_SALT; move = MOVE_BLIZZARD; immune = TRUE; }
    PARAMETRIZE { ability = ABILITY_PURIFYING_SALT; move = MOVE_ICE_BEAM; immune = TRUE; }
    PARAMETRIZE { ability = ABILITY_FLAME_BODY; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_FLAME_BODY; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_FLASH_FIRE; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_FLASH_FIRE; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_HEATPROOF; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_HEATPROOF; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_THICK_BARK; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_THICK_BARK; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_THICK_FAT; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_THICK_FAT; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_OVERCOAT; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_OVERCOAT; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_WATER_ABSORB; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_WATER_ABSORB; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_STORM_DRAIN; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_STORM_DRAIN; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_THERMAL_EXCHANGE; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_THERMAL_EXCHANGE; move = MOVE_ICE_BEAM; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; move = MOVE_BLIZZARD; immune = FALSE; }
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; move = MOVE_ICE_BEAM; immune = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_ICY_ANY, immune ? 0 : move == MOVE_BLIZZARD ? STATUS1_FREEZE : STATUS1_FROSTBITE);
    }
}

SINGLE_BATTLE_TEST("Patina Fire types resist burn and Acid types resist Corroded")
{
    enum Species species;
    enum Move move;
    PARAMETRIZE { species = SPECIES_CHARMANDER; move = MOVE_WILL_O_WISP; }
    PARAMETRIZE { species = SPECIES_VITRIOL; move = MOVE_CORRODE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->status1, 0);
    }
}
