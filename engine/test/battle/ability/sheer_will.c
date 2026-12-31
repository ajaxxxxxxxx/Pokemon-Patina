#include "global.h"
#include "test/battle.h"
#include "pokemon.h"
#include "battle_util.h"

SINGLE_BATTLE_TEST("Nidolite Mega Evolves both Nidos and preserves their original species on reversion")
{
    enum Species base, mega;
    enum Ability ability;
    PARAMETRIZE { base = SPECIES_NIDOQUEEN; mega = SPECIES_NIDOQUEEN_MEGA; ability = ABILITY_POISON_POINT; }
    PARAMETRIZE { base = SPECIES_NIDOKING; mega = SPECIES_NIDOKING_MEGA; ability = ABILITY_SHEER_FORCE; }

    GIVEN {
        PLAYER(base) { Ability(ability); Item(ITEM_NIDOLITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        struct FormChangeContext ctx = { .currentSpecies = mega, .heldItem = ITEM_NIDOLITE, .method = FORM_CHANGE_END_BATTLE };
        EXPECT_EQ(player->species, mega);
        EXPECT_EQ(player->ability, ABILITY_SHEER_WILL);
        EXPECT_EQ(GetSpeciesType(mega, 0), TYPE_POISON);
        EXPECT_EQ(GetSpeciesType(mega, 1), TYPE_GROUND);
        EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), base);
    }
}

SINGLE_BATTLE_TEST("Sheer Will removes outgoing and incoming secondary effects but permits Scary Face")
{
    enum Species base;
    PARAMETRIZE { base = SPECIES_NIDOQUEEN; }
    PARAMETRIZE { base = SPECIES_NIDOKING; }

    GIVEN {
        ASSUME(MoveIsAffectedBySheerForce(MOVE_LOW_SWEEP));
        PLAYER(base) { Item(ITEM_NIDOLITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LOW_SWEEP, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_LOW_SWEEP); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SCARY_FACE); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCARY_FACE, opponent);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("Sheer Will boosts eligible attacks by 33 percent and leaves ordinary attacks alone", s16 damage)
{
    enum Move move;
    bool32 suppress;
    PARAMETRIZE { move = MOVE_BODY_SLAM; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_BODY_SLAM; suppress = FALSE; }
    PARAMETRIZE { move = MOVE_TACKLE; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_TACKLE; suppress = FALSE; }

    GIVEN {
        ASSUME(MoveIsAffectedBySheerForce(MOVE_BODY_SLAM));
        ASSUME(!MoveIsAffectedBySheerForce(MOVE_TACKLE));
        PLAYER(SPECIES_NIDOKING) { Item(ITEM_NIDOLITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, suppress ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.33), results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Eeveeite gives Flareon Sheer Will and preserves its physical learnset")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_FLASH_FIRE; }
    PARAMETRIZE { ability = ABILITY_FLAME_BODY; }
    PARAMETRIZE { ability = ABILITY_GUTS; }

    GIVEN {
        PLAYER(SPECIES_FLAREON) { Item(ITEM_EEVEEITE); Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FLARE_BLITZ, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_LOW_SWEEP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        HP_BAR(opponent);
        HP_BAR(player); // Flare Blitz recoil
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LOW_SWEEP, opponent);
        HP_BAR(player);
    } THEN {
        const struct LevelUpMove *moves = GetSpeciesLevelUpLearnset(SPECIES_FLAREON);
        static const enum Move physicalMoves[] = {
            MOVE_FIRE_FANG, MOVE_THUNDER_FANG, MOVE_CAUSTIC_FANG,
            MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_FLARE_BLITZ,
        };
        EXPECT_EQ(player->species, SPECIES_FLAREON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_SHEER_WILL);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(moves == GetSpeciesLevelUpLearnset(SPECIES_FLAREON_MEGA), TRUE);
        for (u32 j = 0; j < ARRAY_COUNT(physicalMoves); j++)
        {
            bool32 found = FALSE;
            for (u32 k = 0; moves[k].move != LEVEL_UP_MOVE_END; k++)
                if (moves[k].move == physicalMoves[j])
                    found = TRUE;
            EXPECT_EQ(found, TRUE);
            EXPECT_EQ(IsSheerForceAffected(physicalMoves[j], ABILITY_SHEER_WILL), TRUE);
        }
    }
}
