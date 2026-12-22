#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_util.h"

AI_SINGLE_BATTLE_TEST("Patina Own Tempo blocks tempo manipulation")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SAME_TEMPO; }
    PARAMETRIZE { move = MOVE_HARMONIZE; }
    PARAMETRIZE { move = MOVE_DEHARMONIZE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_OWN_TEMPO); Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT_VAL(opponent, move, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Leach avoids protected targets")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_LEACH; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_CLEAR_BODY); Attack(150); Defense(60); Speed(100); SpAttack(60); SpDefense(60); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT_VAL(opponent, move, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Leach respects Clear Amulet")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_LEACH; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_CLEAR_AMULET); Attack(150); Defense(60); Speed(100); SpAttack(60); SpDefense(60); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT_VAL(opponent, move, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Appraisal avoids critical hit immunities")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_APPRAISAL; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_BATTLE_ARMOR); Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT_VAL(opponent, move, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Neutralize fails on targets without Acid or Poison")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_NEUTRALIZE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT_VAL(opponent, move, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Redshift avoids an unmodified user")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_REDSHIFT; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT(opponent, move, MOVE_CELEBRATE); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Secret Ward avoids insufficient HP")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SECRET_WARD; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE); MaxHP(200); HP(80); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT(opponent, move, MOVE_CELEBRATE); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina Transmutation avoids Forecast")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_TRANSMUTATION; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_FORECAST); Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(move, MOVE_CELEBRATE);  }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT(opponent, move, MOVE_CELEBRATE); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina AI avoids Jinx after the first turn")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); MaxHP(500); HP(500); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_JINX, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT(opponent, MOVE_JINX, MOVE_CELEBRATE); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina AI avoids redundant Resonate")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_RESONATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_RESONATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT_VAL(opponent, MOVE_RESONATE, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Patina AI recognizes Leach's highest stat and ability protection")
{
    enum Ability ability;
    bool32 canChange;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; canChange = TRUE; }
    PARAMETRIZE { ability = ABILITY_CLEAR_BODY; canChange = FALSE; }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; canChange = FALSE; }
    PARAMETRIZE { ability = ABILITY_SIMPLE; canChange = TRUE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); Attack(150); Defense(60); Speed(100); SpAttack(60); SpDefense(60); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(AI_CanAnyStatChange(B_BATTLER_1, B_BATTLER_0, MOVE_LEACH), canChange);
    }
}

AI_SINGLE_BATTLE_TEST("Patina Redshift scores cleansing debuffs above sacrificing boosts")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        opponent->statStages[STAT_ATK] = DEFAULT_STAT_STAGE - 3;
        s32 lowered = GetFoeStatChangeScore(B_BATTLER_1, B_BATTLER_0, MOVE_REDSHIFT);
        opponent->statStages[STAT_ATK] = DEFAULT_STAT_STAGE + 3;
        EXPECT_GT(lowered, GetFoeStatChangeScore(B_BATTLER_1, B_BATTLER_0, MOVE_REDSHIFT));
    }
}

AI_SINGLE_BATTLE_TEST("Patina Prismatic Burst AI damage is deterministic")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        uq4_12_t effectiveness1, effectiveness2;
        struct SimulatedDamage first = AI_CalcDamageSaveBattlers(MOVE_PRISMATIC_BURST, B_BATTLER_1, B_BATTLER_0, &effectiveness1, GIMMICK_NONE, GIMMICK_NONE);
        struct SimulatedDamage second = AI_CalcDamageSaveBattlers(MOVE_PRISMATIC_BURST, B_BATTLER_1, B_BATTLER_0, &effectiveness2, GIMMICK_NONE, GIMMICK_NONE);
        EXPECT_GT(first.median, 0);
        EXPECT_EQ(first.median, second.median);
        EXPECT_EQ(effectiveness1, effectiveness2);
    }
}

