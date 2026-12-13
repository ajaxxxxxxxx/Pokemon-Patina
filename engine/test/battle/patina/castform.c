#include "global.h"
#include "test/battle.h"
#include "battle_util.h"

SINGLE_BATTLE_TEST("Patina Forecast transforms in every supported weather family")
{
    enum Move move;
    enum Species form;
    PARAMETRIZE { move = MOVE_SUNNY_DAY; form = SPECIES_CASTFORM_SUNNY; }
    PARAMETRIZE { move = MOVE_RAIN_DANCE; form = SPECIES_CASTFORM_RAINY; }
    PARAMETRIZE { move = MOVE_HAIL; form = SPECIES_CASTFORM_SNOWY; }
    PARAMETRIZE { move = MOVE_SNOWSCAPE; form = SPECIES_CASTFORM_SNOWY; }
    PARAMETRIZE { move = MOVE_SANDSTORM; form = SPECIES_CASTFORM_SANDY; }
    PARAMETRIZE { move = MOVE_ACID_RAIN; form = SPECIES_CASTFORM_CORROSIVE; }
    PARAMETRIZE { move = MOVE_METEOR_SHOWER; form = SPECIES_CASTFORM_ASTRAL; }
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, form);
    }
}

SINGLE_BATTLE_TEST("Patina Safety Goggles Castform prevents every weather move")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SUNNY_DAY; }
    PARAMETRIZE { move = MOVE_RAIN_DANCE; }
    PARAMETRIZE { move = MOVE_HAIL; }
    PARAMETRIZE { move = MOVE_SNOWSCAPE; }
    PARAMETRIZE { move = MOVE_SANDSTORM; }
    PARAMETRIZE { move = MOVE_ACID_RAIN; }
    PARAMETRIZE { move = MOVE_METEOR_SHOWER; }
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Item(ITEM_SAFETY_GOGGLES); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_CASTFORM_NORMAL);
        EXPECT_EQ(gBattleWeather, B_WEATHER_NONE);
    }
}

SINGLE_BATTLE_TEST("Patina Safety Goggles Castform clears existing weather permanently on entry")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_RAIN_DANCE; }
    PARAMETRIZE { move = MOVE_SANDSTORM; }
    PARAMETRIZE { move = MOVE_ACID_RAIN; }
    PARAMETRIZE { move = MOVE_METEOR_SHOWER; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_CASTFORM_NORMAL) { Item(ITEM_SAFETY_GOGGLES); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move, hit: TRUE); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_NONE);
    }
}

DOUBLE_BATTLE_TEST("Patina Safety Goggles Castform blocks its own and allied weather and weather abilities")
{
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Item(ITEM_SAFETY_GOGGLES); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_KYOGRE) { Ability(ABILITY_DRIZZLE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_ACID_RAIN, hit: TRUE); MOVE(playerRight, MOVE_METEOR_SHOWER, hit: TRUE); SWITCH(opponentLeft, 2); }
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_NONE);
        EXPECT_EQ(playerLeft->species, SPECIES_CASTFORM_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Patina removing Safety Goggles restores Forecast and permits weather")
{
    GIVEN {
        PLAYER(SPECIES_CASTFORM_NORMAL) { Item(ITEM_SAFETY_GOGGLES); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_KNOCK_OFF, hit: TRUE); }
        TURN { MOVE(opponent, MOVE_RAIN_DANCE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(player->species, SPECIES_CASTFORM_RAINY);
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
    }
}

SINGLE_BATTLE_TEST("Patina ordinary Safety Goggles and Air Lock do not prevent weather setting")
{
    enum Species species;
    enum Item item;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; item = ITEM_SAFETY_GOGGLES; }
    PARAMETRIZE { species = SPECIES_RAYQUAZA; item = ITEM_NONE; }
    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ACID_RAIN, hit: TRUE); }
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_ACID_RAIN);
    }
}
