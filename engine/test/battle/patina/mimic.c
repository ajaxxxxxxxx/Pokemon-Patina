#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Mimic lowers only the highest raw offensive stat or Speed once per disguise")
{
    enum Stat stat;
    PARAMETRIZE { stat = STAT_ATK; }
    PARAMETRIZE { stat = STAT_SPATK; }
    PARAMETRIZE { stat = STAT_SPEED; }
    GIVEN {
        PLAYER(SPECIES_EGGVOUR) { Ability(ABILITY_MIMIC); Speed(10); }
        PLAYER(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_WOBBUFFET) {
            Attack(100);
            SpAttack(stat == STAT_ATK ? 100 : 110);
            Speed(stat == STAT_SPEED ? 120 : stat == STAT_SPATK ? 110 : 100);
            Item(ITEM_CHOICE_SCARF);
        }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ILLUSION_OFF, player);
        ABILITY_POPUP(player, ABILITY_MIMIC);
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_MIMIC);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - (stat == STAT_ATK));
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - (stat == STAT_SPATK));
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - (stat == STAT_SPEED));
    }
}

SINGLE_BATTLE_TEST("Patina Mimic respects Clear Body and Contrary")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_CLEAR_BODY; }
    PARAMETRIZE { ability = ABILITY_CONTRARY; }
    GIVEN {
        PLAYER(SPECIES_MIMIEGG);
        PLAYER(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Attack(100); SpAttack(20); Speed(30); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } THEN {
        EXPECT_EQ(gBattleStruct->illusion[B_BATTLER_0].state, ILLUSION_OFF);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (ability == ABILITY_CONTRARY));
    }
}

SINGLE_BATTLE_TEST("Patina Mimic has no penalty without a disguise")
{
    GIVEN {
        PLAYER(SPECIES_EGGVOUR);
        OPPONENT(SPECIES_MAGIKARP) { Attack(100); SpAttack(10); Speed(30); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Mimic reveals on successful Transform and preserves the disguise on failure")
{
    bool32 fails;
    PARAMETRIZE { fails = FALSE; }
    PARAMETRIZE { fails = TRUE; }
    GIVEN {
        PLAYER(SPECIES_EGGVOUR) { Speed(10); }
        PLAYER(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN {
            if (fails)
                MOVE(opponent, MOVE_DIG);
            MOVE(player, MOVE_TRANSFORM);
        }
    } THEN {
        EXPECT_EQ(!!player->volatiles.transformed, !fails);
        EXPECT_EQ(gBattleStruct->illusion[B_BATTLER_0].state, fails ? ILLUSION_ON : ILLUSION_OFF);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Patina Mimic can reveal itself by transforming into its ally")
{
    GIVEN {
        PLAYER(SPECIES_EGGVOUR);
        PLAYER(SPECIES_PIKACHU);
        PLAYER(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_TRANSFORM, target: playerRight); }
    } THEN {
        EXPECT_EQ(playerLeft->species, SPECIES_PIKACHU);
        EXPECT_EQ(gBattleStruct->illusion[B_BATTLER_0].state, ILLUSION_OFF);
        EXPECT_EQ(playerRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Ambush takes the hit before passing boosts to the replacement")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_AMBUSH) == -6);
        PLAYER(SPECIES_EGGVOUR) { Speed(100); }
        PLAYER(SPECIES_MAGIKARP) { Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALM_MIND); }
        TURN { MOVE(opponent, MOVE_WATER_GUN); MOVE(player, MOVE_AMBUSH); SEND_OUT(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AMBUSH, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_MAGIKARP);
        EXPECT_EQ(player->hp, player->maxHP);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}
