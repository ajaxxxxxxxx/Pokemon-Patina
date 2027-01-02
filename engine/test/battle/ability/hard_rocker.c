#include "global.h"
#include "test/battle.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Hard Rocker matches Tough Claws for contact and leaves noncontact damage unchanged", s16 damage)
{
    enum Ability ability;
    enum Move move;

    PARAMETRIZE { ability = ABILITY_HARD_ROCKER; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_TOUGH_CLAWS; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_VITAL_SPIRIT; move = MOVE_SONIC_SLAM; }
    PARAMETRIZE { ability = ABILITY_HARD_ROCKER; move = MOVE_DRUM_BEATING; }
    PARAMETRIZE { ability = ABILITY_VITAL_SPIRIT; move = MOVE_DRUM_BEATING; }

    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SONIC_SLAM));
        ASSUME(!MoveMakesContact(MOVE_DRUM_BEATING));
        PLAYER(SPECIES_MANKEY) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_GT(results[0].damage, results[2].damage);
        EXPECT_EQ(results[3].damage, results[4].damage);
    }
}

SINGLE_BATTLE_TEST("Hard Rocker blocks Fake Out flinching but allows damage and Intimidate")
{
    GIVEN {
        PLAYER(SPECIES_MANKEY) { Ability(ABILITY_HARD_ROCKER); }
        OPPONENT(SPECIES_EKANS) { Ability(ABILITY_INTIMIDATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_FAKE_OUT); MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_INTIMIDATE);
        MESSAGE("Mankey's Attack fell!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FAKE_OUT, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    }
}

SINGLE_BATTLE_TEST("Hard Rocker prevents direct sleep, Yawn and Rest")
{
    GIVEN {
        PLAYER(SPECIES_MANKEY) { Ability(ABILITY_HARD_ROCKER); MaxHP(200); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SPORE); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_YAWN); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_REST); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HARD_ROCKER);
        NONE_OF { STATUS_ICON(player, sleep: TRUE); }
    } THEN {
        EXPECT_EQ(player->hp, 100);
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Rillaboomite preserves each original ability slot through switching and battle-end reversion")
{
    enum Ability baseAbility;
    PARAMETRIZE { baseAbility = ABILITY_OVERGROW; }
    PARAMETRIZE { baseAbility = ABILITY_GRASSY_SURGE; }

    GIVEN {
        PLAYER(SPECIES_RILLABOOM) { Ability(baseAbility); Item(ITEM_RILLABOOMITE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_FAKE_OUT); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_HYPNOSIS); }
    } SCENE {
        if (baseAbility == ABILITY_GRASSY_SURGE) {
            ABILITY_POPUP(player, ABILITY_GRASSY_SURGE);
        }
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FAKE_OUT, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        NONE_OF { ABILITY_POPUP(player, ABILITY_GRASSY_SURGE); }
        ABILITY_POPUP(player, ABILITY_HARD_ROCKER);
    } THEN {
        struct Pokemon mon = gPlayerParty[0];
        EXPECT_EQ(player->species, SPECIES_RILLABOOM_MEGA);
        EXPECT_EQ(player->ability, ABILITY_HARD_ROCKER);
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, 0);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_RILLABOOM_MEGA);
        EXPECT_EQ(GetMonAbility(&mon), ABILITY_HARD_ROCKER);
        EXPECT_EQ(TryFormChange(&mon, FORM_CHANGE_END_BATTLE, B_TRAINER_PLAYER), TRUE);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_RILLABOOM);
        EXPECT_EQ(GetMonAbility(&mon), baseAbility);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_RILLABOOMITE);
    }
}
