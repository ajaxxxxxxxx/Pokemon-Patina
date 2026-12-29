#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Fatal Barb and Tombstone raise Attack by three stages only on a KO")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_FATAL_BARB; }
    PARAMETRIZE { move = MOVE_TOMBSTONE; }
    GIVEN {
        PLAYER(SPECIES_SELMATEK) { Ability(ABILITY_TECHNICIAN); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move); SEND_OUT(opponent, 1); }
        TURN { MOVE(player, move, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("Skill Link makes Barb Volley hit five times without a poison effect")
{
    GIVEN {
        ASSUME(IsMultiHitMove(MOVE_BARB_VOLLEY));
        ASSUME(GetMoveAdditionalEffectCount(MOVE_BARB_VOLLEY) == 0);
        PLAYER(SPECIES_SELKET) { Ability(ABILITY_SKILL_LINK); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_BARB_VOLLEY, hit: TRUE, criticalHit: FALSE); }
    } SCENE {
        MESSAGE("The Pokémon was hit 5 times!");
    } THEN {
        EXPECT_EQ(opponent->status1, 0);
    }
}
