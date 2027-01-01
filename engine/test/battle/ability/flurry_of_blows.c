#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Infernapite gives both ability slots Flurry of Blows for physical and special moves")
{
    enum Move move;
    enum Ability ability;
    PARAMETRIZE { move = MOVE_RAGE_FIST; ability = ABILITY_IRON_FIST; }
    PARAMETRIZE { move = MOVE_EMBER; ability = ABILITY_BLAZE; }
    PARAMETRIZE { move = MOVE_POWER_UP_PUNCH; ability = ABILITY_BLAZE; }
    GIVEN {
        PLAYER(SPECIES_INFERNAPE) { Item(ITEM_INFERNAPITE); Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        HP_BAR(opponent);
        HP_BAR(opponent);
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = SPECIES_INFERNAPE_MEGA, .method = FORM_CHANGE_END_BATTLE, .heldItem = ITEM_INFERNAPITE };
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_INFERNAPE);
        EXPECT_EQ(player->species, SPECIES_INFERNAPE_MEGA);
        EXPECT_EQ(player->ability, ABILITY_FLURRY_OF_BLOWS);
        if (move == MOVE_POWER_UP_PUNCH)
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("Flurry of Blows matches Parental Bond damage on both strikes", s16 first, s16 second)
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_KANGASKHAN; }
    PARAMETRIZE { species = SPECIES_INFERNAPE; }
    GIVEN {
        PLAYER(species) { Item(species == SPECIES_INFERNAPE ? ITEM_INFERNAPITE : ITEM_KANGASKHANITE); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, MOVE_FOUL_PLAY, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].first);
        HP_BAR(opponent, captureDamage: &results[i].second);
    } FINALLY {
        EXPECT_EQ(results[0].first, results[1].first);
        EXPECT_EQ(results[0].second, results[1].second);
        EXPECT_LT(results[1].second, results[1].first);
    }
}

DOUBLE_BATTLE_TEST("Flurry of Blows does not repeat a spread move against two opponents")
{
    GIVEN {
        PLAYER(SPECIES_INFERNAPE) { Item(ITEM_INFERNAPITE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_SWIFT, gimmick: GIMMICK_MEGA);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_CELEBRATE);
            MOVE(opponentRight, MOVE_CELEBRATE);
        }
    } SCENE {
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
        NONE_OF {
            HP_BAR(opponentLeft);
            HP_BAR(opponentRight);
        };
    }
}
