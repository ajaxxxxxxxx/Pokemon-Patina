#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina regional and custom Mega forms revert at battle end")
{
    enum Species species;
    enum Item item;
    PARAMETRIZE { species = SPECIES_BEEDRILL; item = ITEM_BEEDRILLITE; }
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; item = ITEM_BEEDRILLITE; }
    PARAMETRIZE { species = SPECIES_FAMILIEON; item = ITEM_EEVEEITE; }
    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), species);
    }
}

SINGLE_BATTLE_TEST("Patina regional and custom Mega forms revert on fainting")
{
    enum Species species;
    enum Item item;
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; item = ITEM_BEEDRILLITE; }
    PARAMETRIZE { species = SPECIES_FAMILIEON; item = ITEM_EEVEEITE; }
    GIVEN {
        WITH_CONFIG(B_FAINTING_KEEPS_FORM, GEN_9);
        PLAYER(species) { HP(1); Item(item); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(75); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE);
            MOVE(opponent, MOVE_SCRATCH, hit: TRUE);
            SEND_OUT(player, 1);
        }
        TURN { USE_ITEM(player, ITEM_REVIVE, 0); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->species, species);
    }
}
