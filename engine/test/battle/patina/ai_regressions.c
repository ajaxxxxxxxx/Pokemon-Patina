#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_util.h"

AI_SINGLE_BATTLE_TEST("Patina AI avoids paralysis on immune targets and retains useful paralysis")
{
    enum Species species;
    enum Ability ability;
    bool32 immune;
    PARAMETRIZE { species = SPECIES_PIKACHU; ability = ABILITY_NONE; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_LIMBER; immune = TRUE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_BATTERY; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_LIGHTNING_ROD; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_VOLT_ABSORB; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_MOTOR_DRIVE; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_STATIC; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_GALVANIZE; immune = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_SHADOW_TAG; immune = FALSE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(species) { Ability(ability); Speed(100); Moves(MOVE_CELEBRATE); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(75); Moves(MOVE_GLARE, MOVE_CELEBRATE); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            if (immune)
                SCORE_LT(opponent, MOVE_GLARE, MOVE_CELEBRATE);
            else
                SCORE_GT(opponent, MOVE_GLARE, MOVE_CELEBRATE);
        }
    }
}

SINGLE_BATTLE_TEST("Patina Electric-related abilities do not prevent non-Electric secondary paralysis")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_LIMBER; }
    PARAMETRIZE { ability = ABILITY_BATTERY; }
    PARAMETRIZE { ability = ABILITY_LIGHTNING_ROD; }
    PARAMETRIZE { ability = ABILITY_VOLT_ABSORB; }
    PARAMETRIZE { ability = ABILITY_MOTOR_DRIVE; }
    PARAMETRIZE { ability = ABILITY_STATIC; }
    PARAMETRIZE { ability = ABILITY_GALVANIZE; }
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_BODY_SLAM, hit: TRUE, criticalHit: FALSE, secondaryEffect: TRUE); }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & STATUS1_PARALYSIS), ability != ABILITY_LIMBER);
    }
}

AI_SINGLE_BATTLE_TEST("Patina Focusing Lens AI adjusts Simple and Contrary and retains the +4 cutoff")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SIMPLE; }
    PARAMETRIZE { ability = ABILITY_CONTRARY; }
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Moves(MOVE_FOCUSING_LENS, MOVE_BODY_PRESS); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(AI_GetAdjustedStatStage(B_BATTLER_1, MOVE_FOCUSING_LENS, 1),
                  ability == ABILITY_SIMPLE ? 2 : ability == ABILITY_CONTRARY ? -1 : 1);
        opponent->statStages[STAT_DEF] = DEFAULT_STAT_STAGE;
        opponent->statStages[STAT_SPDEF] = DEFAULT_STAT_STAGE;
        s32 initial = GetSelfStatChangeScore(B_BATTLER_1, B_BATTLER_0, MOVE_FOCUSING_LENS);
        opponent->statStages[STAT_DEF] = DEFAULT_STAT_STAGE + 4;
        opponent->statStages[STAT_SPDEF] = DEFAULT_STAT_STAGE + 4;
        if (ability != ABILITY_CONTRARY)
        {
            EXPECT_GT(initial, 0);
            EXPECT_EQ(GetSelfStatChangeScore(B_BATTLER_1, B_BATTLER_0, MOVE_FOCUSING_LENS), 0);
        }
        else
            EXPECT_LE(initial, 0);
    }
}

AI_SINGLE_BATTLE_TEST("Patina Focusing Lens AI recognizes Acrid Terrain blocking boosts")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CORROSIVE_TERRAIN); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_FOCUSING_LENS, MOVE_BODY_PRESS); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORROSIVE_TERRAIN, hit: TRUE); }
    } THEN {
        EXPECT(!AI_CanAnyStatChange(B_BATTLER_1, B_BATTLER_1, MOVE_FOCUSING_LENS));
        EXPECT_EQ(GetSelfStatChangeScore(B_BATTLER_1, B_BATTLER_0, MOVE_FOCUSING_LENS), 0);
    }
}

