#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
    ASSUME(GetMoveCategory(MOVE_ECHOED_VOICE) == DAMAGE_CATEGORY_SPECIAL);
}

SINGLE_BATTLE_TEST("Defeatist swaps physical attack at or below half HP", s16 damage)
{
    u32 hp, offense, defense;
    PARAMETRIZE { hp = 201; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 200; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 201; offense = 60; defense = 120; }
    PARAMETRIZE { hp = 199; offense = 120; defense = 60; }
    GIVEN {
        PLAYER(SPECIES_ARCHEN) { Ability(ABILITY_DEFEATIST); MaxHP(400); HP(hp); Attack(offense); Defense(defense); SpAttack(offense); SpDefense(defense); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, results[1].damage);
        EXPECT_EQ(results[1].damage, results[2].damage);
        EXPECT_EQ(results[1].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Defeatist swaps physical defense at or below half HP", s16 damage)
{
    u32 hp, offense, defense;
    PARAMETRIZE { hp = 201; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 200; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 201; offense = 60; defense = 120; }
    PARAMETRIZE { hp = 199; offense = 120; defense = 60; }
    GIVEN {
        PLAYER(SPECIES_ARCHEN) { Ability(ABILITY_DEFEATIST); MaxHP(400); HP(hp); Attack(offense); Defense(defense); SpAttack(offense); SpDefense(defense); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, results[1].damage);
        EXPECT_EQ(results[1].damage, results[2].damage);
        EXPECT_EQ(results[1].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Defeatist swaps special attack at or below half HP", s16 damage)
{
    u32 hp, offense, defense;
    PARAMETRIZE { hp = 201; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 200; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 201; offense = 60; defense = 120; }
    PARAMETRIZE { hp = 199; offense = 120; defense = 60; }
    GIVEN {
        PLAYER(SPECIES_ARCHEN) { Ability(ABILITY_DEFEATIST); MaxHP(400); HP(hp); Attack(offense); Defense(defense); SpAttack(offense); SpDefense(defense); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ECHOED_VOICE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, results[1].damage);
        EXPECT_EQ(results[1].damage, results[2].damage);
        EXPECT_EQ(results[1].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Defeatist swaps special defense at or below half HP", s16 damage)
{
    u32 hp, offense, defense;
    PARAMETRIZE { hp = 201; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 200; offense = 120; defense = 60; }
    PARAMETRIZE { hp = 201; offense = 60; defense = 120; }
    PARAMETRIZE { hp = 199; offense = 120; defense = 60; }
    GIVEN {
        PLAYER(SPECIES_ARCHEN) { Ability(ABILITY_DEFEATIST); MaxHP(400); HP(hp); Attack(offense); Defense(defense); SpAttack(offense); SpDefense(defense); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ECHOED_VOICE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[0].damage, results[1].damage);
        EXPECT_EQ(results[1].damage, results[2].damage);
        EXPECT_EQ(results[1].damage, results[3].damage);
    }
}
