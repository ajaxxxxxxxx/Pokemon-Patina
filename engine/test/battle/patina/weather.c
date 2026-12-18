#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Acid Rain respects type immunity")
{
    enum Species species;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_EEVEE; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_VITRIOL; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_ARBOK; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_VAPOREON; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_SANDSLASH; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; immune = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_RAIN, hit: TRUE); }
    } THEN {
        if (immune)
            EXPECT_EQ(opponent->hp, 160);
        else
            EXPECT_LT(opponent->hp, 160);
    }
}

SINGLE_BATTLE_TEST("Patina Meteor Shower increases Cosmic healing only", s16 healing)
{
    enum Species species;
    enum Move weather;
    PARAMETRIZE { species = SPECIES_SUICUNE; weather = MOVE_CELEBRATE; }
    PARAMETRIZE { species = SPECIES_SUICUNE; weather = MOVE_METEOR_SHOWER; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; weather = MOVE_CELEBRATE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; weather = MOVE_METEOR_SHOWER; }
    GIVEN {
        PLAYER(species) { MaxHP(320); HP(80); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, weather, hit: TRUE); }
        TURN { MOVE(player, MOVE_RECOVER, hit: TRUE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].healing);
    } FINALLY {
        EXPECT_LT(results[1].healing, results[0].healing);
        EXPECT_EQ(results[2].healing, results[3].healing);
    }
}

SINGLE_BATTLE_TEST("Patina Meteor Shower boosts special defense of Cosmic and Magic only", s16 damage)
{
    enum Species species = SPECIES_SUICUNE;
    enum Move weather = MOVE_CELEBRATE;
    enum Move attack = MOVE_SCRATCH;
    const enum Species defenders[] = { SPECIES_SUICUNE, SPECIES_DELPHOX, SPECIES_WOBBUFFET };
    for (u32 j = 0; j < ARRAY_COUNT(defenders); j++)
    {
        PARAMETRIZE { species = defenders[j]; weather = MOVE_CELEBRATE; attack = MOVE_SCRATCH; }
        PARAMETRIZE { species = defenders[j]; weather = MOVE_METEOR_SHOWER; attack = MOVE_SCRATCH; }
        PARAMETRIZE { species = defenders[j]; weather = MOVE_CELEBRATE; attack = MOVE_SWIFT; }
        PARAMETRIZE { species = defenders[j]; weather = MOVE_METEOR_SHOWER; attack = MOVE_SWIFT; }
    }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, weather, hit: TRUE); }
        TURN { MOVE(player, attack, hit: TRUE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_LT(results[3].damage, results[2].damage);
        EXPECT_EQ(results[4].damage, results[5].damage);
        EXPECT_LT(results[7].damage, results[6].damage);
        EXPECT_EQ(results[8].damage, results[9].damage);
        EXPECT_EQ(results[10].damage, results[11].damage);
    }
}

SINGLE_BATTLE_TEST("Patina Spell Prism does not grant Meteor Shower's special-defense type bonus", s16 damage)
{
    enum Move weather;
    PARAMETRIZE { weather = MOVE_CELEBRATE; }
    PARAMETRIZE { weather = MOVE_METEOR_SHOWER; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ZIRCEON) { Ability(ABILITY_SPELL_PRISM); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, weather); }
        TURN { MOVE(player, MOVE_SWIFT, hit: TRUE, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
