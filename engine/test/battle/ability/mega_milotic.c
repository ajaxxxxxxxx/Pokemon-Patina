#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Milotite grants Water/Cosmic and Mega Launcher from every Milotic ability slot")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_MARVEL_SCALE; }
    PARAMETRIZE { ability = ABILITY_COMPETITIVE; }
    PARAMETRIZE { ability = ABILITY_CUTE_CHARM; }

    GIVEN {
        PLAYER(SPECIES_MILOTIC) { Ability(ability); Item(ITEM_MILOTITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = SPECIES_MILOTIC_MEGA, .heldItem = ITEM_MILOTITE, .method = FORM_CHANGE_END_BATTLE };
        EXPECT_EQ(player->species, SPECIES_MILOTIC_MEGA);
        EXPECT_EQ(player->ability, ABILITY_MEGA_LAUNCHER);
        EXPECT_EQ(GetSpeciesType(player->species, 0), TYPE_WATER);
        EXPECT_EQ(GetSpeciesType(player->species, 1), TYPE_COSMIC);
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_MILOTIC);
        ctx.method = FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM;
        ctx.currentSpecies = SPECIES_MILOTIC;
        ctx.heldItem = ITEM_BLASTOISINITE;
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_MILOTIC);
    }
}

SINGLE_BATTLE_TEST("Mega Launcher boosts Star Pulse and Flash Cannon but leaves Cosmic Ray unchanged", s16 damage)
{
    enum Move move;
    enum Move setup;
    PARAMETRIZE { move = MOVE_STAR_PULSE; setup = MOVE_GASTRO_ACID; }
    PARAMETRIZE { move = MOVE_STAR_PULSE; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { move = MOVE_FLASH_CANNON; setup = MOVE_GASTRO_ACID; }
    PARAMETRIZE { move = MOVE_FLASH_CANNON; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { move = MOVE_COSMIC_RAY; setup = MOVE_GASTRO_ACID; }
    PARAMETRIZE { move = MOVE_COSMIC_RAY; setup = MOVE_CELEBRATE; }

    GIVEN {
        if (move == MOVE_FLASH_CANNON) {
            PLAYER(SPECIES_BLASTOISE) { Item(ITEM_BLASTOISINITE); }
        } else {
            PLAYER(SPECIES_MILOTIC) { Item(ITEM_MILOTITE); }
        }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, setup); }
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.5), results[3].damage);
        EXPECT_EQ(results[4].damage, results[5].damage);
    }
}
