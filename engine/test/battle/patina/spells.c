#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Magic Curse respects Ghost priority and conventional Curse")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_MISMAGIUS; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species) { MaxHP(320); HP(320); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SHADOW_TAG); }
    } WHEN {
        TURN { MOVE(player, MOVE_CURSE, hit: TRUE); }
    } THEN {
        if (species == SPECIES_DELPHOX)
        {
            EXPECT_NE(opponent->ability, ABILITY_SHADOW_TAG);
            EXPECT_EQ(player->hp, 320);
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        }
        else if (species == SPECIES_MISMAGIUS)
        {
            EXPECT_EQ(opponent->ability, ABILITY_SHADOW_TAG);
            EXPECT_EQ(player->hp, 160);
            EXPECT(opponent->volatiles.cursed);
        }
        else
        {
            EXPECT_EQ(opponent->ability, ABILITY_SHADOW_TAG);
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        }
    }
}

SINGLE_BATTLE_TEST("Patina Magic Magical Leaf bypasses Protect but ordinary Magical Leaf does not")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_PROTECT, hit: TRUE); MOVE(player, MOVE_MAGICAL_LEAF, hit: TRUE); }
    } THEN {
        if (species == SPECIES_DELPHOX)
            EXPECT_LT(opponent->hp, 500);
        else
            EXPECT_EQ(opponent->hp, 500);
    }
}

SINGLE_BATTLE_TEST("Patina Mystical Fire breaks Light Screen only for Magic users")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_LIGHT_SCREEN, hit: TRUE); }
        TURN { MOVE(player, MOVE_MYSTICAL_FIRE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(!!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_LIGHTSCREEN), species != SPECIES_DELPHOX);
    }
}

SINGLE_BATTLE_TEST("Patina Magic Confuse Ray disables the last move")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE, hit: TRUE); }
        TURN { MOVE(player, MOVE_CONFUSE_RAY, hit: TRUE); }
    } THEN {
        EXPECT_EQ((enum Move)opponent->volatiles.disabledMove, species == SPECIES_DELPHOX ? MOVE_CELEBRATE : MOVE_NONE);
    }
}

SINGLE_BATTLE_TEST("Patina Magic Powder resets target stat stages only for Magic users")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_EEVEE);
    } WHEN {
        TURN { MOVE(opponent, MOVE_HARDEN, hit: TRUE); }
        TURN { MOVE(player, MOVE_MAGIC_POWDER, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (species != SPECIES_DELPHOX));
    }
}
