#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Gastrodonite preserves the sea and region through Mega Evolution and reversion")
{
    enum Species base, mega;
    enum Ability ability;

    PARAMETRIZE { base = SPECIES_GASTRODON_WEST; mega = SPECIES_GASTRODON_WEST_MEGA; ability = ABILITY_STICKY_HOLD; }
    PARAMETRIZE { base = SPECIES_GASTRODON_EAST; mega = SPECIES_GASTRODON_EAST_MEGA; ability = ABILITY_STORM_DRAIN; }
    PARAMETRIZE { base = SPECIES_GASTRODON_PATINA; mega = SPECIES_GASTRODON_PATINA_MEGA; ability = ABILITY_WATER_ABSORB; }
    PARAMETRIZE { base = SPECIES_GASTRODON_PATINA_EAST; mega = SPECIES_GASTRODON_PATINA_EAST_MEGA; ability = ABILITY_SAND_FORCE; }

    GIVEN {
        PLAYER(base) { Item(ITEM_GASTRODONITE); Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = mega, .method = FORM_CHANGE_END_BATTLE, .heldItem = ITEM_GASTRODONITE };
        EXPECT_EQ(player->species, mega);
        EXPECT_EQ(player->ability, ABILITY_MUDPIE);
        EXPECT_EQ(GetSpeciesType(mega, 0), GetSpeciesType(base, 0));
        EXPECT_EQ(GetSpeciesType(mega, 1), TYPE_GROUND);
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), base);
        ctx.currentSpecies = base;
        ctx.method = FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM;
        ctx.heldItem = ITEM_SWAMPERTITE;
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), base);
    }
}

SINGLE_BATTLE_TEST("Mudpie heals a quarter of max HP from Water and Ground attacks")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_WATER_GUN; }
    PARAMETRIZE { move = MOVE_MUD_SLAP; }
    GIVEN {
        PLAYER(SPECIES_GASTRODON_PATINA) { Item(ITEM_GASTRODONITE); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, move); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_MUDPIE);
        HP_BAR(player);
    } THEN {
        EXPECT_EQ(player->hp, 1 + player->maxHP / 4);
    }
}

DOUBLE_BATTLE_TEST("Mudpie absorbs an ally's Surf or Earthquake")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SURF; }
    PARAMETRIZE { move = MOVE_EARTHQUAKE; }
    GIVEN {
        PLAYER(SPECIES_GASTRODON_EAST) { Item(ITEM_GASTRODONITE); HP(1); }
        PLAYER(SPECIES_SWAMPERT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(playerRight, move); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_MUDPIE);
        HP_BAR(playerLeft);
    } THEN {
        EXPECT_EQ(playerLeft->hp, 1 + playerLeft->maxHP / 4);
    }
}

DOUBLE_BATTLE_TEST("Mudpie protects at full HP without redirecting moves aimed at an ally")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_WATER_GUN; }
    PARAMETRIZE { move = MOVE_MUD_SLAP; }
    GIVEN {
        PLAYER(SPECIES_GASTRODON_WEST) { Item(ITEM_GASTRODONITE); Ability(ABILITY_STORM_DRAIN); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponentLeft, move, target: playerLeft); }
        TURN { MOVE(opponentLeft, move, target: playerRight); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_MUDPIE);
        NOT HP_BAR(playerLeft);
        HP_BAR(playerRight);
    } THEN {
        EXPECT_EQ(playerLeft->hp, playerLeft->maxHP);
    }
}

SINGLE_BATTLE_TEST("Mold Breaker bypasses Mudpie")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_WATER_GUN; }
    PARAMETRIZE { move = MOVE_MUD_SLAP; }
    GIVEN {
        PLAYER(SPECIES_GASTRODON_PATINA_EAST) { Item(ITEM_GASTRODONITE); }
        OPPONENT(SPECIES_HAXORUS) { Ability(ABILITY_MOLD_BREAKER); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, move); }
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_MUDPIE);
        HP_BAR(player);
    }
}
