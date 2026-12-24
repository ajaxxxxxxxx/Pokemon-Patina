#include "global.h"
#include "test/battle.h"
#include "battle_gimmick.h"
#include "battle_z_move.h"

SINGLE_BATTLE_TEST("Gift Giver lets a slower Delibird use Agility before Quick Attack")
{
    GIVEN {
        PLAYER(SPECIES_DELIBIRD) { Ability(ABILITY_GIFT_GIVER); Speed(50); }
        OPPONENT(SPECIES_RATTATA) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_AGILITY); MOVE(opponent, MOVE_QUICK_ATTACK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AGILITY, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_QUICK_ATTACK, opponent);
    }
}

SINGLE_BATTLE_TEST("Delibird forms share all three Z moves and Presents changes two distinct stats")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELIBIRD; }
    PARAMETRIZE { species = SPECIES_DELIBIRD_CINDER; }
    PARAMETRIZE { species = SPECIES_DELIBIRD_BRINE; }
    GIVEN {
        PLAYER(species) { Ability(ABILITY_GIFT_GIVER); Item(ITEM_PRESENTS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(GetSignatureZMove(MOVE_PRESENT, species, ITEM_NORMALIUM_Z), MOVE_PRESENTS_PRESENTS);
        EXPECT_EQ(GetSignatureZMove(MOVE_PRESENT, species, ITEM_FIRIUM_Z), MOVE_LUMP_OF_COAL);
        EXPECT_EQ(GetSignatureZMove(MOVE_PRESENT, species, ITEM_MAGICIUM_Z), MOVE_SURPRISE);
        EXPECT_EQ(player->item, ITEM_PRESENTS);
        EXPECT_EQ(player->ability, ABILITY_GIFT_GIVER);
        u32 raised = 0, lowered = 0;
        for (u32 stat = STAT_ATK; stat < NUM_STATS; stat++)
        {
            raised += player->statStages[stat] == DEFAULT_STAT_STAGE + 2;
            lowered += player->statStages[stat] == DEFAULT_STAT_STAGE - 1;
        }
        EXPECT_EQ(raised, 1);
        EXPECT_EQ(lowered, 1);
    }
}

SINGLE_BATTLE_TEST("Presents, Presents! applies all six rolls and temporarily replaces Normalium Z")
{
    GIVEN {
        PLAYER(SPECIES_DELIBIRD_BRINE) { Item(ITEM_NORMALIUM_Z); Ability(ABILITY_GIFT_GIVER); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(1000); HP(1000); Item(ITEM_LEFTOVERS); }
    } WHEN {
        TURN { MOVE(player, MOVE_PRESENT, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        HP_BAR(opponent);
    } THEN {
        s32 gain = 0, loss = 0;
        for (u32 stat = STAT_ATK; stat < NUM_STATS; stat++)
        {
            gain += player->statStages[stat] - DEFAULT_STAT_STAGE;
            loss += DEFAULT_STAT_STAGE - opponent->statStages[stat];
        }
        EXPECT_EQ(gain, 3);
        EXPECT_EQ(loss, 3);
        EXPECT_EQ(player->item, ITEM_LEFTOVERS);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Lump of Coal transfers positive and negative stages, removes the item and burns")
{
    GIVEN {
        PLAYER(SPECIES_DELIBIRD_BRINE) { Item(ITEM_FIRIUM_Z); Ability(ABILITY_GIFT_GIVER); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(1000); HP(1000); Item(ITEM_LEFTOVERS); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SHELL_SMASH); }
        TURN { MOVE(player, MOVE_PRESENT, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        HP_BAR(opponent);
        STATUS_ICON(opponent, burn: TRUE);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Surprise! breaks both screens and flinches a slower target")
{
    GIVEN {
        PLAYER(SPECIES_DELIBIRD_CINDER) { Item(ITEM_MAGICIUM_Z); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(1000); HP(1000); Speed(50); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_REFLECT); }
        TURN { MOVE(opponent, MOVE_LIGHT_SCREEN); }
        TURN { MOVE(player, MOVE_PRESENT, gimmick: GIMMICK_Z_MOVE); MOVE(opponent, MOVE_AGILITY); }
    } SCENE {
        HP_BAR(opponent);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_AGILITY, opponent);
    } THEN {
        EXPECT_EQ(gSideStatuses[B_SIDE_OPPONENT] & (SIDE_STATUS_REFLECT | SIDE_STATUS_LIGHTSCREEN), 0);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Flurry strikes before a faster opponent's ordinary move without Gift Giver")
{
    GIVEN {
        PLAYER(SPECIES_DELIBIRD_BRINE) { Ability(ABILITY_PICKUP); Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLURRY); MOVE(opponent, MOVE_AGILITY); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLURRY, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AGILITY, opponent);
    }
}

SINGLE_BATTLE_TEST("Presents, Presents! respects Sticky Hold and keeps the crystal on failed theft")
{
    GIVEN {
        PLAYER(SPECIES_DELIBIRD_BRINE) { Item(ITEM_NORMALIUM_Z); Ability(ABILITY_GIFT_GIVER); }
        OPPONENT(SPECIES_MUK) { Ability(ABILITY_STICKY_HOLD); MaxHP(1000); HP(1000); Item(ITEM_LEFTOVERS); }
    } WHEN {
        TURN { MOVE(player, MOVE_PRESENT, gimmick: GIMMICK_Z_MOVE); }
    } SCENE {
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NORMALIUM_Z);
        EXPECT_EQ(opponent->item, ITEM_LEFTOVERS);
    }
}
