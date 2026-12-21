#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Acid Rain deals one sixteenth per turn and respects passive damage protection")
{
    enum Ability ability;
    enum Item item;
    s32 expected;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; item = ITEM_NONE; expected = 140; }
    PARAMETRIZE { ability = ABILITY_OVERCOAT; item = ITEM_NONE; expected = 160; }
    PARAMETRIZE { ability = ABILITY_MAGIC_GUARD; item = ITEM_NONE; expected = 160; }
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; item = ITEM_SAFETY_GOGGLES; expected = 160; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Item(item); MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_RAIN, hit: TRUE); }
        TURN {}
    } THEN {
        EXPECT_EQ(opponent->hp, expected);
    }
}

SINGLE_BATTLE_TEST("Patina Acid Rain is suppressed by weather negation")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_AIR_LOCK; }
    PARAMETRIZE { ability = ABILITY_CLOUD_NINE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_RAIN, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp, ability == ABILITY_SHADOW_TAG ? 150 : 160);
    }
}

SINGLE_BATTLE_TEST("Patina Meteor Shower replaces Acid Rain without accumulating stat stages")
{
    GIVEN {
        PLAYER(SPECIES_SUICUNE);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_RAIN, hit: TRUE); }
        TURN { MOVE(player, MOVE_METEOR_SHOWER, hit: TRUE); }
        TURN {}
        TURN {}
    } THEN {
        EXPECT_EQ(opponent->hp, 150);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Crystal types are immune to sandstorm chip")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_CRYOGONAL; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { MaxHP(160); HP(160); }
    } WHEN {
        TURN { MOVE(player, MOVE_SANDSTORM, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp, species == SPECIES_CRYOGONAL ? 160 : 150);
    }
}

SINGLE_BATTLE_TEST("Patina Solar Prism charges only outside Sunlight and Meteor Shower")
{
    enum Move weather;
    PARAMETRIZE { weather = MOVE_CELEBRATE; }
    PARAMETRIZE { weather = MOVE_SUNNY_DAY; }
    PARAMETRIZE { weather = MOVE_METEOR_SHOWER; }
    GIVEN {
        ASSUME(IsTwoTurnMove(MOVE_SOLAR_PRISM));
        ASSUME(!IsTwoTurnSemiInvulnerableMove(MOVE_SOLAR_PRISM));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, weather, hit: TRUE); }
        TURN { MOVE(player, MOVE_SOLAR_PRISM, hit: TRUE); }
    } THEN {
        if (weather == MOVE_CELEBRATE)
            EXPECT_EQ(opponent->hp, 500);
        else
            EXPECT(opponent->hp < 500);
    }
}
