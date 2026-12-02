#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina icy moves inflict their assigned status")
{
    enum Move move;
    u32 status;
    PARAMETRIZE { move = MOVE_ICE_BEAM; status = STATUS1_FROSTBITE; }
    PARAMETRIZE { move = MOVE_ICE_PUNCH; status = STATUS1_FROSTBITE; }
    PARAMETRIZE { move = MOVE_POWDER_SNOW; status = STATUS1_FROSTBITE; }
    PARAMETRIZE { move = MOVE_BLIZZARD; status = STATUS1_FREEZE; }
    PARAMETRIZE { move = MOVE_ICE_FANG; status = STATUS1_FREEZE; }
    PARAMETRIZE { move = MOVE_FREEZE_DRY; status = STATUS1_FREEZE; }
    PARAMETRIZE { move = MOVE_FREEZING_GLARE; status = STATUS1_FREEZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        if (status == STATUS1_FROSTBITE) {
            ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_FRB, opponent);
            STATUS_ICON(opponent, frostbite: TRUE);
        } else {
            ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_FRZ, opponent);
            STATUS_ICON(opponent, freeze: TRUE);
        }
    }
}

SINGLE_BATTLE_TEST("Ice types in either type slot cannot be frozen or frostbitten")
{
    enum Move move;
    enum Species species;
    PARAMETRIZE { move = MOVE_ICE_BEAM; species = SPECIES_SNORUNT; }
    PARAMETRIZE { move = MOVE_BLIZZARD; species = SPECIES_SNORUNT; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; species = SPECIES_DEWGONG; }
    PARAMETRIZE { move = MOVE_BLIZZARD; species = SPECIES_DEWGONG; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; species = SPECIES_FROSLASS; }
    PARAMETRIZE { move = MOVE_BLIZZARD; species = SPECIES_FROSLASS; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, move); }
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Neither Freeze nor Frostbite can be inflicted in sunlight")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ICE_BEAM; }
    PARAMETRIZE { move = MOVE_BLIZZARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY); MOVE(player, move); }
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}
