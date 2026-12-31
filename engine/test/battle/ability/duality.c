#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Duality reacts to status moves, stays quiet on repeats and resets on Hydroclasm")
{
    GIVEN {
        PLAYER(SPECIES_HYDROIL) { Ability(ABILITY_DUALITY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_DANCE); }
        TURN { MOVE(player, MOVE_WATER_GUN); }
        TURN { MOVE(player, MOVE_SUNNY_DAY); }
        TURN { MOVE(player, MOVE_HYDROCLASM); }
    } SCENE {
        MESSAGE("Hydroil focused on Water!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RAIN_DANCE, player);
        NOT MESSAGE("Hydroil focused on Water!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, player);
        MESSAGE("Hydroil focused on Fire!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUNNY_DAY, player);
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("Hydroil lost focus!");
    }
}

SINGLE_BATTLE_TEST("Duality silently resets when switching")
{
    GIVEN {
        PLAYER(SPECIES_HYDROIL);
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        MESSAGE("Hydroil focused on Water!");
        NOT MESSAGE("Hydroil lost focus!");
        MESSAGE("Hydroil focused on Water!");
    }
}

SINGLE_BATTLE_TEST("Hydroclasm resets even when the target protects or is Fairy")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_CLEFABLE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(SPECIES_HYDROIL);
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, MOVE_SUNNY_DAY); }
        TURN { MOVE(player, MOVE_HYDROCLASM); if (species == SPECIES_WOBBUFFET) MOVE(opponent, MOVE_PROTECT); }
    } SCENE {
        MESSAGE("Hydroil focused on Fire!");
        NOT HP_BAR(opponent);
        MESSAGE("Hydroil lost focus!");
    }
}

SINGLE_BATTLE_TEST("Hydroclasm bypasses elemental absorption on both hits")
{
    enum Species species;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_VAPOREON; ability = ABILITY_WATER_ABSORB; }
    PARAMETRIZE { species = SPECIES_FLAREON; ability = ABILITY_FLASH_FIRE; }
    PARAMETRIZE { species = SPECIES_GASTRODON; ability = ABILITY_STORM_DRAIN; }
    GIVEN {
        PLAYER(SPECIES_HYDROIL) { Attack(50); SpAttack(50); }
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYDROCLASM); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        NOT MESSAGE("Hydroil lost focus!");
    }
}

SINGLE_BATTLE_TEST("Wonder Guard Parasect blocks the Water strike but takes the Fire strike")
{
    GIVEN {
        PLAYER(SPECIES_HYDROIL) { Attack(40); SpAttack(40); }
        OPPONENT(SPECIES_PARASECT) { Ability(ABILITY_WONDER_GUARD); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYDROCLASM); }
    } SCENE {
        HP_BAR(opponent);
        NOT HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Hydroclasm uses physical damage after Draco Meteor lowers Special Attack")
{
    GIVEN {
        PLAYER(SPECIES_HYDROIL) { Attack(70); SpAttack(80); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DRACO_METEOR); }
        TURN { MOVE(player, MOVE_HYDROCLASM); MOVE(opponent, MOVE_COUNTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYDROCLASM, player);
        HP_BAR(opponent);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COUNTER, opponent);
        HP_BAR(player);
    }
}
