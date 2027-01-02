#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Hard Rocker matches Tough Claws for contact and leaves noncontact damage unchanged", s16 damage)
{
    enum Ability ability;
    enum Move move;

    PARAMETRIZE { ability = ABILITY_HARD_ROCKER; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_TOUGH_CLAWS; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_VITAL_SPIRIT; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_HARD_ROCKER; move = MOVE_DRUM_BEATING; }
    PARAMETRIZE { ability = ABILITY_VITAL_SPIRIT; move = MOVE_DRUM_BEATING; }

    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SONIC_SLAM));
        ASSUME(!MoveMakesContact(MOVE_DRUM_BEATING));
        PLAYER(SPECIES_MANKEY) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_GT(results[0].damage, results[2].damage);
        EXPECT_EQ(results[3].damage, results[4].damage);
    }
}

SINGLE_BATTLE_TEST("Hard Rocker blocks Fake Out flinching but allows damage and Intimidate")
{
    GIVEN {
        PLAYER(SPECIES_MANKEY) { Ability(ABILITY_HARD_ROCKER); }
        OPPONENT(SPECIES_EKANS) { Ability(ABILITY_INTIMIDATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_FAKE_OUT); MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_INTIMIDATE);
        MESSAGE("Mankey's Attack fell!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FAKE_OUT, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    }
}

SINGLE_BATTLE_TEST("Hard Rocker prevents direct sleep, Yawn and Rest")
{
    GIVEN {
        PLAYER(SPECIES_MANKEY) { Ability(ABILITY_HARD_ROCKER); MaxHP(200); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SPORE); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_YAWN); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_REST); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HARD_ROCKER);
        NONE_OF { STATUS_ICON(player, sleep: TRUE); }
    } THEN {
        EXPECT_EQ(player->hp, 100);
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, 0);
    }
}
