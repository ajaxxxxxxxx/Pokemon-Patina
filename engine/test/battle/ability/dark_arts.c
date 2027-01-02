#include "global.h"
#include "test/battle.h"
#include "battle_main.h"
#include "battle_util.h"
#include "pokemon.h"

SINGLE_BATTLE_TEST("Dusknoirite keeps Dark Arts across switches and restores the original ability on reversion")
{
    enum Ability baseAbility;
    PARAMETRIZE { baseAbility = ABILITY_PRESSURE; }
    PARAMETRIZE { baseAbility = ABILITY_FRISK; }
    GIVEN {
        PLAYER(SPECIES_DUSKNOIR) { Item(ITEM_DUSKNOIRITE); Ability(baseAbility); }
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
        EXPECT_EQ(player->species, SPECIES_DUSKNOIR_MEGA);
        EXPECT_EQ(player->ability, ABILITY_DARK_ARTS);
        EXPECT_EQ(GetMonAbility(&mon), ABILITY_DARK_ARTS);
        EXPECT_EQ(TryFormChange(&mon, FORM_CHANGE_END_BATTLE, B_TRAINER_PLAYER), TRUE);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_DUSKNOIR);
        EXPECT_EQ(GetMonAbility(&mon), baseAbility);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_DUSKNOIRITE);
    }
}

SINGLE_BATTLE_TEST("Dark Arts sets Trick Room before a faster foe on the Mega Evolution turn")
{
    GIVEN {
        PLAYER(SPECIES_DUSKNOIR) { Item(ITEM_DUSKNOIRITE); Speed(50); }
        OPPONENT(SPECIES_ALAKAZAM) { Speed(150); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRICK_ROOM, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CALM_MIND); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRICK_ROOM, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CALM_MIND, opponent);
    } THEN {
        EXPECT(gFieldStatuses & STATUS_FIELD_TRICK_ROOM);
    }
}

SINGLE_BATTLE_TEST("Dark Arts raises only Magic status moves and preserves higher priority")
{
    GIVEN {
        PLAYER(SPECIES_DUSKNOIR) { Item(ITEM_DUSKNOIRITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REFLECT, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_TRICK_ROOM), 1);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_REFLECT), 1);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_LIGHT_SCREEN), 1);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_MAGIC_COAT), 4);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_ARCANE_IMPACT), 0);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_CONFUSE_RAY), 0);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_WILL_O_WISP), 0);
        EXPECT_EQ(GetBattleMovePriority(B_BATTLER_0, player->ability, MOVE_SHADOW_SNEAK), 1);
    }
}
