#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Corrosive Terrain passively heals grounded Acid types by one sixteenth per turn")
{
    enum Species species;
    enum Item item;
    s32 expected;
    PARAMETRIZE { species = SPECIES_VITRIOL; item = ITEM_NONE; expected = 120; }
    PARAMETRIZE { species = SPECIES_VITRIOL; item = ITEM_AIR_BALLOON; expected = 80; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; item = ITEM_NONE; expected = 80; }
    GIVEN {
        PLAYER(species) { Item(item); MaxHP(320); HP(80); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_CORROSIVE_TERRAIN, hit: TRUE); }
        TURN {}
    } THEN {
        EXPECT_EQ(player->hp, expected);
    }
}

SINGLE_BATTLE_TEST("Patina Spooky Terrain permits Ghost attacks against grounded Normal targets")
{
    enum Move terrain;
    enum Item item;
    bool32 hit;
    PARAMETRIZE { terrain = MOVE_CELEBRATE; item = ITEM_NONE; hit = FALSE; }
    PARAMETRIZE { terrain = MOVE_SPOOKY_TERRAIN; item = ITEM_NONE; hit = TRUE; }
    PARAMETRIZE { terrain = MOVE_SPOOKY_TERRAIN; item = ITEM_AIR_BALLOON; hit = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_EEVEE) { Item(item); MaxHP(320); HP(320); }
    } WHEN {
        TURN { MOVE(player, terrain, hit: TRUE); }
        TURN { MOVE(player, MOVE_SHADOW_BALL, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp < 320, hit);
    }
}
