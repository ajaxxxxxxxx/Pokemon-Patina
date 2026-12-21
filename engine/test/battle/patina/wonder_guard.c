#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Wonder Guard permits Acid Rain chip but respects weather type immunities")
{
    enum Species species;
    enum Ability ability;
    u16 expected;
    PARAMETRIZE { species = SPECIES_PARASECT; ability = ABILITY_WONDER_GUARD; expected = 140; }
    PARAMETRIZE { species = SPECIES_PARASECT; ability = ABILITY_EFFECT_SPORE; expected = 140; }
    PARAMETRIZE { species = SPECIES_PARASECT; ability = ABILITY_MAGIC_GUARD; expected = 160; }
    PARAMETRIZE { species = SPECIES_VITRIOL; ability = ABILITY_WONDER_GUARD; expected = 160; }
    PARAMETRIZE { species = SPECIES_ARBOK; ability = ABILITY_WONDER_GUARD; expected = 160; }
    PARAMETRIZE { species = SPECIES_VAPOREON; ability = ABILITY_WONDER_GUARD; expected = 160; }
    PARAMETRIZE { species = SPECIES_SANDSLASH; ability = ABILITY_WONDER_GUARD; expected = 160; }
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; ability = ABILITY_WONDER_GUARD; expected = 160; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_RAIN, hit: TRUE); }
        TURN {}
    } THEN {
        EXPECT_EQ(opponent->hp, expected);
    }
}

SINGLE_BATTLE_TEST("Patina Wonder Guard blocks neutral and resisted moves but allows super effective moves")
{
    enum Move move;
    bool32 damages;
    PARAMETRIZE { move = MOVE_SCRATCH; damages = FALSE; }
    PARAMETRIZE { move = MOVE_LEAFAGE; damages = FALSE; }
    PARAMETRIZE { move = MOVE_MUD_SLAP; damages = FALSE; }
    PARAMETRIZE { move = MOVE_ACID; damages = TRUE; }
    PARAMETRIZE { move = MOVE_EMBER; damages = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PARASECT) { Ability(ABILITY_WONDER_GUARD); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        if (damages)
            EXPECT_LT(opponent->hp, 500);
        else
            EXPECT_EQ(opponent->hp, 500);
    }
}

SINGLE_BATTLE_TEST("Patina Wonder Guard preserves Acid type immunity and blocks resisted attacks")
{
    enum Move move;
    enum Ability ability;
    bool32 damages;
    PARAMETRIZE { move = MOVE_ACID; ability = ABILITY_WONDER_GUARD; damages = FALSE; }
    PARAMETRIZE { move = MOVE_ACID; ability = ABILITY_SHADOW_TAG; damages = FALSE; }
    PARAMETRIZE { move = MOVE_LEAFAGE; ability = ABILITY_WONDER_GUARD; damages = FALSE; }
    PARAMETRIZE { move = MOVE_LEAFAGE; ability = ABILITY_SHADOW_TAG; damages = TRUE; }
    PARAMETRIZE { move = MOVE_WATER_GUN; ability = ABILITY_WONDER_GUARD; damages = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_VITRIOL) { Ability(ability); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        if (damages)
            EXPECT_LT(opponent->hp, 500);
        else
            EXPECT_EQ(opponent->hp, 500);
    }
}

SINGLE_BATTLE_TEST("Patina Wonder Guard does not block Frostbite residual damage")
{
    enum Ability ability;
    u16 expected;
    PARAMETRIZE { ability = ABILITY_WONDER_GUARD; expected = 140; }
    PARAMETRIZE { ability = ABILITY_EFFECT_SPORE; expected = 140; }
    PARAMETRIZE { ability = ABILITY_MAGIC_GUARD; expected = 160; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PARASECT) { Ability(ability); Status1(STATUS1_FROSTBITE); MaxHP(160); HP(160); }
    } WHEN {
        TURN {}
        TURN {}
    } THEN {
        EXPECT(opponent->status1 & STATUS1_FROSTBITE);
        EXPECT_EQ(opponent->hp, expected);
    }
}

SINGLE_BATTLE_TEST("Patina Wonder Guard allows Frostbite from super effective moves but blocks neutral move secondary effects")
{
    enum Species species;
    bool32 damages;
    PARAMETRIZE { species = SPECIES_PARASECT; damages = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; damages = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ABILITY_WONDER_GUARD); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_BEAM, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_FROSTBITE), damages);
        if (damages)
            EXPECT_LT(opponent->hp, 500);
        else
            EXPECT_EQ(opponent->hp, 500);
    }
}
