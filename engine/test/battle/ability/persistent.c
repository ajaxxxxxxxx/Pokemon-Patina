#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Persistent extends Tailwind by two turns")
{
    GIVEN {
        WITH_CONFIG(B_TAILWIND_TURNS, GEN_5);
        PLAYER(SPECIES_FIDGIT) { Ability(ABILITY_PERSISTENT); Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(15); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_TAILWIND); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("The opposing Wobbuffet used Celebrate!");
        MESSAGE("Fidgit used Tailwind!");
        for (u32 i = 0; i < 5; i++) {
            MESSAGE("Fidgit used Celebrate!");
            MESSAGE("The opposing Wobbuffet used Celebrate!");
        }
        MESSAGE("The opposing Wobbuffet used Celebrate!");
        MESSAGE("Fidgit used Celebrate!");
    }
}

SINGLE_BATTLE_TEST("Persistent extends Trick Room by two turns")
{
    GIVEN {
        PLAYER(SPECIES_FIDGIT) { Ability(ABILITY_PERSISTENT); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRICK_ROOM); MOVE(opponent, MOVE_CELEBRATE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRICK_ROOM, player);
        for (u32 i = 0; i < 6; i++) {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}
