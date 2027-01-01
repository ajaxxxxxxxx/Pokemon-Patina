#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Heavy Metal, Light Metal and Water Veil reduce Sound, Ground and Acid damage respectively by 25 percent", s16 damage)
{
    enum Species species;
    enum Ability ability;
    enum Move move;
    PARAMETRIZE { species = SPECIES_AGGRON; ability = ABILITY_ROCK_HEAD; move = MOVE_SONIC_WAVE; }
    PARAMETRIZE { species = SPECIES_AGGRON; ability = ABILITY_HEAVY_METAL; move = MOVE_SONIC_WAVE; }
    PARAMETRIZE { species = SPECIES_METAGROSS; ability = ABILITY_CLEAR_BODY; move = MOVE_EARTH_POWER; }
    PARAMETRIZE { species = SPECIES_METAGROSS; ability = ABILITY_LIGHT_METAL; move = MOVE_EARTH_POWER; }
    PARAMETRIZE { species = SPECIES_WAILORD; ability = ABILITY_OBLIVIOUS; move = MOVE_CORROSIVE_JET; }
    PARAMETRIZE { species = SPECIES_WAILORD; ability = ABILITY_WATER_VEIL; move = MOVE_CORROSIVE_JET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.75), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(0.75), results[3].damage);
        EXPECT_MUL_EQ(results[4].damage, Q_4_12(0.75), results[5].damage);
    }
}

SINGLE_BATTLE_TEST("Heavy Metal prevents forced switches from moves and Red Card")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ROAR; }
    PARAMETRIZE { move = MOVE_WHIRLWIND; }
    PARAMETRIZE { move = MOVE_DRAGON_TAIL; }
    PARAMETRIZE { move = MOVE_CIRCLE_THROW; }
    PARAMETRIZE { move = MOVE_TACKLE; }
    GIVEN {
        PLAYER(SPECIES_AGGRON) { Ability(ABILITY_HEAVY_METAL); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_RED_CARD); }
    } WHEN {
        if (move == MOVE_TACKLE) {
            TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_CELEBRATE); }
        } else {
            TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, move); }
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_AGGRON);
    }
}

SINGLE_BATTLE_TEST("Light Metal stops enemy Speed drops but permits self drops and other stat drops")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SCARY_FACE; }
    PARAMETRIZE { move = MOVE_BULLDOZE; }
    PARAMETRIZE { move = MOVE_ICY_WIND; }
    PARAMETRIZE { move = MOVE_GROWL; }
    GIVEN {
        PLAYER(SPECIES_METAGROSS) { Ability(ABILITY_LIGHT_METAL); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HAMMER_ARM); MOVE(opponent, move); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - (move == MOVE_GROWL));
    }
}

SINGLE_BATTLE_TEST("Light Metal blocks Sticky Web on entry")
{
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_METAGROSS) { Ability(ABILITY_LIGHT_METAL); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_STICKY_WEB); MOVE(player, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}
