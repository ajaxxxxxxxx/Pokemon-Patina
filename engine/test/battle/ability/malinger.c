#include "global.h"
#include "test/battle.h"
#include "battle_main.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Slakingite replaces a pending Truant turn and keeps Malinger until battle-end reversion")
{
    GIVEN {
        PLAYER(SPECIES_SLAKING) { Ability(ABILITY_TRUANT); Item(ITEM_SLAKINGITE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(800); HP(800); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_TACKLE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_POUND); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, player);
    } THEN {
        struct Pokemon mon = gPlayerParty[0];
        EXPECT_EQ(player->species, SPECIES_SLAKING_MEGA);
        EXPECT_EQ(player->ability, ABILITY_MALINGER);
        EXPECT_EQ(GetMonAbility(&mon), ABILITY_MALINGER);
        EXPECT_EQ(TryFormChange(&mon, FORM_CHANGE_END_BATTLE, B_TRAINER_PLAYER), TRUE);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_SLAKING);
        EXPECT_EQ(GetMonAbility(&mon), ABILITY_TRUANT);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_SLAKINGITE);
    }
}

SINGLE_BATTLE_TEST("Malinger scales burn, frostbite and poison damage and halves Speed")
{
    u32 status;
    u16 damage;
    PARAMETRIZE { status = STATUS1_POISON; damage = 60; }
    PARAMETRIZE { status = STATUS1_BURN; damage = 30; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; damage = 30; }
    GIVEN {
        PLAYER(SPECIES_SLAKING) { Ability(ABILITY_MALINGER); Speed(120); Status1(status); MaxHP(320); HP(320); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(80); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        HP_BAR(player, damage: damage);
    }
}

SINGLE_BATTLE_TEST("Malinger applies its multiplier after Toxic escalation and rounds down")
{
    GIVEN {
        PLAYER(SPECIES_SLAKING) { Ability(ABILITY_MALINGER); MaxHP(240); HP(240); Status1(STATUS1_TOXIC_POISON); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(player, damage: 22);
        HP_BAR(player, damage: 45);
        HP_BAR(player, damage: 67);
    }
}

SINGLE_BATTLE_TEST("Malinger halves Speed for any major status and stacks with paralysis and Frozen")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_PARALYSIS; }
    PARAMETRIZE { status = STATUS1_FREEZE; }
    PARAMETRIZE { status = STATUS1_CORRODED; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_SLEEP; }
    GIVEN {
        PLAYER(SPECIES_SLAKING) { Ability(ABILITY_MALINGER); Speed(120); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        player->status1 = status;
        EXPECT_EQ(GetBattlerTotalSpeedStat(B_BATTLER_0, ABILITY_MALINGER, HOLD_EFFECT_NONE), (status & STATUS1_SPEED_CONTROL) ? 30 : 60);
        player->status1 = STATUS1_NONE;
        EXPECT_EQ(GetBattlerTotalSpeedStat(B_BATTLER_0, ABILITY_MALINGER, HOLD_EFFECT_NONE), 120);
    }
}
