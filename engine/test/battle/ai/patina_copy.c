#include "global.h"
#include "test/battle.h"
#include "battle_ai_switch.h"
#include "battle_ai_util.h"
#include "battle_util.h"
#include "battle_gimmick.h"

SINGLE_BATTLE_TEST("Patina: failed Sticky Web does not count as a second successful setup")
{
    GIVEN {
        PLAYER(SPECIES_SMEARGLE) { Moves(MOVE_STICKY_WEB); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_STICKY_WEB); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_STICKY_WEB); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT(GetBattlerPartyState(B_BATTLER_0)->setEntryHazard);
        EXPECT_EQ((u32)GetBattlerPartyState(B_BATTLER_0)->fieldActions, 1);
    }
}

SINGLE_BATTLE_TEST("Patina: field setup belongs to the setter and persists across switches")
{
    GIVEN {
        PLAYER(SPECIES_SMEARGLE) { Moves(MOVE_SPIKES); }
        PLAYER(SPECIES_DITTO);
        OPPONENT(SPECIES_MAGIKARP) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPIKES); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SPIKES); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ((u32)GetBattlerPartyState(B_BATTLER_0)->fieldActions, 2);
        EXPECT(!GetBattlerPartyState(B_BATTLER_1)->setEntryHazard);
    }
}

// Exercise the decision helpers with the same battle state and forecast for both
// trainers. Inject the forecast after a turn so no prediction RNG is required.
static void SetCopyForecast(u64 flags, enum Move move)
{
    gAiThinkingStruct->aiFlags[B_BATTLER_1] = flags;
    gAiLogicData->aiPredictionInProgress = FALSE;
    gAiLogicData->predictingSwitch = FALSE;
    gAiLogicData->predictingMove = TRUE;
    gAiLogicData->predictedMove[B_BATTLER_0] = move;
}

SINGLE_BATTLE_TEST("Patina: only a predicted attack restricts either Zoroark form")
{
    GIVEN {
        PLAYER(SPECIES_MAGIKARP) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SMEARGLE) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ZOROARK) { Ability(ABILITY_ILLUSION); }
        OPPONENT(SPECIES_ZOROARK_HISUI) { Ability(ABILITY_ILLUSION); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        for (u32 slot = 1; slot <= 2; slot++)
        {
            // Even a populated forecast must not leak to another trainer.
            SetCopyForecast(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING, MOVE_DARK_PULSE);
            EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, slot));
            gAiThinkingStruct->aiFlags[B_BATTLER_1] |= AI_FLAG_PREDICT_MOVE | AI_FLAG_PREDICT_SWITCH;
            EXPECT(AI_AvoidVoluntarySwitch(B_BATTLER_1, slot));
            gAiLogicData->predictingMove = FALSE;
            EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, slot));
            gAiLogicData->predictingMove = TRUE;
            gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_NONE;
            EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, slot));
            gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_GROWL;
            EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, slot));
            gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_EMBER;
            gAiLogicData->predictingSwitch = TRUE;
            gAiLogicData->shouldSwitch |= 1u << B_BATTLER_0;
            EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, slot));
        }
    }
}

