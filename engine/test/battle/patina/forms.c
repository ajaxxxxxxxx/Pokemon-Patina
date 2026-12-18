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

SINGLE_BATTLE_TEST("Patina Mega Luneon Auspex raises the defense matching the foe's higher offense")
{
    u16 atk, spAtk;
    enum Stat raised;
    PARAMETRIZE { atk = 200; spAtk = 100; raised = STAT_DEF; }
    PARAMETRIZE { atk = 100; spAtk = 200; raised = STAT_SPDEF; }
    PARAMETRIZE { atk = 100; spAtk = 100; raised = STAT_SPDEF; }
    GIVEN {
        PLAYER(SPECIES_LUNEON) { Item(ITEM_EEVEEITE); Ability(ABILITY_REGENERATOR); }
        OPPONENT(SPECIES_WOBBUFFET) { Attack(atk); SpAttack(spAtk); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_AUSPEX);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_LUNEON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_AUSPEX);
        EXPECT_EQ(player->types[0], TYPE_COSMIC);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (raised == STAT_DEF));
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + (raised == STAT_SPDEF));
    }
}

SINGLE_BATTLE_TEST("Patina Auspex compares current offensive stat stages rather than base offenses")
{
    GIVEN {
        PLAYER(SPECIES_LUNEON) { Item(ITEM_EEVEEITE); Ability(ABILITY_REGENERATOR); }
        OPPONENT(SPECIES_WOBBUFFET) { Attack(100); SpAttack(150); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SWORDS_DANCE); }
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Patina Auspex compares both living opponents' combined offensive stats")
{
    GIVEN {
        PLAYER(SPECIES_LUNEON) { Item(ITEM_EEVEEITE); Ability(ABILITY_FRIEND_GUARD); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { Attack(200); SpAttack(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Attack(80); SpAttack(200); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(playerLeft->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Patina Exploudeon Mega Evolves with Eeveeite from all base abilities")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_AFTERMATH; }
    PARAMETRIZE { ability = ABILITY_SHEER_FORCE; }
    PARAMETRIZE { ability = ABILITY_RECKLESS; }
    GIVEN {
        PLAYER(SPECIES_EXPLOUDEON) { Item(ITEM_EEVEEITE); Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_EXPLOUDEON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_AMPLIFIER);
        EXPECT_EQ(player->types[0], TYPE_SOUND);
    }
}
