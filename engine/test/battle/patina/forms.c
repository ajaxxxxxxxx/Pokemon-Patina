#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Mega Beedrill keeps its regional identity")
{
    enum Species species, mega;
    PARAMETRIZE { species = SPECIES_BEEDRILL; mega = SPECIES_BEEDRILL_MEGA; }
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; mega = SPECIES_BEEDRILL_PATINA_MEGA; }
    GIVEN {
        PLAYER(species) { Item(ITEM_BEEDRILLITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}

SINGLE_BATTLE_TEST("Patina Familieon Mega Evolves using Eeveeite")
{
    GIVEN {
        PLAYER(SPECIES_FAMILIEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_FAMILIEON_MEGA);
        // Familial Bond is planned; the current Mega species uses Adaptability.
        EXPECT_EQ(player->ability, ABILITY_ADAPTABILITY);
    }
}
