#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Luxrayite grants X-Ray Vision in all slots and Luxray reverts after battle")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_RIVALRY; }
    PARAMETRIZE { ability = ABILITY_INTIMIDATE; }
    PARAMETRIZE { ability = ABILITY_GUTS; }
    GIVEN {
        PLAYER(SPECIES_LUXRAY) { Ability(ability); Item(ITEM_LUXRAYITE); }
        OPPONENT(SPECIES_GASTRODON_WEST);
    } WHEN {
        TURN { MOVE(player, MOVE_SPARK, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        HP_BAR(opponent);
        MESSAGE("It's super effective!");
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = SPECIES_LUXRAY_MEGA, .method = FORM_CHANGE_END_BATTLE, .heldItem = ITEM_LUXRAYITE };
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_LUXRAY);
        EXPECT_EQ(player->species, SPECIES_LUXRAY_MEGA);
        EXPECT_EQ(player->ability, ABILITY_X_RAY_VISION);
    }
}

SINGLE_BATTLE_TEST("X-Ray Vision pierces Ghost immunity and Volt Absorb")
{
    enum Move move;
    enum Species species;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_GENGAR; ability = ABILITY_NONE; move = MOVE_EXTREME_SPEED; }
    PARAMETRIZE { species = SPECIES_JOLTEON; ability = ABILITY_VOLT_ABSORB; move = MOVE_VOLT_TACKLE; }
    GIVEN {
        PLAYER(SPECIES_LUXRAY) { Item(ITEM_LUXRAYITE); }
        OPPONENT(species) { if (ability != ABILITY_NONE) Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("X-Ray Vision bypasses Substitute and prevents accuracy loss")
{
    GIVEN {
        PLAYER(SPECIES_LUXRAY) { Item(ITEM_LUXRAYITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_SAND_ATTACK); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("X-Ray Vision bypasses Reflect but respects Iron Defense", s16 damage)
{
    enum Move move;
    PARAMETRIZE { move = MOVE_CELEBRATE; }
    PARAMETRIZE { move = MOVE_REFLECT; }
    PARAMETRIZE { move = MOVE_IRON_DEFENSE; }
    GIVEN {
        PLAYER(SPECIES_LUXRAY) { Item(ITEM_LUXRAYITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, move); }
        TURN { MOVE(player, MOVE_CRUNCH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_LT(results[2].damage, results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Protect still causes Supercell Slam crash damage against Mega Luxray")
{
    GIVEN {
        PLAYER(SPECIES_LUXRAY) { Item(ITEM_LUXRAYITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SUPERCELL_SLAM, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_PROTECT); }
    } SCENE {
        HP_BAR(player);
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP);
    }
}
