#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Dreamwalker bypasses Ghost immunity for Normal but not Fighting")
{
    GIVEN {
        PLAYER(SPECIES_MEOWSY) { Ability(ABILITY_DREAMWALKER); }
        OPPONENT(SPECIES_DUSCLOPS);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_LOW_KICK); }
    } SCENE {
        HP_BAR(opponent);
        NOT HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Night Terror creates Spooky Terrain after Taunt or a blocked poison attempt")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_TAUNT; }
    PARAMETRIZE { move = MOVE_TOXIC; }
    GIVEN {
        PLAYER(SPECIES_MEOWSY_ALOLA) { Ability(ABILITY_NIGHT_TERROR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        MESSAGE("The ground became spooky!");
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Night Terror does not trigger on protected targets or opposing screens")
{
    GIVEN {
        PLAYER(SPECIES_MEOWSY_ALOLA) { Ability(ABILITY_NIGHT_TERROR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); MOVE(opponent, MOVE_TAUNT); }
        TURN { MOVE(opponent, MOVE_REFLECT); }
    } SCENE {
        NOT MESSAGE("The ground became spooky!");
    }
}

SINGLE_BATTLE_TEST("Night Terror and Spooky Terrain both damage Dreamwalker while sparing the user")
{
    GIVEN {
        PLAYER(SPECIES_MEOWSY_ALOLA) { Ability(ABILITY_NIGHT_TERROR); }
        OPPONENT(SPECIES_MEOWSY) { Ability(ABILITY_DREAMWALKER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TAUNT); }
    } SCENE {
        MESSAGE("The ground became spooky!");
        HP_BAR(opponent);
        HP_BAR(opponent);
        NOT HP_BAR(player);
    }
}
