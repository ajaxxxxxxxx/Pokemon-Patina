#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_DARK_VOID) == EFFECT_DARK_VOID);
}

SINGLE_BATTLE_TEST("Dark Void inflicts 1-4 turns of sleep (Patina Gen 4)")
{
    u32 turns, count;
    PARAMETRIZE { turns = 1; }
    PARAMETRIZE { turns = 2; }
    PARAMETRIZE { turns = 3; }
    PARAMETRIZE { turns = 4; }
    PASSES_RANDOMLY(1, 4, RNG_SLEEP_TURNS);
    GIVEN {
        ASSUME(B_SLEEP_TURNS == GEN_4);
        PLAYER(SPECIES_DARKRAI) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_DARK_VOID, hit: TRUE); MOVE(opponent, MOVE_CELEBRATE); }
        for (count = 0; count < turns; ++count)
            TURN { MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DARK_VOID, player);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, opponent);
        MESSAGE("The opposing Wobbuffet fell asleep!");
        STATUS_ICON(opponent, sleep: TRUE);
        for (count = 0; count < turns; ++count)
        {
            MESSAGE("The opposing Wobbuffet is fast asleep.");
            NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
            ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, opponent);
        }
        MESSAGE("The opposing Wobbuffet woke up!");
        STATUS_ICON(opponent, none: TRUE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Dark Void can only be used by Darkrai in Gen 7+")
{
    enum Species species;
    bool32 succeeds;

    PARAMETRIZE { species = SPECIES_DARKRAI; succeeds = TRUE; }
    PARAMETRIZE { species = SPECIES_SMEARGLE; succeeds = FALSE; }

    GIVEN {
        WITH_CONFIG(B_DARK_VOID_FAIL, GEN_7);
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (succeeds)
            TURN { MOVE(player, MOVE_DARK_VOID, hit: TRUE); }
        else
            TURN { MOVE(player, MOVE_DARK_VOID); }
    } SCENE {
        if (succeeds)
            ANIMATION(ANIM_TYPE_MOVE, MOVE_DARK_VOID, player);
        else
            NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_DARK_VOID, player);
    } THEN {
        if (succeeds)
            EXPECT_NE(opponent->status1 & STATUS1_SLEEP, 0);
        else
            EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Dark Void can be used by Pokémon other than Darkrai in Gen 4-6")
{
    GIVEN {
        WITH_CONFIG(B_DARK_VOID_FAIL, GEN_6);
        PLAYER(SPECIES_SMEARGLE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DARK_VOID, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DARK_VOID, player);
    } THEN {
        EXPECT_NE(opponent->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Dark Void can be used by a Pokémon transformed into Darkrai")
{
    GIVEN {
        WITH_CONFIG(B_DARK_VOID_FAIL, GEN_7);
        PLAYER(SPECIES_DITTO);
        OPPONENT(SPECIES_DARKRAI) { Moves(MOVE_CELEBRATE, MOVE_DARK_VOID); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRANSFORM); }
        TURN { MOVE(player, MOVE_DARK_VOID, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DARK_VOID, player);
    } THEN {
        EXPECT_NE(opponent->status1 & STATUS1_SLEEP, 0);
    }
}