SINGLE_BATTLE_TEST("Patina shared overwrite projection preserves other target types")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        const enum Type types[3] = {TYPE_POISON, TYPE_GHOST, TYPE_FLYING};
        enum Type replacement[3];
        EXPECT(GetMoveTypeOverwriteResult(B_BATTLER_0, MOVE_HARMONIZE, TYPE_SOUND, types, replacement));
        EXPECT_EQ(replacement[0], TYPE_SOUND);
        EXPECT_EQ(replacement[1], TYPE_GHOST);
        EXPECT_EQ(replacement[2], TYPE_FLYING);
        EXPECT(GetMoveTypeOverwriteResult(B_BATTLER_0, MOVE_NEUTRALIZE, TYPE_NORMAL, types, replacement));
        EXPECT_EQ(replacement[0], TYPE_NORMAL);
        EXPECT_EQ(replacement[1], TYPE_GHOST);
        EXPECT_EQ(replacement[2], TYPE_FLYING);
        EXPECT(!GetMoveTypeOverwriteResult(B_BATTLER_0, MOVE_DEHARMONIZE, TYPE_NORMAL, types, replacement));
    }
}

SINGLE_BATTLE_TEST("Patina Magic Powder projection and post-hit screen removal respect Magic typing")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DELPHOX);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        const enum Type types[3] = {TYPE_WATER, TYPE_FLYING, TYPE_MYSTERY};
        enum Type replacement[3];
        EXPECT(GetMoveTypeOverwriteResult(B_BATTLER_0, MOVE_MAGIC_POWDER, TYPE_PSYCHIC, types, replacement));
        EXPECT_EQ(replacement[0], TYPE_PSYCHIC);
        EXPECT_EQ(replacement[1], TYPE_PSYCHIC);
        EXPECT(GetMoveTypeOverwriteResult(B_BATTLER_1, MOVE_MAGIC_POWDER, TYPE_PSYCHIC, types, replacement));
        EXPECT_EQ(replacement[0], TYPE_MAGIC);
        EXPECT_EQ(replacement[1], TYPE_MAGIC);
        EXPECT_EQ(replacement[2], TYPE_MYSTERY);
        EXPECT(!MoveBreaksScreensAfterHit(B_BATTLER_0, MOVE_MYSTICAL_FIRE));
        EXPECT(MoveBreaksScreensAfterHit(B_BATTLER_1, MOVE_MYSTICAL_FIRE));
        EXPECT(MoveBreaksScreensAfterHit(B_BATTLER_0, MOVE_STRIP_COATING));
    }
}

SINGLE_BATTLE_TEST("Patina AI evaluates defensive stats for cross-category attacks under Wonder Room")
{
    bool32 room;
    PARAMETRIZE { room = FALSE; }
    PARAMETRIZE { room = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, room ? MOVE_WONDER_ROOM : MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(AI_GetDefendingStat(MOVE_OSMOTIC_STRIKE), room ? STAT_DEF : STAT_SPDEF);
        EXPECT_EQ(AI_GetDefendingStat(MOVE_CAUSTIC_SQUALL), room ? STAT_DEF : STAT_SPDEF);
        EXPECT_EQ(AI_GetDefendingStat(MOVE_PSYSHOCK), room ? STAT_SPDEF : STAT_DEF);
        EXPECT_EQ(AI_GetDefendingStat(MOVE_TACKLE), room ? STAT_SPDEF : STAT_DEF);
        EXPECT_EQ(AI_GetDefendingStat(MOVE_EMBER), room ? STAT_DEF : STAT_SPDEF);
    }
}

AI_SINGLE_BATTLE_TEST("Patina ordinary trainers know damaging STAB and observed moves only")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_CHECK_BAD_MOVE; }
    PARAMETRIZE { flags = AI_FLAG_BASIC_TRAINER; }
    GIVEN {
        AI_FLAGS(flags | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_TYPHLOSION) { Moves(MOVE_TACKLE, MOVE_FLAMETHROWER, MOVE_THUNDER_PUNCH, MOVE_WILL_O_WISP); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } THEN {
        enum Move *known = GetMovesArray(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT));
        EXPECT_EQ(known[0], MOVE_TACKLE);
        EXPECT_EQ(known[1], MOVE_FLAMETHROWER);
        EXPECT_EQ(known[2], MOVE_NONE);
        EXPECT_EQ(known[3], MOVE_NONE);
    }
}
