#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Roseradeite grants Enchanted Bouquet and both Magical Leaf hits pass Protect")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_NATURAL_CURE; }
    PARAMETRIZE { ability = ABILITY_POISON_POINT; }
    PARAMETRIZE { ability = ABILITY_TECHNICIAN; }
    GIVEN {
        PLAYER(SPECIES_ROSERADE) { Ability(ability); Item(ITEM_ROSERADEITE); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(600); HP(600); }
    } WHEN {
        TURN { MOVE(player, MOVE_MAGICAL_LEAF, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_PROTECT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        HP_BAR(opponent);
        HP_BAR(opponent);
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = SPECIES_ROSERADE_MEGA, .method = FORM_CHANGE_END_BATTLE, .heldItem = ITEM_ROSERADEITE };
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_ROSERADE);
        EXPECT_EQ(player->species, SPECIES_ROSERADE_MEGA);
        EXPECT_EQ(player->ability, ABILITY_ENCHANTED_BOUQUET);
    }
}

SINGLE_BATTLE_TEST("Enchanted Bouquet rolls Acid Spray's special defense drop on both hits")
{
    GIVEN {
        PLAYER(SPECIES_ROSERADE) { Item(ITEM_ROSERADEITE); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(600); HP(600); }
    } WHEN {
        TURN { MOVE(player, MOVE_ACID_SPRAY, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 4);
    }
}

SINGLE_BATTLE_TEST("Spell Foul Play borrows Attack against the lower staged defense and stays physical", s16 damage)
{
    enum Species species;
    enum Move setup;
    u32 spAtk;
    PARAMETRIZE { species = SPECIES_ROSERADE; setup = MOVE_CELEBRATE; spAtk = 100; }
    PARAMETRIZE { species = SPECIES_EGGVOUR; setup = MOVE_CELEBRATE; spAtk = 100; }
    PARAMETRIZE { species = SPECIES_EGGVOUR; setup = MOVE_CELEBRATE; spAtk = 300; }
    PARAMETRIZE { species = SPECIES_EGGVOUR; setup = MOVE_AMNESIA; spAtk = 100; }
    PARAMETRIZE { species = SPECIES_EGGVOUR; setup = MOVE_REFLECT; spAtk = 100; }
    PARAMETRIZE { species = SPECIES_EGGVOUR; setup = MOVE_LIGHT_SCREEN; spAtk = 100; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET) { Attack(100); SpAttack(spAtk); Defense(160); SpDefense(90); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, setup); }
        TURN { MOVE(player, MOVE_FOUL_PLAY); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_EQ(results[2].damage, results[1].damage);
        EXPECT_EQ(results[3].damage, results[0].damage);
        EXPECT_LT(results[4].damage, results[1].damage);
        EXPECT_EQ(results[5].damage, results[1].damage);
    }
}
