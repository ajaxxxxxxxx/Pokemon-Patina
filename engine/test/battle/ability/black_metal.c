#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Skeledirgite bypasses sound immunity, keeps Black Metal on switching and restores the original ability")
{
    enum Ability baseAbility, immunity;
    PARAMETRIZE { baseAbility = ABILITY_BLAZE; immunity = ABILITY_SOUNDPROOF; }
    PARAMETRIZE { baseAbility = ABILITY_UNAWARE; immunity = ABILITY_HYPE; }
    GIVEN {
        ASSUME(IsSoundMove(MOVE_TORCH_SONG));
        PLAYER(SPECIES_SKELEDIRGE) { Item(ITEM_SKELEDIRGITE); Ability(baseAbility); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(immunity); MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, MOVE_TORCH_SONG, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TORCH_SONG); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        HP_BAR(opponent);
        HP_BAR(opponent);
    } THEN {
        struct Pokemon mon = gPlayerParty[0];
        EXPECT_EQ(player->species, SPECIES_SKELEDIRGE_MEGA);
        EXPECT_EQ(player->ability, ABILITY_BLACK_METAL);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->volatiles.bonusCritStages, 0);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_SKELEDIRGE_MEGA);
        EXPECT_EQ(TryFormChange(&mon, FORM_CHANGE_END_BATTLE, B_TRAINER_PLAYER), TRUE);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_SKELEDIRGE);
        EXPECT_EQ(GetMonAbility(&mon), baseAbility);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_SKELEDIRGITE);
    }
}

SINGLE_BATTLE_TEST("Black Metal preserves Fire absorbers, type immunities and unflagged Sound immunity")
{
    enum Move move;
    enum Ability ability;
    enum Species species;
    PARAMETRIZE { move = MOVE_TORCH_SONG; ability = ABILITY_FLASH_FIRE; species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { move = MOVE_TORCH_SONG; ability = ABILITY_WELL_BAKED_BODY; species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { move = MOVE_SONIC_SLAM; ability = ABILITY_SOUNDPROOF; species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { move = MOVE_SONIC_SLAM; ability = ABILITY_HYPE; species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; ability = ABILITY_SOUNDPROOF; species = SPECIES_GASTLY; }
    GIVEN {
        ASSUME(!IsSoundMove(MOVE_SONIC_SLAM));
        PLAYER(SPECIES_SKELEDIRGE) { Ability(ABILITY_BLACK_METAL); }
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NONE_OF { HP_BAR(opponent); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->volatiles.bonusCritStages, ability == ABILITY_HYPE ? 1 : 0);
    }
}

SINGLE_BATTLE_TEST("Black Metal ignores opposing special offense and defense stages", s16 dealt, s16 taken)
{
    enum Move setup;
    PARAMETRIZE { setup = MOVE_CELEBRATE; }
    PARAMETRIZE { setup = MOVE_CALM_MIND; }
    GIVEN {
        PLAYER(SPECIES_SKELEDIRGE) { Ability(ABILITY_BLACK_METAL); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(opponent, setup); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TORCH_SONG); MOVE(opponent, MOVE_WATER_PULSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].dealt);
        HP_BAR(player, captureDamage: &results[i].taken);
    } FINALLY {
        EXPECT_EQ(results[0].dealt, results[1].dealt);
        EXPECT_EQ(results[0].taken, results[1].taken);
    }
}

SINGLE_BATTLE_TEST("Opposing Unaware ignores Black Metal's Torch Song boosts")
{
    s16 first, second;
    GIVEN {
        PLAYER(SPECIES_SKELEDIRGE) { Ability(ABILITY_BLACK_METAL); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_UNAWARE); MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, MOVE_TORCH_SONG); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TORCH_SONG); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &first);
        HP_BAR(opponent, captureDamage: &second);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(first, second);
    }
}

DOUBLE_BATTLE_TEST("Black Metal Snarl hits both Soundproof and Hype without granting a critical-hit stage")
{
    GIVEN {
        PLAYER(SPECIES_SKELEDIRGE) { Item(ITEM_SKELEDIRGITE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SOUNDPROOF); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_HYPE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_SNARL, gimmick: GIMMICK_MEGA);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_CELEBRATE);
            MOVE(opponentRight, MOVE_CELEBRATE);
        }
    } SCENE {
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
    } THEN {
        EXPECT_EQ(opponentLeft->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponentRight->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponentRight->volatiles.bonusCritStages, 0);
    }
}
