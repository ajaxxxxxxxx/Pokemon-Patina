#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Hypersonic has Extreme Speed priority and recoils for a quarter of damage dealt")
{
    s16 damage, recoil;

    GIVEN {
        ASSUME(GetMoveType(MOVE_HYPERSONIC) == TYPE_SOUND);
        ASSUME(GetMovePower(MOVE_HYPERSONIC) == 80);
        ASSUME(GetMoveAccuracy(MOVE_HYPERSONIC) == 90);
        ASSUME(GetMoveCategory(MOVE_HYPERSONIC) == DAMAGE_CATEGORY_PHYSICAL);
        ASSUME(MoveMakesContact(MOVE_HYPERSONIC));
        ASSUME(GetMovePriority(MOVE_HYPERSONIC) == GetMovePriority(MOVE_EXTREME_SPEED));
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(20); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYPERSONIC, hit: TRUE); MOVE(opponent, MOVE_QUICK_ATTACK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPERSONIC, player);
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &recoil);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_QUICK_ATTACK, opponent);
    } THEN {
        EXPECT_EQ(recoil, damage / 4);
    }
}

SINGLE_BATTLE_TEST("Patina Hypersonic crashes for a quarter of max HP on a miss or Protect")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(128); MaxHP(256); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (protect) {
            TURN { MOVE(opponent, MOVE_PROTECT); MOVE(player, MOVE_HYPERSONIC); }
        } else {
            TURN { MOVE(player, MOVE_HYPERSONIC, hit: FALSE); }
        }
    } SCENE {
        if (protect)
            ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, opponent);
        MESSAGE("Wobbuffet kept going and crashed!");
        HP_BAR(player, damage: 64);
        NOT HP_BAR(player);
    }
}
