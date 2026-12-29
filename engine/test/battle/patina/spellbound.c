#include "global.h"
#include "test/battle.h"
#include "battle_util.h"
#include "battle_main.h"

SINGLE_BATTLE_TEST("Spellbound Wands change both typing and Invocation and revert on removal")
{
    enum Item wand;
    enum Species form;
    enum Type type;
    PARAMETRIZE { wand = ITEM_THORN_WAND; form = SPECIES_NOVIXEN_THORN; type = TYPE_GRASS; }
    PARAMETRIZE { wand = ITEM_TIDE_WAND; form = SPECIES_NOVIXEN_TIDE; type = TYPE_WATER; }
    PARAMETRIZE { wand = ITEM_COAL_WAND; form = SPECIES_NOVIXEN_COAL; type = TYPE_FIRE; }
    PARAMETRIZE { wand = ITEM_STORM_WAND; form = SPECIES_NOVIXEN_STORM; type = TYPE_ELECTRIC; }
    PARAMETRIZE { wand = ITEM_UMBRA_WAND; form = SPECIES_NOVIXEN_UMBRA; type = TYPE_DARK; }
    PARAMETRIZE { wand = ITEM_ECTO_WAND; form = SPECIES_NOVIXEN_ECTO; type = TYPE_GHOST; }
    GIVEN {
        PLAYER(form) { Item(wand); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_KNOCK_OFF); }
    } THEN {
        struct FormChangeContext ctx = {
            .method = FORM_CHANGE_ITEM_HOLD,
            .currentSpecies = SPECIES_NOVIXEN,
            .ability = ABILITY_SPELLBOUND,
            .heldItem = wand,
        };
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), form);
        EXPECT_EQ(player->item, wand);
        EXPECT_EQ(GetSpeciesType(form, 0), TYPE_MAGIC);
        EXPECT_EQ(GetSpeciesType(form, 1), type);
        EXPECT_EQ(GetDynamicMoveType(NULL, MOVE_INVOCATION, B_POSITION_PLAYER_LEFT, ABILITY_SPELLBOUND, HOLD_EFFECT_NONE, MON_IN_BATTLE), type);
        ctx.currentSpecies = form;
        ctx.heldItem = ITEM_NONE;
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_NOVIXEN);
    }
}

SINGLE_BATTLE_TEST("Invocation applies the Coal or Tide effect instead of confusion")
{
    enum Item wand;
    enum Species form;
    PARAMETRIZE { wand = ITEM_COAL_WAND; form = SPECIES_PROVIXEN_COAL; }
    PARAMETRIZE { wand = ITEM_TIDE_WAND; form = SPECIES_PROVIXEN_TIDE; }
    GIVEN {
        PLAYER(form) { Item(wand); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_INVOCATION, secondaryEffect: TRUE, criticalHit: FALSE); }
    } THEN {
        if (wand == ITEM_COAL_WAND)
            EXPECT(opponent->status1 & STATUS1_BURN);
        else
            EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
    }
}
