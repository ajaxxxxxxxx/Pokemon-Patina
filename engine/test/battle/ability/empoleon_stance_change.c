#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Empoleonite starts in Emperor and both attacks switch to Conqueror while status preserves stance")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_CELEBRATE; }
    PARAMETRIZE { move = MOVE_AQUA_JET; }
    PARAMETRIZE { move = MOVE_BUBBLE; }
    GIVEN {
        PLAYER(SPECIES_EMPOLEON) { Item(ITEM_EMPOLEONITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = player->species, .method = FORM_CHANGE_END_BATTLE, .heldItem = ITEM_EMPOLEONITE };
        EXPECT_EQ(player->species, (move == MOVE_CELEBRATE ? SPECIES_EMPOLEON_MEGA_EMPEROR : SPECIES_EMPOLEON_MEGA_CONQUEROR));
        EXPECT_EQ(player->ability, ABILITY_STANCE_CHANGE);
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_EMPOLEON);
    }
}

SINGLE_BATTLE_TEST("Imperial Guard restores Emperor even if Protect's shared consecutive roll fails")
{
    bool32 repeat;
    PARAMETRIZE { repeat = FALSE; }
    PARAMETRIZE { repeat = TRUE; }
    GIVEN {
        PLAYER(SPECIES_EMPOLEON) { Item(ITEM_EMPOLEONITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BULLET_PUNCH, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        if (repeat) {
            TURN { MOVE(player, MOVE_PROTECT); MOVE(opponent, MOVE_TACKLE); }
            TURN { MOVE(player, MOVE_IMPERIAL_GUARD, WITH_RNG(RNG_PROTECT_FAIL, 2)); MOVE(opponent, MOVE_TACKLE); }
        } else {
            TURN { MOVE(player, MOVE_IMPERIAL_GUARD); MOVE(opponent, MOVE_TACKLE); }
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_EMPOLEON_MEGA_EMPEROR);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->hp < player->maxHP, repeat);
    }
}

SINGLE_BATTLE_TEST("Mega Empoleon resets to Emperor on switching")
{
    GIVEN {
        PLAYER(SPECIES_EMPOLEON) { Item(ITEM_EMPOLEONITE); }
        PLAYER(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AQUA_JET, gimmick: GIMMICK_MEGA); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_EMPOLEON_MEGA_EMPEROR);
    }
}

SINGLE_BATTLE_TEST("A faster Fake Out interrupts Imperial Guard before the stance changes")
{
    GIVEN {
        PLAYER(SPECIES_EMPOLEON) { Item(ITEM_EMPOLEONITE); }
        OPPONENT(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_PERSIAN) { Speed(400); }
    } WHEN {
        TURN { MOVE(player, MOVE_AQUA_JET, gimmick: GIMMICK_MEGA); SWITCH(opponent, 1); }
        TURN { MOVE(player, MOVE_IMPERIAL_GUARD); MOVE(opponent, MOVE_FAKE_OUT); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_EMPOLEON_MEGA_CONQUEROR);
    }
}

DOUBLE_BATTLE_TEST("Base Empoleon shields itself and blocks spread damage but allies remain vulnerable to single targets")
{
    bool32 attackAlly;
    PARAMETRIZE { attackAlly = FALSE; }
    PARAMETRIZE { attackAlly = TRUE; }
    GIVEN {
        PLAYER(SPECIES_EMPOLEON);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_IMPERIAL_GUARD);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_ROCK_SLIDE, hit: TRUE);
            if (attackAlly) MOVE(opponentRight, MOVE_TACKLE, target: playerRight);
            else MOVE(opponentRight, MOVE_TACKLE, target: playerLeft);
        }
    } THEN {
        EXPECT_EQ(playerLeft->species, SPECIES_EMPOLEON);
        EXPECT_EQ(playerLeft->hp, playerLeft->maxHP);
        EXPECT_EQ(playerRight->hp < playerRight->maxHP, attackAlly);
        EXPECT_EQ(opponentRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Feint against a partner breaks Imperial Guard's spread shield only")
{
    GIVEN {
        PLAYER(SPECIES_EMPOLEON);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_IMPERIAL_GUARD);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_FEINT, target: playerRight);
            MOVE(opponentRight, MOVE_ROCK_SLIDE, hit: TRUE);
        }
    } SCENE {
        HP_BAR(playerRight);
        HP_BAR(playerRight);
    } THEN {
        EXPECT_EQ(playerLeft->hp, playerLeft->maxHP);
    }
}
