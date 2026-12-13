#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Defeatist swaps offensive stats at half HP and restores them after healing")
{
    enum Move move;
    s16 above, half, below, restored;
    PARAMETRIZE { move = MOVE_SCRATCH; }
    PARAMETRIZE { move = MOVE_SWIFT; }
    GIVEN {
        PLAYER(SPECIES_ARCHEN) { Ability(ABILITY_DEFEATIST); MaxHP(400); HP(300); Attack(160); Defense(80); SpAttack(120); SpDefense(60); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
        TURN { MOVE(opponent, MOVE_SEISMIC_TOSS, hit: TRUE); }
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
        TURN { MOVE(opponent, MOVE_SEISMIC_TOSS, hit: TRUE); }
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
        TURN { MOVE(player, MOVE_RECOVER, hit: TRUE); }
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &above);
        HP_BAR(player, hp: 200);
        HP_BAR(opponent, captureDamage: &half);
        HP_BAR(player, hp: 100);
        HP_BAR(opponent, captureDamage: &below);
        HP_BAR(player, hp: 300);
        HP_BAR(opponent, captureDamage: &restored);
    } THEN {
        EXPECT_GT(above, half);
        EXPECT_EQ(half, below);
        EXPECT_EQ(above, restored);
        EXPECT_EQ(player->attack, 160);
        EXPECT_EQ(player->defense, 80);
        EXPECT_EQ(player->spAttack, 120);
        EXPECT_EQ(player->spDefense, 60);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Defeatist swaps defensive stats below half HP and restores them after healing")
{
    enum Move move;
    s16 above, below, restored;
    u16 lowHp, healedHp;
    PARAMETRIZE { move = MOVE_SCRATCH; }
    PARAMETRIZE { move = MOVE_SWIFT; }
    GIVEN {
        PLAYER(SPECIES_ARCHEN) { Ability(ABILITY_DEFEATIST); MaxHP(400); HP(300); Attack(160); Defense(80); SpAttack(120); SpDefense(60); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); Attack(40); SpAttack(40); }
    } WHEN {
        TURN { MOVE(opponent, move, hit: TRUE, criticalHit: FALSE); }
        TURN { MOVE(opponent, MOVE_SEISMIC_TOSS, hit: TRUE); }
        TURN { MOVE(opponent, move, hit: TRUE, criticalHit: FALSE); }
        TURN { MOVE(player, MOVE_RECOVER, hit: TRUE); }
        TURN { MOVE(opponent, move, hit: TRUE, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(player, captureDamage: &above);
        HP_BAR(player, captureHP: &lowHp);
        HP_BAR(player, captureDamage: &below);
        HP_BAR(player, captureHP: &healedHp);
        HP_BAR(player, captureDamage: &restored);
    } THEN {
        EXPECT_LT(lowHp, 200);
        EXPECT_GT(healedHp, 200);
        EXPECT_GT(above, below);
        EXPECT_EQ(above, restored);
        EXPECT_EQ(player->attack, 160);
        EXPECT_EQ(player->defense, 80);
        EXPECT_EQ(player->spAttack, 120);
        EXPECT_EQ(player->spDefense, 60);
    }
}
