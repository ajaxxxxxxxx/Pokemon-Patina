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
