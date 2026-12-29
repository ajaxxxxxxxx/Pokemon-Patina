#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Magic Guard permits Corroded and its stat loss without HP damage")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MAGIC_GUARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
        TURN {}
    } THEN {
        s32 total = 0;
        for (u32 stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
            total += (s32)opponent->statStages[stat] - DEFAULT_STAT_STAGE;
        EXPECT(opponent->status1 & STATUS1_CORRODED);
        EXPECT_EQ(total, -2);
        EXPECT_EQ(opponent->hp, 160);
    }
}

SINGLE_BATTLE_TEST("Patina Magic Bounce reflects Corrode and respects reflected recipient immunity")
{
    enum Species species;
    enum Ability ability;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_SHADOW_TAG; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_VITRIOL; ability = ABILITY_SHADOW_TAG; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_VAPOREON; ability = ABILITY_SHADOW_TAG; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_SANDSLASH; ability = ABILITY_SHADOW_TAG; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_ARBOK; ability = ABILITY_SHADOW_TAG; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_CLEAR_BODY; immune = TRUE; }
    GIVEN {
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_MAGIC_BOUNCE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_MAGIC_BOUNCE);
    } THEN {
        EXPECT_EQ(!!(player->status1 & STATUS1_CORRODED), !immune);
        EXPECT_EQ(!!(opponent->status1 & STATUS1_CORRODED), FALSE);
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker family bypasses Soundproof on sound flagged moves")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SOUNDPROOF); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SONIC_WAVE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp < 500, ability != ABILITY_SHADOW_TAG);
    }
}

SINGLE_BATTLE_TEST("Patina Soundproof blocks Echo Strike unless the attacker bypasses abilities")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SOUNDPROOF); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_ECHO_STRIKE, hit: TRUE); }
    } THEN {
        if (ability == ABILITY_SHADOW_TAG)
            EXPECT_EQ(opponent->hp, 500);
        else
            EXPECT_LT(opponent->hp, 500);
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker family bypasses Bulletproof against Acid Spray")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_BULLETPROOF); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_SPRAY, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp < 500, ability != ABILITY_SHADOW_TAG);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - (ability != ABILITY_SHADOW_TAG ? 2 : 0));
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker family bypasses Corrode prevention but Clear Body cures Corroded")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_CLEAR_BODY); MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
        TURN {}
    } SCENE {
        if (ability == ABILITY_SHADOW_TAG)
        {
            ABILITY_POPUP(opponent, ABILITY_CLEAR_BODY);
            NONE_OF {
                MESSAGE("The opposing Wobbuffet became corroded!");
                MESSAGE("The opposing Wobbuffet's corrosion was cured!");
            }
        }
        else
        {
            MESSAGE("The opposing Wobbuffet became corroded!");
            ABILITY_POPUP(opponent, ABILITY_CLEAR_BODY);
            MESSAGE("The opposing Wobbuffet's corrosion was cured!");
        }
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
        EXPECT_EQ(opponent->hp, 160);
        for (u32 stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
            EXPECT_EQ(opponent->statStages[stat], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker family bypasses Magic Bounce against Corrode")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_MAGIC_BOUNCE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(!!(player->status1 & STATUS1_CORRODED), ability == ABILITY_SHADOW_TAG);
        EXPECT_EQ(!!(opponent->status1 & STATUS1_CORRODED), ability != ABILITY_SHADOW_TAG);
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker family cannot bypass natural Acid immunity")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_VITRIOL) { Ability(ABILITY_BULLETPROOF); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_SPRAY, hit: TRUE); }
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp, 500);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(!!(opponent->status1 & STATUS1_CORRODED), FALSE);
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker family cannot remove natural Sound resistance", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_TERAVOLT; }
    PARAMETRIZE { ability = ABILITY_TURBOBLAZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_UMBREON) { Ability(ABILITY_SHADOW_TAG); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SONIC_WAVE, hit: TRUE, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, 0);
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[0].damage, results[2].damage);
        EXPECT_EQ(results[0].damage, results[3].damage);
    }
}
