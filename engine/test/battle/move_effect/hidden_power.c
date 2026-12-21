#include "global.h"
#include "test/battle.h"
#include "battle_main.h"

ASSUMPTIONS
{
    ASSUME(GetMoveType(MOVE_HIDDEN_POWER) == TYPE_COSMIC);
    ASSUME(gTypesInfo[TYPE_FIGHTING].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_FLYING].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_POISON].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_GROUND].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_ROCK].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_BUG].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_GHOST].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_STEEL].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_FIRE].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_WATER].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_GRASS].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_ELECTRIC].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_PSYCHIC].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_ICE].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_DRAGON].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_DARK].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_FAIRY].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_ACID].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_MAGIC].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_SOUND].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_CRYSTAL].isHiddenPowerType);
    ASSUME(gTypesInfo[TYPE_COSMIC].isHiddenPowerType);
    ASSUME(!gTypesInfo[TYPE_NONE].isHiddenPowerType);
    ASSUME(!gTypesInfo[TYPE_NORMAL].isHiddenPowerType);
    ASSUME(!gTypesInfo[TYPE_MYSTERY].isHiddenPowerType);
    ASSUME(!gTypesInfo[TYPE_STELLAR].isHiddenPowerType);
}

static const enum Type sPatinaHiddenPowerTypes[64] = {
    TYPE_FIGHTING, TYPE_FIGHTING, TYPE_FIGHTING, TYPE_FLYING, TYPE_FLYING, TYPE_FLYING, TYPE_POISON, TYPE_POISON,
    TYPE_POISON, TYPE_GROUND, TYPE_GROUND, TYPE_GROUND, TYPE_ROCK, TYPE_ROCK, TYPE_ROCK, TYPE_BUG,
    TYPE_BUG, TYPE_BUG, TYPE_GHOST, TYPE_GHOST, TYPE_GHOST, TYPE_STEEL, TYPE_STEEL, TYPE_STEEL,
    TYPE_FIRE, TYPE_FIRE, TYPE_FIRE, TYPE_WATER, TYPE_WATER, TYPE_WATER, TYPE_GRASS, TYPE_GRASS,
    TYPE_ELECTRIC, TYPE_ELECTRIC, TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_PSYCHIC, TYPE_PSYCHIC, TYPE_ICE, TYPE_ICE,
    TYPE_ICE, TYPE_DRAGON, TYPE_DRAGON, TYPE_DRAGON, TYPE_DARK, TYPE_DARK, TYPE_DARK, TYPE_FAIRY,
    TYPE_FAIRY, TYPE_FAIRY, TYPE_ACID, TYPE_ACID, TYPE_ACID, TYPE_MAGIC, TYPE_MAGIC, TYPE_MAGIC,
    TYPE_SOUND, TYPE_SOUND, TYPE_SOUND, TYPE_CRYSTAL, TYPE_CRYSTAL, TYPE_CRYSTAL, TYPE_COSMIC, TYPE_COSMIC,
};

