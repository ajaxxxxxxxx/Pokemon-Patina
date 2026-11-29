#include "global.h"
#include "battle_util.h"
#include "test/test.h"

TEST("Acid type effectiveness matches the Patina type chart")
{
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_NONE), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_NONE, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_NORMAL), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_NORMAL, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_FIGHTING), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_FIGHTING, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_FLYING), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_FLYING, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_POISON), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_POISON, TYPE_ACID), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_GROUND), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_GROUND, TYPE_ACID), UQ_4_12(2.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_ROCK), UQ_4_12(2.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ROCK, TYPE_ACID), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_BUG), UQ_4_12(2.0));
    EXPECT_EQ(GetTypeModifier(TYPE_BUG, TYPE_ACID), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_GHOST), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_GHOST, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_STEEL), UQ_4_12(2.0));
    EXPECT_EQ(GetTypeModifier(TYPE_STEEL, TYPE_ACID), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_MYSTERY), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_MYSTERY, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_FIRE), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_FIRE, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_WATER), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_WATER, TYPE_ACID), UQ_4_12(2.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_GRASS), UQ_4_12(2.0));
    EXPECT_EQ(GetTypeModifier(TYPE_GRASS, TYPE_ACID), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_ELECTRIC), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ELECTRIC, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_PSYCHIC), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_PSYCHIC, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_ICE), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ICE, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_DRAGON), UQ_4_12(0.5));
    EXPECT_EQ(GetTypeModifier(TYPE_DRAGON, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_DARK), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_DARK, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_FAIRY), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_FAIRY, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_STELLAR), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_STELLAR, TYPE_ACID), UQ_4_12(1.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_ACID), UQ_4_12(0.0));
    EXPECT_EQ(GetTypeModifier(TYPE_ACID, TYPE_ACID), UQ_4_12(0.0));
}
