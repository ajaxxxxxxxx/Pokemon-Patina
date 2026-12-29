#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Patina paired Howls boost each user's Attack and each partner's Hype once")
{
    GIVEN {
        PLAYER(SPECIES_THUNDPHONY) { Speed(15); Ability(ABILITY_HYPE); }
        PLAYER(SPECIES_THUMPHONY) { Speed(10); Ability(ABILITY_HYPE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(5); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_HOWL); MOVE(playerRight, MOVE_HOWL); }
    } SCENE {
        MESSAGE("Thumphony is feeling the hype!");
        MESSAGE("Thundphony is feeling the hype!");
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ((u32)playerLeft->volatiles.bonusCritStages, 1u);
        EXPECT_EQ((u32)playerRight->volatiles.bonusCritStages, 1u);
    }
}

DOUBLE_BATTLE_TEST("Patina paired Boombursts trigger both Hype partners and damage both opponents")
{
    GIVEN {
        PLAYER(SPECIES_THUNDPHONY) { Ability(ABILITY_HYPE); }
        PLAYER(SPECIES_THUMPHONY) { Ability(ABILITY_HYPE); }
        OPPONENT(SPECIES_BLISSEY);
        OPPONENT(SPECIES_BLISSEY);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_BOOMBURST); MOVE(playerRight, MOVE_BOOMBURST); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, playerLeft->maxHP);
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
        EXPECT(opponentLeft->hp < opponentLeft->maxHP);
        EXPECT(opponentRight->hp < opponentRight->maxHP);
        EXPECT_EQ((u32)playerLeft->volatiles.bonusCritStages, 1u);
        EXPECT_EQ((u32)playerRight->volatiles.bonusCritStages, 1u);
    }
}

SINGLE_BATTLE_TEST("Patina Hype and Soundproof block Sound type and sound flag independently")
{
    enum Move move;
    enum Ability ability;
    PARAMETRIZE { move = MOVE_ECHO_STRIKE; ability = ABILITY_HYPE; }
    PARAMETRIZE { move = MOVE_ECHO_STRIKE; ability = ABILITY_SOUNDPROOF; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; ability = ABILITY_HYPE; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; ability = ABILITY_SOUNDPROOF; }
    GIVEN {
        ASSUME(!IsSoundMove(MOVE_ECHO_STRIKE));
        ASSUME(GetMoveType(MOVE_HYPER_VOICE) == TYPE_NORMAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CUBCHESTRA) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move); }
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP);
        EXPECT_EQ((u32)opponent->volatiles.bonusCritStages, ability == ABILITY_HYPE);
    }
}

SINGLE_BATTLE_TEST("Patina Resonate converts Normal attacks and Hype still blocks at the cap")
{
    GIVEN {
        PLAYER(SPECIES_CLUBCHESTRA) { Ability(ABILITY_RESONATE); }
        OPPONENT(SPECIES_CUBCHESTRA) { Ability(ABILITY_HYPE); }
    } WHEN {
        TURN { MOVE(player, MOVE_POUND); }
        TURN { MOVE(player, MOVE_POUND); }
        TURN { MOVE(player, MOVE_POUND); }
        TURN { MOVE(player, MOVE_POUND); }
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP);
        EXPECT_EQ((u32)opponent->volatiles.bonusCritStages, 3u);
    }
}

SINGLE_BATTLE_TEST("Patina Mold Breaker bypasses Hype without granting a critical stage")
{
    GIVEN {
        PLAYER(SPECIES_AXEW) { Ability(ABILITY_MOLD_BREAKER); }
        OPPONENT(SPECIES_THUMPHONY) { Ability(ABILITY_HYPE); }
    } WHEN {
        TURN { MOVE(player, MOVE_PERCUSSION); }
    } THEN {
        EXPECT(opponent->hp < opponent->maxHP);
        EXPECT_EQ((u32)opponent->volatiles.bonusCritStages, 0u);
    }
}

SINGLE_BATTLE_TEST("Patina Hype stages clear on switching out")
{
    GIVEN {
        PLAYER(SPECIES_CUBCHESTRA) { Ability(ABILITY_HYPE); }
        PLAYER(SPECIES_CLUBCHESTRA);
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ECHO_STRIKE); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HYPE);
    } THEN {
        EXPECT_EQ((u32)player->volatiles.bonusCritStages, 0u);
    }
}
