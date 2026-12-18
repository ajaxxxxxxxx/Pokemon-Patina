#include "global.h"
#include "test/battle.h"
#include "battle_z_move.h"

SINGLE_BATTLE_TEST("Patina Eevium Z upgrades Last Resort for Eevee and each evolution")
{
    enum Species species;
    enum Move zMove;
    s32 stages;
    PARAMETRIZE { species = SPECIES_EEVEE; zMove = MOVE_EXTREME_EVOBOOST; stages = 2; }
    PARAMETRIZE { species = SPECIES_FAMILIEON; zMove = MOVE_EXTREME_EVOBOOST; stages = 2; }
    PARAMETRIZE { species = SPECIES_VAPOREON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_JOLTEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_FLAREON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_ESPEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_UMBREON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_LEAFEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_GLACEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_SYLVEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_CHAMPEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_ZEPHYREON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_NOXEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_LOAMEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_LITHEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_PAPILEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_SPECTREON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_FERREON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_DRAKEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_ERODEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_ZIRCEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_JINXIEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_LUNEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }
    PARAMETRIZE { species = SPECIES_EXPLOUDEON; zMove = MOVE_FRANTIC_EVOBOOST; stages = 1; }

    GIVEN {
        PLAYER(species) { Item(ITEM_EEVIUM_Z); Moves(MOVE_TACKLE, MOVE_LAST_RESORT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LAST_RESORT, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, zMove, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_EVASION], DEFAULT_STAT_STAGE);
        EXPECT_EQ(GetSignatureZMove(MOVE_TACKLE, species, ITEM_EEVIUM_Z), MOVE_NONE);
        EXPECT_EQ(GetSignatureZMove(MOVE_LAST_RESORT, species, ITEM_NORMALIUM_Z), MOVE_NONE);
        EXPECT_EQ(GetSignatureZMove(MOVE_LAST_RESORT, SPECIES_SMEARGLE, ITEM_EEVIUM_Z), MOVE_NONE);
    }
}

SINGLE_BATTLE_TEST("Patina Frantic Evoboost respects Simple and Contrary")
{
    enum Ability ability;
    s32 stages;
    PARAMETRIZE { ability = ABILITY_SIMPLE; stages = 2; }
    PARAMETRIZE { ability = ABILITY_CONTRARY; stages = -1; }
    GIVEN {
        PLAYER(SPECIES_VAPOREON) { Ability(ABILITY_WATER_ABSORB); Item(ITEM_EEVIUM_Z); Moves(MOVE_CELEBRATE, MOVE_LAST_RESORT); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SKILL_SWAP); }
        TURN { MOVE(player, MOVE_LAST_RESORT, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FRANTIC_EVOBOOST, player);
    } THEN {
        EXPECT_EQ(player->ability, ability);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + stages);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + stages);
    }
}

SINGLE_BATTLE_TEST("Patina Soundium Z upgrades a Sound attack to Wonderwall")
{
    GIVEN {
        PLAYER(SPECIES_CHATOT) { Item(ITEM_SOUNDIUM_Z); Moves(MOVE_SONIC_WAVE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SONIC_WAVE, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WONDERWALL, player);
        HP_BAR(opponent);
    }
}
