#include "global.h"
#include "test/battle.h"
#include "battle_util.h"
#include "battle_ai_util.h"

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


AI_SINGLE_BATTLE_TEST("Patina AI spell eligibility preserves base effects and gates Magic-exclusive effects")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY);
        PLAYER(SPECIES_EEVEE) { Moves(MOVE_CELEBRATE); }
        OPPONENT(species) { Moves(MOVE_HEX, MOVE_OMINOUS_WIND, MOVE_CONFUSE_RAY, MOVE_MAGIC_POWDER); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        const enum Move moves[] = {MOVE_HEX, MOVE_OMINOUS_WIND, MOVE_CONFUSE_RAY, MOVE_MAGIC_POWDER};
        const enum MoveEffect exclusive[] = {MOVE_EFFECT_RANDOM_FROM_LIST, MOVE_EFFECT_RANDOM_COMBAT_STAT_MINUS, MOVE_EFFECT_DISABLE, MOVE_EFFECT_CLEAR_SMOG};
        bool32 magic = species == SPECIES_DELPHOX;
        for (u32 i = 0; i < ARRAY_COUNT(moves); i++)
        {
            bool32 found = FALSE;
            for (u32 j = 0; j < GetMoveAdditionalEffectCount(moves[i]); j++)
            {
                const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(moves[i], j);
                bool32 eligible = effect->moveEffect != exclusive[i] || magic;
                EXPECT_EQ(IsSpellAdditionalEffectEligible(B_BATTLER_1, moves[i], effect), eligible);
                // Test the exact guaranteed-effect gate used by AI scoring.
                struct AdditionalEffect guaranteed = *effect;
                guaranteed.chance = 100;
                EXPECT_EQ(MoveEffectIsGuaranteed(B_BATTLER_1, ABILITY_NONE, &guaranteed, moves[i]), eligible);
                if (effect->moveEffect == exclusive[i])
                    found = TRUE;
            }
            EXPECT(found);
        }
        EXPECT_EQ(HasMoveWithAIEffect(B_BATTLER_1, AI_EFFECT_RESET_STATS), magic);
    }
}

AI_SINGLE_BATTLE_TEST("Patina AI values Magic Powder stat reset only for Magic users")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_PORYGON) { Ability(ABILITY_DOWNLOAD); Moves(MOVE_CELEBRATE); }
        OPPONENT(species) { Moves(MOVE_MAGIC_POWDER, MOVE_SOAK); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            if (species == SPECIES_DELPHOX)
                SCORE_GT(opponent, MOVE_MAGIC_POWDER, MOVE_SOAK);
            else
                SCORE_EQ(opponent, MOVE_MAGIC_POWDER, MOVE_SOAK);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Sheer Force eligibility excludes spell-only bonuses but includes native effects")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_DELPHOX) { Ability(ABILITY_SHEER_FORCE); Moves(MOVE_HEX, MOVE_OMINOUS_WIND, MOVE_MYSTICAL_FIRE, MOVE_MAGICAL_LEAF); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT(!MoveIsAffectedBySheerForce(MOVE_HEX));
        EXPECT(!MoveIsAffectedBySheerForce(MOVE_MAGICAL_LEAF));
        EXPECT(MoveIsAffectedBySheerForce(MOVE_OMINOUS_WIND));
        EXPECT(MoveIsAffectedBySheerForce(MOVE_MYSTICAL_FIRE));
    }
}

SINGLE_BATTLE_TEST("Patina Magic Mystical Fire retains screen breaking under Sheer Force but loses its native stat drop")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SHEER_FORCE; }
    PARAMETRIZE { ability = ABILITY_BLAZE; }
    GIVEN {
        PLAYER(SPECIES_DELPHOX) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_LIGHT_SCREEN, hit: TRUE); }
        TURN { MOVE(player, MOVE_MYSTICAL_FIRE, hit: TRUE, criticalHit: FALSE, secondaryEffect: TRUE); }
    } THEN {
        EXPECT(!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_LIGHTSCREEN));
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - (ability != ABILITY_SHEER_FORCE));
    }
}


DOUBLE_BATTLE_TEST("Patina Mystical Fire resolves its spell against the actual right-hand target")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DELPHOX; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(species) { Ability(ABILITY_TELEPATHY); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(90); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(40); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_LIGHT_SCREEN); }
        TURN { MOVE(playerLeft, MOVE_MYSTICAL_FIRE, target: opponentRight, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(!!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_LIGHTSCREEN), species != SPECIES_DELPHOX);
    }
}