AI_DOUBLE_BATTLE_TEST("Patina Focusing Lens predicts only faster allied weather moves")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_FOCUSING_LENS, MOVE_BODY_PRESS); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE, MOVE_RAIN_DANCE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE); }
    } THEN {
        // Isolate the predictor from the AI battler evaluation order.
        gBattleWeather = B_WEATHER_NONE;
        gBattleStruct->monToSwitchIntoId[B_BATTLER_3] = PARTY_SLOT_NONE;
        gAiLogicData->partnerMove = MOVE_RAIN_DANCE;
        gAiLogicData->speedStats[B_BATTLER_1] = 50;
        gAiLogicData->speedStats[B_BATTLER_3] = 100;
        EXPECT(AI_GetFocusingLensWeather(B_BATTLER_1) & B_WEATHER_RAIN);
        gAiLogicData->speedStats[B_BATTLER_3] = 50;
        EXPECT_EQ(AI_GetFocusingLensWeather(B_BATTLER_1), B_WEATHER_NONE);
        gAiLogicData->speedStats[B_BATTLER_3] = 25;
        EXPECT_EQ(AI_GetFocusingLensWeather(B_BATTLER_1), B_WEATHER_NONE);
        gAiLogicData->partnerMove = MOVE_CELEBRATE;
        EXPECT_EQ(AI_GetFocusingLensWeather(B_BATTLER_1), B_WEATHER_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Patina Focusing Lens ignores predicted weather in singles")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_RAIN_DANCE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_FOCUSING_LENS, MOVE_BODY_PRESS); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        gAiLogicData->partnerMove = MOVE_RAIN_DANCE;
        EXPECT_EQ(AI_GetFocusingLensWeather(B_BATTLER_1), B_WEATHER_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Patina severe relevant stat loss warrants switching even to a poor matchup")
{
    PASSES_RANDOMLY(SHOULD_SWITCH_ATTACKING_STAT_MINUS_THREE_PLUS_PERCENTAGE, 100, RNG_AI_SWITCH_STATS_LOWERED);
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_SMART_SWITCHING | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); Moves(MOVE_GROWL, MOVE_CHARM, MOVE_CELEBRATE); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_FLAREON) { Speed(50); Moves(MOVE_FIRE_FANG); }
        OPPONENT(SPECIES_MAGIKARP) { Speed(25); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_GROWL, hit: TRUE); EXPECT_MOVE(opponent, MOVE_FIRE_FANG); }
        TURN { MOVE(player, MOVE_CHARM, hit: TRUE); EXPECT_MOVE(opponent, MOVE_FIRE_FANG); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_SWITCH(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina stat-loss switching preserves unaffected effective attack categories")
{
    enum Move drop, attack;
    PARAMETRIZE { drop = MOVE_CHARM; attack = MOVE_WATER_GUN; }
    PARAMETRIZE { drop = MOVE_EERIE_IMPULSE; attack = MOVE_TACKLE; }
    PASSES_RANDOMLY(100, 100, RNG_AI_SWITCH_STATS_LOWERED);
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_SMART_SWITCHING | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); Moves(drop, MOVE_CELEBRATE); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_EEVEE) { Speed(50); Moves(attack); }
        OPPONENT(SPECIES_MAGIKARP) { Speed(25); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, drop, hit: TRUE); EXPECT_MOVE(opponent, attack); }
        TURN { MOVE(player, drop, hit: TRUE); EXPECT_MOVE(opponent, attack); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, attack); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina mixed attacker stays when neutral coverage remains unaffected")
{
    PASSES_RANDOMLY(100, 100, RNG_AI_SWITCH_STATS_LOWERED);
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_SMART_SWITCHING | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); Moves(MOVE_CHARM, MOVE_CELEBRATE); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_EEVEE) { Speed(50); Moves(MOVE_TACKLE, MOVE_WATER_GUN); }
        OPPONENT(SPECIES_MAGIKARP) { Speed(25); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CHARM, hit: TRUE); }
        TURN { MOVE(player, MOVE_CHARM, hit: TRUE); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_WATER_GUN); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina AI predicts sandstorm damage and survival for Crystal and neutral types")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_CRYOGONAL; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_SANDSTORM); }
        OPPONENT(species) { MaxHP(160); HP(20); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SANDSTORM); }
    } THEN {
        bool32 takesDamage = species == SPECIES_WOBBUFFET;
        EXPECT_EQ(opponent->hp, takesDamage ? 10 : 20);
        EXPECT_EQ(AI_TakesWeatherDamage(B_BATTLER_1, B_WEATHER_SANDSTORM), takesDamage);
        EXPECT_EQ(BattlerWillFaintFromWeather(B_BATTLER_1, gAiLogicData->abilities[B_BATTLER_1]), takesDamage);
    }
}