SINGLE_BATTLE_TEST("Patina Hidden Power resolves all 64 IV parity patterns")
{
    u32 bits;
    PARAMETRIZE { bits = 0; }
    PARAMETRIZE { bits = 1; }
    PARAMETRIZE { bits = 2; }
    PARAMETRIZE { bits = 3; }
    PARAMETRIZE { bits = 4; }
    PARAMETRIZE { bits = 5; }
    PARAMETRIZE { bits = 6; }
    PARAMETRIZE { bits = 7; }
    PARAMETRIZE { bits = 8; }
    PARAMETRIZE { bits = 9; }
    PARAMETRIZE { bits = 10; }
    PARAMETRIZE { bits = 11; }
    PARAMETRIZE { bits = 12; }
    PARAMETRIZE { bits = 13; }
    PARAMETRIZE { bits = 14; }
    PARAMETRIZE { bits = 15; }
    PARAMETRIZE { bits = 16; }
    PARAMETRIZE { bits = 17; }
    PARAMETRIZE { bits = 18; }
    PARAMETRIZE { bits = 19; }
    PARAMETRIZE { bits = 20; }
    PARAMETRIZE { bits = 21; }
    PARAMETRIZE { bits = 22; }
    PARAMETRIZE { bits = 23; }
    PARAMETRIZE { bits = 24; }
    PARAMETRIZE { bits = 25; }
    PARAMETRIZE { bits = 26; }
    PARAMETRIZE { bits = 27; }
    PARAMETRIZE { bits = 28; }
    PARAMETRIZE { bits = 29; }
    PARAMETRIZE { bits = 30; }
    PARAMETRIZE { bits = 31; }
    PARAMETRIZE { bits = 32; }
    PARAMETRIZE { bits = 33; }
    PARAMETRIZE { bits = 34; }
    PARAMETRIZE { bits = 35; }
    PARAMETRIZE { bits = 36; }
    PARAMETRIZE { bits = 37; }
    PARAMETRIZE { bits = 38; }
    PARAMETRIZE { bits = 39; }
    PARAMETRIZE { bits = 40; }
    PARAMETRIZE { bits = 41; }
    PARAMETRIZE { bits = 42; }
    PARAMETRIZE { bits = 43; }
    PARAMETRIZE { bits = 44; }
    PARAMETRIZE { bits = 45; }
    PARAMETRIZE { bits = 46; }
    PARAMETRIZE { bits = 47; }
    PARAMETRIZE { bits = 48; }
    PARAMETRIZE { bits = 49; }
    PARAMETRIZE { bits = 50; }
    PARAMETRIZE { bits = 51; }
    PARAMETRIZE { bits = 52; }
    PARAMETRIZE { bits = 53; }
    PARAMETRIZE { bits = 54; }
    PARAMETRIZE { bits = 55; }
    PARAMETRIZE { bits = 56; }
    PARAMETRIZE { bits = 57; }
    PARAMETRIZE { bits = 58; }
    PARAMETRIZE { bits = 59; }
    PARAMETRIZE { bits = 60; }
    PARAMETRIZE { bits = 61; }
    PARAMETRIZE { bits = 62; }
    PARAMETRIZE { bits = 63; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) {
            HPIV(30 + ((bits >> 0) & 1));
            AttackIV(30 + ((bits >> 1) & 1));
            DefenseIV(30 + ((bits >> 2) & 1));
            SpeedIV(30 + ((bits >> 3) & 1));
            SpAttackIV(30 + ((bits >> 4) & 1));
            SpDefenseIV(30 + ((bits >> 5) & 1));
        }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HIDDEN_POWER, hit: TRUE); }
    } THEN {
        EXPECT_EQ(GetDynamicMoveType(&gParties[B_TRAINER_PLAYER][0], MOVE_HIDDEN_POWER, 0, ABILITY_NONE, HOLD_EFFECT_NONE, MON_IN_BATTLE), sPatinaHiddenPowerTypes[bits]);
        EXPECT_EQ(GetDynamicMoveType(&gParties[B_TRAINER_PLAYER][0], MOVE_HIDDEN_POWER, 0, ABILITY_NONE, HOLD_EFFECT_NONE, MON_OUTSIDE_BATTLE), sPatinaHiddenPowerTypes[bits]);
    }
}

SINGLE_BATTLE_TEST("Patina Hidden Power uses the higher offensive stat including stages")
{
    u32 atk, spatk;
    enum Move setup, retaliation;
    PARAMETRIZE { atk = 110; spatk = 100; setup = MOVE_CELEBRATE; retaliation = MOVE_COUNTER; }
    PARAMETRIZE { atk = 100; spatk = 110; setup = MOVE_CELEBRATE; retaliation = MOVE_MIRROR_COAT; }
    PARAMETRIZE { atk = 100; spatk = 100; setup = MOVE_CELEBRATE; retaliation = MOVE_MIRROR_COAT; }
    PARAMETRIZE { atk = 80; spatk = 120; setup = MOVE_SWORDS_DANCE; retaliation = MOVE_COUNTER; }
    PARAMETRIZE { atk = 120; spatk = 80; setup = MOVE_NASTY_PLOT; retaliation = MOVE_MIRROR_COAT; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) {
            Attack(atk); SpAttack(spatk); Speed(100);
            HPIV(30); AttackIV(30); DefenseIV(30);
            SpeedIV(30); SpAttackIV(30); SpDefenseIV(31);
        }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(player, setup); }
        TURN { MOVE(player, MOVE_HIDDEN_POWER, hit: TRUE, criticalHit: FALSE); MOVE(opponent, retaliation, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HIDDEN_POWER, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_MOVE, retaliation, opponent);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Patina Hidden Power does not inherit Photon Geyser ability bypass")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) {
            Attack(110); SpAttack(100);
            HPIV(30); AttackIV(30); DefenseIV(30);
            SpeedIV(30); SpAttackIV(30); SpDefenseIV(31);
        }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_VOLT_ABSORB); HP(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_HIDDEN_POWER, hit: TRUE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_VOLT_ABSORB);
        HP_BAR(opponent);
    }
}

AI_SINGLE_BATTLE_TEST("Patina AI predicts Hidden Power's dynamic damage category")
{
    u32 atk, spatk;
    enum Move alternative;
    PARAMETRIZE { atk = 200; spatk = 20; alternative = MOVE_SWIFT; }
    PARAMETRIZE { atk = 20; spatk = 200; alternative = MOVE_SCRATCH; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(50); Defense(100); SpDefense(100); Speed(20); }
        OPPONENT(SPECIES_WOBBUFFET) {
            Attack(atk); SpAttack(spatk); Speed(100);
            HPIV(30); AttackIV(30); DefenseIV(30);
            SpeedIV(30); SpAttackIV(30); SpDefenseIV(31);
            Moves(MOVE_HIDDEN_POWER, alternative);
        }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_HIDDEN_POWER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HIDDEN_POWER, opponent);
        MESSAGE("Wobbuffet fainted!");
    }
}
