#include "global.h"
#include "test/battle.h"
#include "battle_util.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Torterrite keeps Tectonic across switches and restores the original ability on reversion")
{
    enum Ability baseAbility;
    PARAMETRIZE { baseAbility = ABILITY_OVERGROW; }
    PARAMETRIZE { baseAbility = ABILITY_SHELL_ARMOR; }
    GIVEN {
        PLAYER(SPECIES_TORTERRA) { Item(ITEM_TORTERRITE); Ability(baseAbility); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        struct Pokemon mon = gPlayerParty[0];
        EXPECT_EQ(player->species, SPECIES_TORTERRA_MEGA);
        EXPECT_EQ(player->ability, ABILITY_TECTONIC);
        EXPECT_EQ(GetSpeciesWeight(player->species), 4800);
        EXPECT_EQ(GetBattlerWeight(B_BATTLER_0, player->ability, HOLD_EFFECT_NONE), 9600);
        EXPECT_EQ(GetMonAbility(&mon), ABILITY_TECTONIC);
        EXPECT_EQ(TryFormChange(&mon, FORM_CHANGE_END_BATTLE, B_TRAINER_PLAYER), TRUE);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_TORTERRA);
        EXPECT_EQ(GetMonAbility(&mon), baseAbility);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_TORTERRITE);
    }
}

SINGLE_BATTLE_TEST("Tectonic prevents critical hits unless Mold Breaker bypasses it")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; }
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    GIVEN {
        PLAYER(SPECIES_PINSIR) { Ability(ability); }
        OPPONENT(SPECIES_TORTERRA) { Ability(ABILITY_TECTONIC); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, criticalHit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        if (ability == ABILITY_MOLD_BREAKER) {
            MESSAGE("A critical hit!");
        } else {
            NOT MESSAGE("A critical hit!");
        }
    }
}

SINGLE_BATTLE_TEST("Tectonic reduces Sound type damage by a quarter regardless of sound flag", s16 damage)
{
    enum Ability ability;
    enum Move move;
    PARAMETRIZE { ability = ABILITY_SHELL_ARMOR; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_TECTONIC; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_SHELL_ARMOR; move = MOVE_ROUND; }
    PARAMETRIZE { ability = ABILITY_TECTONIC; move = MOVE_ROUND; }
    PARAMETRIZE { ability = ABILITY_SHELL_ARMOR; move = MOVE_HYPER_VOICE; }
    PARAMETRIZE { ability = ABILITY_TECTONIC; move = MOVE_HYPER_VOICE; }
    GIVEN {
        ASSUME(!IsSoundMove(MOVE_SONIC_SLAM));
        ASSUME(IsSoundMove(MOVE_HYPER_VOICE));
        PLAYER(SPECIES_TORTERRA) { Ability(ability); MaxHP(800); HP(800); }
        OPPONENT(SPECIES_EXPLOUD);
    } WHEN {
        TURN { MOVE(opponent, move); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.75), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(0.75), results[3].damage);
        EXPECT_EQ(results[4].damage, results[5].damage);
    }
}

SINGLE_BATTLE_TEST("Tectonic blocks Roar and Dragon Tail with a healthy replacement available")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ROAR; }
    PARAMETRIZE { move = MOVE_DRAGON_TAIL; }
    GIVEN {
        PLAYER(SPECIES_TORTERRA) { Ability(ABILITY_TECTONIC); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, move); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_TECTONIC);
        MESSAGE("Torterra is anchored in place with its roots!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TORTERRA);
    }
}

SINGLE_BATTLE_TEST("Tectonic prevents Red Card displacement and the card is consumed")
{
    GIVEN {
        PLAYER(SPECIES_TORTERRA) { Ability(ABILITY_TECTONIC); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_RED_CARD); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ITEM_POPUP(opponent, ITEM_RED_CARD);
        MESSAGE("Torterra is anchored in place with its roots!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TORTERRA);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}
