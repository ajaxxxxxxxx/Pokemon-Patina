#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Corrosive Terrain increases healing only for grounded Acid types")
{
    enum Species species;
    enum Item item;
    s32 expected;
    PARAMETRIZE { species = SPECIES_VITRIOL; item = ITEM_NONE; expected = 280; }
    PARAMETRIZE { species = SPECIES_VITRIOL; item = ITEM_AIR_BALLOON; expected = 240; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; item = ITEM_NONE; expected = 240; }
    GIVEN {
        PLAYER(species) { Item(item); MaxHP(320); HP(80); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_CORROSIVE_TERRAIN); }
        TURN { MOVE(player, MOVE_RECOVER); }
    } THEN {
        EXPECT_EQ(player->hp, expected);
    }
}

SINGLE_BATTLE_TEST("Patina custom terrains block Rest where specified")
{
    enum Move terrain;
    enum Item item;
    bool32 blocked;
    PARAMETRIZE { terrain = MOVE_CORROSIVE_TERRAIN; item = ITEM_NONE; blocked = TRUE; }
    PARAMETRIZE { terrain = MOVE_ENCHANTED_TERRAIN; item = ITEM_NONE; blocked = TRUE; }
    PARAMETRIZE { terrain = MOVE_CORROSIVE_TERRAIN; item = ITEM_AIR_BALLOON; blocked = FALSE; }
    PARAMETRIZE { terrain = MOVE_ENCHANTED_TERRAIN; item = ITEM_AIR_BALLOON; blocked = FALSE; }
    PARAMETRIZE { terrain = MOVE_CELEBRATE; item = ITEM_NONE; blocked = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(item); MaxHP(160); HP(80); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, terrain); }
        TURN { MOVE(player, MOVE_REST); }
    } THEN {
        EXPECT_EQ(player->hp, blocked ? 80 : 160);
        EXPECT_EQ(!!(player->status1 & STATUS1_SLEEP), !blocked);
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
        TURN { MOVE(player, terrain); }
        TURN { MOVE(player, MOVE_SHADOW_BALL); }
    } THEN {
        EXPECT_EQ(opponent->hp < 320, hit);
    }
}