SINGLE_BATTLE_TEST("Patina: Transform bonuses and penalties require a live prediction")
{
    GIVEN {
        PLAYER(SPECIES_CHARMANDER) { Moves(MOVE_DRAGON_DANCE, MOVE_EMBER, MOVE_SURF); }
        OPPONENT(SPECIES_SMEARGLE) { Moves(MOVE_SPIKES, MOVE_TRANSFORM); }
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_DANCE); MOVE(opponent, MOVE_SPIKES); }
        TURN { MOVE(player, MOVE_DRAGON_DANCE); MOVE(opponent, MOVE_SPIKES); }
    } THEN {
        SetCopyForecast(AI_FLAG_BASIC_TRAINER, MOVE_EMBER);
        EXPECT_EQ(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        gAiThinkingStruct->aiFlags[B_BATTLER_1] |= AI_FLAG_PREDICT_MOVE;
        EXPECT_GT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 5);
        gAiLogicData->predictingMove = FALSE;
        EXPECT_EQ(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        SetCopyForecast(AI_FLAG_PREDICT_MOVE, MOVE_SURF);
        EXPECT_LT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        SetCopyForecast(AI_FLAG_BASIC_TRAINER, MOVE_SURF);
        EXPECT_EQ(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        gBattleMons[B_BATTLER_0].statStages[STAT_DEF] = DEFAULT_STAT_STAGE - 2;
        SetCopyForecast(AI_FLAG_PREDICT_MOVE, MOVE_EMBER);
        EXPECT_LT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        gBattleMons[B_BATTLER_0].statStages[STAT_DEF] = DEFAULT_STAT_STAGE;
        gBattleMons[B_BATTLER_0].volatiles.substitute = TRUE;
        EXPECT_LT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
    }
}

SINGLE_BATTLE_TEST("Patina: Imposter intercepts boosted self-resisted attacks only with prediction")
{
    GIVEN {
        PLAYER(SPECIES_CHARMANDER) { Moves(MOVE_DRAGON_DANCE, MOVE_EMBER, MOVE_SURF); }
        PLAYER(SPECIES_MAGIKARP);
        OPPONENT(SPECIES_MAGIKARP) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); Item(ITEM_RED_CARD); Moves(MOVE_TRANSFORM); }
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_DANCE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        SetCopyForecast(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING, MOVE_EMBER);
        AI_PrepareImposterScores(B_BATTLER_1);
        EXPECT_EQ(gAiLogicData->imposterScore[1], 0);
        gAiThinkingStruct->aiFlags[B_BATTLER_1] |= AI_FLAG_PREDICT_MOVE;
        AI_PrepareImposterScores(B_BATTLER_1);
        EXPECT_GE(gAiLogicData->imposterScore[1], 5);
        EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
        EXPECT(ShouldSwitch(B_BATTLER_1));
        EXPECT_EQ(gBattleStruct->AI_monToSwitchIntoId[B_BATTLER_1], 1);
        gBattleStruct->AI_monToSwitchIntoId[B_BATTLER_1] = PARTY_SLOT_NONE;
        gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_SURF;
        AI_PrepareImposterScores(B_BATTLER_1);
        EXPECT(AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
        EXPECT(!ShouldSwitch(B_BATTLER_1));
        // A cached negative evaluation cannot block a later ordinary switch.
        gAiLogicData->predictingMove = FALSE;
        EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
        SetCopyForecast(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING, MOVE_SURF);
        EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
    }
}

AI_SINGLE_BATTLE_TEST("Patina: Enigma can spend Magicium Z on Sparkle copied by ordinary Transform")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ENIGMA);
        PLAYER(SPECIES_SMEARGLE) { Moves(MOVE_SPARKLE); Speed(20); MaxHP(300); HP(300); }
        OPPONENT(SPECIES_SMEARGLE) { Item(ITEM_MAGICIUM_Z); Moves(MOVE_TRANSFORM); Speed(30); MaxHP(300); HP(300); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPARKLE); EXPECT_MOVE(opponent, MOVE_TRANSFORM, gimmick: GIMMICK_NONE); }
        // Named expectations are resolved against the initial moveset before Transform.
        TURN { MOVE(player, MOVE_SPARKLE); EXPECT_MOVE(opponent, moveSlot: 0, gimmick: GIMMICK_Z_MOVE); }
    } THEN {
        EXPECT(gBattleMons[B_BATTLER_1].volatiles.transformed);
        EXPECT_EQ(gBattleMons[B_BATTLER_1].moves[0], MOVE_SPARKLE);
        EXPECT(HasTrainerUsedGimmick(B_BATTLER_1, GIMMICK_Z_MOVE));
    }
}
