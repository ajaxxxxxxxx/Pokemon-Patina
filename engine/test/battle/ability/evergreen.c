#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Tropiusite gives all three slots Evergreen and prevents self-inflicted drops")
{
    enum Ability ability;
    enum Move move;
    PARAMETRIZE { ability = ABILITY_HARVEST; move = MOVE_LEAF_STORM; }
    PARAMETRIZE { ability = ABILITY_SOLAR_POWER; move = MOVE_DRACO_METEOR; }
    PARAMETRIZE { ability = ABILITY_CHLOROPHYLL; move = MOVE_OVERHEAT; }
    PARAMETRIZE { ability = ABILITY_HARVEST; move = MOVE_SUPERPOWER; }
    PARAMETRIZE { ability = ABILITY_HARVEST; move = MOVE_HEADLONG_RUSH; }
    PARAMETRIZE { ability = ABILITY_HARVEST; move = MOVE_SCALE_SHOT; }
    GIVEN {
        PLAYER(SPECIES_TROPIUS) { Ability(ability); Item(ITEM_TROPIUSITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        HP_BAR(opponent);
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = SPECIES_TROPIUS_MEGA, .method = FORM_CHANGE_END_BATTLE, .heldItem = ITEM_TROPIUSITE };
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_TROPIUS);
        EXPECT_EQ(player->species, SPECIES_TROPIUS_MEGA);
        EXPECT_EQ(player->ability, ABILITY_EVERGREEN);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + (move == MOVE_SCALE_SHOT));
    }
}

SINGLE_BATTLE_TEST("Evergreen keeps Curse boosts and blocks enemy drops but permits resets")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SCARY_FACE; }
    PARAMETRIZE { move = MOVE_HAZE; }
    PARAMETRIZE { move = MOVE_CLEAR_SMOG; }
    GIVEN {
        PLAYER(SPECIES_TROPIUS) { Item(ITEM_TROPIUSITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CURSE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, move); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (move == MOVE_SCARY_FACE));
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (move == MOVE_SCARY_FACE));
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Evergreen permits suppression and replacement but blocks copying and swapping")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_GASTRO_ACID; }
    PARAMETRIZE { move = MOVE_SIMPLE_BEAM; }
    PARAMETRIZE { move = MOVE_ROLE_PLAY; }
    PARAMETRIZE { move = MOVE_SKILL_SWAP; }
    PARAMETRIZE { move = MOVE_TRANSFORM; }
    GIVEN {
        PLAYER(SPECIES_TROPIUS) { Item(ITEM_TROPIUSITE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SHADOW_TAG); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, move); }
        TURN { MOVE(player, MOVE_OVERHEAT); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(opponent->ability, move == MOVE_TRANSFORM ? ABILITY_EVERGREEN : ABILITY_SHADOW_TAG);
        EXPECT_EQ(player->ability, move == MOVE_SIMPLE_BEAM ? ABILITY_SIMPLE : ABILITY_EVERGREEN);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - (move == MOVE_GASTRO_ACID ? 2 : move == MOVE_SIMPLE_BEAM ? 4 : 0));
    }
}

SINGLE_BATTLE_TEST("Trace cannot acquire Evergreen on switch-in")
{
    GIVEN {
        PLAYER(SPECIES_TROPIUS) { Item(ITEM_TROPIUSITE); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PORYGON2) { Ability(ABILITY_TRACE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(opponent->ability, ABILITY_TRACE);
    }
}

SINGLE_BATTLE_TEST("Imposter copies Mega Tropius including Evergreen")
{
    GIVEN {
        PLAYER(SPECIES_TROPIUS) { Item(ITEM_TROPIUSITE); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(opponent->ability, ABILITY_EVERGREEN);
    }
}

DOUBLE_BATTLE_TEST("Evergreen cannot be passed to a partner by Entrainment or Receiver")
{
    GIVEN {
        PLAYER(SPECIES_TROPIUS) { Item(ITEM_TROPIUSITE); HP(1); }
        PLAYER(SPECIES_PASSIMIAN) { Ability(ABILITY_RECEIVER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_ENTRAINMENT, target: playerRight, gimmick: GIMMICK_MEGA);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_CELEBRATE);
            MOVE(opponentRight, MOVE_CELEBRATE);
        }
        TURN {
            MOVE(playerLeft, MOVE_CELEBRATE);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_TACKLE, target: playerLeft);
            MOVE(opponentRight, MOVE_CELEBRATE);
        }
    } THEN {
        EXPECT_EQ(playerRight->ability, ABILITY_RECEIVER);
    }
}
