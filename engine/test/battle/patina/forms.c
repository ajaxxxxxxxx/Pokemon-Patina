#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Mega Beedrill keeps its regional identity")
{
    enum Species species, mega;
    PARAMETRIZE { species = SPECIES_BEEDRILL; mega = SPECIES_BEEDRILL_MEGA; }
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; mega = SPECIES_BEEDRILL_PATINA_MEGA; }
    GIVEN {
        PLAYER(species) { Item(ITEM_BEEDRILLITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}

SINGLE_BATTLE_TEST("Patina Familieon Mega Evolves using Eeveeite")
{
    GIVEN {
        PLAYER(SPECIES_FAMILIEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_FAMILIEON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_FAMILIAL_BOND);
    }
}

SINGLE_BATTLE_TEST("Patina Familial Bond uses a quarter-strength second hit")
{
    s16 damage[2];
    GIVEN {
        PLAYER(SPECIES_FAMILIEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &damage[0]);
        HP_BAR(opponent, captureDamage: &damage[1]);
        MESSAGE("The Pokémon was hit 2 times!");
    } THEN {
        EXPECT_MUL_EQ(damage[0], Q_4_12(0.25), damage[1]);
    }
}

SINGLE_BATTLE_TEST("Patina Zirceon's Starfall weather persists when Eeveeite grants Spell Prism")
{
    GIVEN {
        PLAYER(SPECIES_ZIRCEON) { Ability(ABILITY_STARFALL); Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SHADOW_TAG); }
    } WHEN {
        TURN { MOVE(player, MOVE_CURSE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ZIRCEON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_SPELL_PRISM);
        EXPECT_NE(opponent->ability, ABILITY_SHADOW_TAG);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->types[0], TYPE_CRYSTAL);
        EXPECT(gBattleWeather & B_WEATHER_METEOR_SHOWER);
    }
}

SINGLE_BATTLE_TEST("Patina Jinxieon Mega Evolves from each base ability into mono-Magic with Enchanted Surge")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_PRANKSTER; }
    PARAMETRIZE { ability = ABILITY_MAGICIAN; }
    PARAMETRIZE { ability = ABILITY_MAGIC_GUARD; }
    GIVEN {
        PLAYER(SPECIES_JINXIEON) { Ability(ability); Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_JINXIEON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_ENCHANTED_SURGE);
        EXPECT_EQ(player->types[0], TYPE_MAGIC);
    }
}
