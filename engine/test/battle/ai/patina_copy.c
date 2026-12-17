#include "global.h"
#include "test/battle.h"
#include "battle_ai_switch.h"
#include "battle_ai_util.h"
#include "battle_util.h"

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
        EXPECT_EQ(GetBattlerPartyState(B_BATTLER_0)->fieldActions, 1);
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
        EXPECT_EQ(GetBattlerPartyState(B_BATTLER_0)->fieldActions, 2);
        EXPECT(!GetBattlerPartyState(B_BATTLER_1)->setEntryHazard);
    }
}

SINGLE_BATTLE_TEST("Patina: Illusion needs a positive prediction for a voluntary switch")
{
    GIVEN {
        PLAYER(SPECIES_MAGIKARP) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SMEARGLE) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ZOROARK) { Ability(ABILITY_ILLUSION); }
        OPPONENT(SPECIES_ZOROARK_HISUI) { Ability(ABILITY_ILLUSION); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        gAiLogicData->predictingSwitch = FALSE;
        gAiLogicData->predictingMove = FALSE;
        EXPECT(AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
        gAiLogicData->predictingMove = TRUE;
        gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_DARK_PULSE;
        EXPECT(AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
        EXPECT(AI_AvoidVoluntarySwitch(B_BATTLER_1, 2));
        gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_GROWL;
        EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, 1));
        gAiLogicData->predictedMove[B_BATTLER_0] = MOVE_EMBER;
        gAiLogicData->predictingSwitch = TRUE;
        gAiLogicData->shouldSwitch |= 1u << B_BATTLER_0;
        EXPECT(!AI_AvoidVoluntarySwitch(B_BATTLER_1, 2));
    }
}

SINGLE_BATTLE_TEST("Patina: copy evaluation totals gains and losses separately and respects Substitute")
{
    GIVEN {
        PLAYER(SPECIES_CHARMANDER) { Moves(MOVE_DRAGON_DANCE); }
        OPPONENT(SPECIES_SMEARGLE) { Moves(MOVE_CELEBRATE, MOVE_TRANSFORM); }
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_DANCE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        gAiLogicData->predictingMove = FALSE;
        gAiLogicData->predictingSwitch = FALSE;
        EXPECT_GT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        gBattleMons[B_BATTLER_0].statStages[STAT_DEF] = DEFAULT_STAT_STAGE - 2;
        EXPECT_LT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
        gBattleMons[B_BATTLER_0].statStages[STAT_DEF] = DEFAULT_STAT_STAGE;
        gBattleMons[B_BATTLER_0].volatiles.substitute = TRUE;
        EXPECT_LT(AI_CopyScore(B_BATTLER_1, B_BATTLER_0, PARTY_SLOT_NONE), 0);
    }
}
