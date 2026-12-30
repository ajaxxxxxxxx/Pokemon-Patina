#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Safekeeping blocks item moves and disables them even before Ghost immunity")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_KNOCK_OFF; }
    PARAMETRIZE { move = MOVE_COVET; }
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_SWITCHEROO; }
    PARAMETRIZE { move = MOVE_TRICK; }
    PARAMETRIZE { move = MOVE_CORROSIVE_GAS; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(move); }
        OPPONENT(SPECIES_SPECTURN) { Ability(ABILITY_SAFEKEEPING); Item(ITEM_SMOOTH_ROCK); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_SAFEKEEPING);
        NONE_OF { HP_BAR(opponent); }
    } THEN {
        EXPECT_EQ(opponent->item, ITEM_SMOOTH_ROCK);
        EXPECT_EQ((u32)player->volatiles.disabledMove, move);
    }
}

SINGLE_BATTLE_TEST("Safekeeping requires an item")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SPECTURN) { Ability(ABILITY_SAFEKEEPING); Item(ITEM_NONE); }
    } WHEN {
        TURN { MOVE(player, MOVE_KNOCK_OFF); }
    } SCENE {
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ((u32)player->volatiles.disabledMove, MOVE_NONE);
    }
}

SINGLE_BATTLE_TEST("Safekeeping prevents healing from the guarded item")
{
    enum Item item;
    PARAMETRIZE { item = ITEM_LEFTOVERS; }
    PARAMETRIZE { item = ITEM_SITRUS_BERRY; }
    PARAMETRIZE { item = ITEM_BERRY_JUICE; }
    GIVEN {
        PLAYER(SPECIES_SPECTURN) { Ability(ABILITY_SAFEKEEPING); Item(item); MaxHP(200); HP(80); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HARDEN); }
    } THEN {
        EXPECT_EQ(player->item, item);
        EXPECT_EQ(player->hp, 80);
    }
}

SINGLE_BATTLE_TEST("Safekeeping releases Magician when Specturn switches out")
{
    GIVEN {
        PLAYER(SPECIES_DELPHOX) { Ability(ABILITY_MAGICIAN); }
        OPPONENT(SPECIES_SPECTURN) { Ability(ABILITY_SAFEKEEPING); Item(ITEM_SMOOTH_ROCK); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_DAMP_ROCK); }
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_SAFEKEEPING);
        ABILITY_POPUP(player, ABILITY_MAGICIAN);
    } THEN {
        EXPECT_EQ(player->item, ITEM_DAMP_ROCK);
        EXPECT_EQ((u32)player->volatiles.safekeepingSources, 0);
    }
}

SINGLE_BATTLE_TEST("Safekeeping suppresses Pickpocket until the keeper faints")
{
    GIVEN {
        PLAYER(SPECIES_SPECTURN) { Ability(ABILITY_SAFEKEEPING); Item(ITEM_SMOOTH_ROCK); HP(1); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SNEASEL) { Ability(ABILITY_PICKPOCKET); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(opponent, MOVE_WATER_GUN); SEND_OUT(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SAFEKEEPING);
    } THEN {
        EXPECT_EQ(opponent->item, ITEM_NONE);
        EXPECT_EQ((u32)opponent->volatiles.safekeepingSources, 0);
    }
}
