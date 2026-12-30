#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Shield Dust blocks damaging move status secondaries but not damage")
{
    enum Move move = MOVE_CAUSTIC_SPIT;
    u32 status = STATUS1_BURN;
    enum Ability ability = ABILITY_SHADOW_TAG;
    const enum Ability abilities[] = { ABILITY_SHADOW_TAG, ABILITY_SHIELD_DUST };
    for (u32 j = 0; j < ARRAY_COUNT(abilities); j++)
    {
        PARAMETRIZE { move = MOVE_CAUSTIC_SPIT; status = STATUS1_BURN; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_CAUSTIC_SPRAY; status = STATUS1_BURN; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_CORROSIVE_JET; status = STATUS1_BURN; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_CHEMICAL_TORRENT; status = STATUS1_BURN; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_CAUSTIC_FANG; status = STATUS1_CORRODED; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_CORROSIVE_PUNCH; status = STATUS1_BURN; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_CORROSIVE_SPIT; status = STATUS1_POISON; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_ACIDIC_MIST; status = STATUS1_POISON; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_VENOM_SPIT; status = STATUS1_POISON; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_TOXIC_SCRATCH; status = STATUS1_POISON; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_ICE_PUNCH; status = STATUS1_FROSTBITE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_ICE_BEAM; status = STATUS1_FROSTBITE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_POWDER_SNOW; status = STATUS1_FROSTBITE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_ICE_BURN; status = STATUS1_FROSTBITE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_BLIZZARD; status = STATUS1_FREEZE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_ICE_FANG; status = STATUS1_FREEZE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_FREEZING_GLARE; status = STATUS1_FREEZE; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_FREEZE_DRY; status = STATUS1_FREEZE; ability = abilities[j]; }
    }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_POWER_HERB); Speed(200); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); Speed(50); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_LT(opponent->hp, 500);
        EXPECT_EQ(!!(opponent->status1 & status), ability != ABILITY_SHIELD_DUST);
        if (ability == ABILITY_SHIELD_DUST)
            EXPECT_EQ(opponent->status1, 0);
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust blocks Radical Blast burn and poison secondaries")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_SHIELD_DUST; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_RADICAL_BLAST, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_LT(opponent->hp, 500);
        EXPECT_EQ(!!(opponent->status1 & (STATUS1_BURN | STATUS1_POISON)), ability != ABILITY_SHIELD_DUST);
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust blocks target stat drops from added damaging moves")
{
    enum Move move = MOVE_ACID;
    enum Ability ability = ABILITY_SHADOW_TAG;
    const enum Ability abilities[] = { ABILITY_SHADOW_TAG, ABILITY_SHIELD_DUST };
    for (u32 j = 0; j < ARRAY_COUNT(abilities); j++)
    {
        PARAMETRIZE { move = MOVE_ACID; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_ACID_SPRAY; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_EROSION; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_GLEAM; ability = abilities[j]; }
        PARAMETRIZE { move = MOVE_COSMIC_RAY; ability = abilities[j]; }
    }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        s32 total = 0;
        for (u32 stat = STAT_ATK; stat < NUM_BATTLE_STATS; stat++)
            total += (s32)opponent->statStages[stat] - DEFAULT_STAT_STAGE;
        EXPECT_LT(opponent->hp, 500);
        EXPECT_EQ(total, ability == ABILITY_SHIELD_DUST ? 0 : (move == MOVE_ACID_SPRAY ? -2 : -1));
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust blocks Resonant Punch confusion")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_SHIELD_DUST; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(200); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_RESONANT_PUNCH, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_LT(opponent->hp, 500);
        EXPECT_EQ(!!(opponent->volatiles.confusionTimer), ability != ABILITY_SHIELD_DUST);
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust blocks flinching from Ear Splitter and both Patina fangs")
{
    enum Move move;
    enum Ability ability;
    PARAMETRIZE { move = MOVE_EAR_SPLITTER; ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { move = MOVE_EAR_SPLITTER; ability = ABILITY_SHIELD_DUST; }
    PARAMETRIZE { move = MOVE_CAUSTIC_FANG; ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { move = MOVE_CAUSTIC_FANG; ability = ABILITY_SHIELD_DUST; }
    PARAMETRIZE { move = MOVE_CRYSTAL_FANG; ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { move = MOVE_CRYSTAL_FANG; ability = ABILITY_SHIELD_DUST; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(200); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); Speed(50); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); MOVE(opponent, MOVE_SWORDS_DANCE, hit: TRUE); }
    } THEN {
        EXPECT_LT(opponent->hp, 500);
        // Corroded can remove one stage at end of turn. A +2 boost still distinguishes a successful action.
        EXPECT_EQ(opponent->statStages[STAT_ATK] > DEFAULT_STAT_STAGE, ability == ABILITY_SHIELD_DUST);
        if (move == MOVE_CRYSTAL_FANG)
            EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - (ability != ABILITY_SHIELD_DUST));
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust does not block primary Corrode status")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SHIELD_DUST); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORRODE, hit: TRUE); }
    } THEN {
        EXPECT(opponent->status1 & STATUS1_CORRODED);
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust blocks Corrosive Touch inflicted Corroded")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHADOW_TAG; }
    PARAMETRIZE { ability = ABILITY_SHIELD_DUST; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_CORROSIVE_TOUCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, WITH_RNG(RNG_POISON_TOUCH, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_LT(opponent->hp, 500);
        EXPECT_EQ(!!(opponent->status1 & STATUS1_CORRODED), ability != ABILITY_SHIELD_DUST);
    }
}

SINGLE_BATTLE_TEST("Patina Shield Dust leaves self directed effects intact")
{
    enum Move move;
    s32 expected;
    PARAMETRIZE { move = MOVE_INCANTATION; expected = 1; }
    PARAMETRIZE { move = MOVE_CAUSTIC_BEAM; expected = -2; }
    PARAMETRIZE { move = MOVE_POWER_CHORD; expected = -2; }
    PARAMETRIZE { move = MOVE_SPELLSTORM; expected = -2; }
    PARAMETRIZE { move = MOVE_PRISM_BURST; expected = -2; }
    PARAMETRIZE { move = MOVE_SUPERNOVA; expected = -2; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_SHIELD_DUST); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, move, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE), hit: TRUE); }
    } THEN {
        EXPECT_LT(opponent->hp, 500);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + expected);
    }
}
