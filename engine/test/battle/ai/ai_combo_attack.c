#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"


AI_DOUBLE_BATTLE_TEST("Combo Attack: Fusion Flare will be chosen if partner acts directly before (with AI_FLAG_DEEP_PARTNER_THINKING)")
{
    u32 speed = 0;
    PARAMETRIZE { speed = 30; }
    PARAMETRIZE { speed = 11; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_FUSION_FLARE) == EFFECT_FUSION_COMBO);
        ASSUME(GetMoveEffect(MOVE_FUSION_BOLT) == EFFECT_FUSION_COMBO);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_DEEP_PARTNER_THINKING);
        TIE_BREAK_TARGET(TARGET_TIE_LO,0);
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); }
        OPPONENT(SPECIES_RESHIRAM) { Speed(speed); Moves(MOVE_FUSION_FLARE, MOVE_FLAMETHROWER); }
        OPPONENT(SPECIES_ZEKROM) { Speed(40); Moves(MOVE_FUSION_BOLT); }
    } WHEN {
        TURN {
            if (speed == 30) {
                EXPECT_MOVE(opponentLeft, MOVE_FUSION_FLARE, target:playerLeft);
                EXPECT_MOVE(opponentRight, MOVE_FUSION_BOLT, target:playerLeft);
            } else { // Flamethrower gets the best damage move
                EXPECT_MOVE(opponentLeft, MOVE_FLAMETHROWER, target:playerLeft);
                EXPECT_MOVE(opponentRight, MOVE_FUSION_BOLT, target:playerLeft);
            }
        }
    }
}


AI_DOUBLE_BATTLE_TEST("Combo Attack: Fusion moves will be chosen if partner acts directly before (no AI_FLAG_DEEP_PARTNER_THINKING)")
{
    u32 playerLeftSpeed, opponentLeftSpeed, playerRightSpeed, opponentRightSpeed;
    bool32 partnersAreAdjacent;
    // Turn order: opponentLeft, opponentRight, playerRight, playerLeft.
    PARAMETRIZE { playerLeftSpeed = 10; opponentLeftSpeed = 40; playerRightSpeed = 20; opponentRightSpeed = 30; partnersAreAdjacent = TRUE; }
    // Turn order: opponentLeft, playerRight, playerLeft, opponentRight.
    PARAMETRIZE { playerLeftSpeed = 20; opponentLeftSpeed = 40; playerRightSpeed = 30; opponentRightSpeed = 10; partnersAreAdjacent = FALSE; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_FUSION_FLARE) == EFFECT_FUSION_COMBO);
        ASSUME(GetMoveEffect(MOVE_FUSION_BOLT) == EFFECT_FUSION_COMBO);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        TIE_BREAK_TARGET(TARGET_TIE_LO,0);
        PLAYER(SPECIES_WOBBUFFET) { Speed(playerLeftSpeed); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(playerRightSpeed); }
        OPPONENT(SPECIES_RESHIRAM) { Speed(opponentLeftSpeed); Moves(MOVE_FUSION_FLARE, MOVE_FLAMETHROWER); }
        OPPONENT(SPECIES_ZEKROM) { Speed(opponentRightSpeed); Moves(MOVE_FUSION_BOLT); }
    } WHEN {
        TURN {
            if (partnersAreAdjacent) {
                EXPECT_MOVE(opponentLeft, MOVE_FUSION_FLARE, target:playerLeft);
                EXPECT_MOVE(opponentRight, MOVE_FUSION_BOLT, target:playerLeft);
            } else {
                EXPECT_MOVE(opponentLeft, MOVE_FLAMETHROWER, target:playerLeft);
                EXPECT_MOVE(opponentRight, MOVE_FUSION_BOLT, target:playerLeft);
            }
        }
    }
}

AI_DOUBLE_BATTLE_TEST("Combo Attack: AI_FLAG_DEEP_PARTNER_THINKING prevents poor selection of Magnet Rise (normal order)")
{
    u64 flags = 0;
    PARAMETRIZE { flags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT; }
    PARAMETRIZE { flags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_DEEP_PARTNER_THINKING; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_EARTHQUAKE) == EFFECT_EARTHQUAKE);
        ASSUME(GetMoveEffect(MOVE_MAGNET_RISE) == EFFECT_MAGNET_RISE);
        ASSUME(GetMoveEffect(MOVE_FLAMETHROWER) == EFFECT_HIT);
        AI_FLAGS(flags);
        TIE_BREAK_TARGET(TARGET_TIE_LO,0);
        PLAYER(SPECIES_LEAVANNY) { Speed(10); }
        PLAYER(SPECIES_LEAVANNY) { Speed(20); }
        OPPONENT(SPECIES_HEATRAN) { Speed(30); Moves(MOVE_MAGNET_RISE, MOVE_SCRATCH); }
        OPPONENT(SPECIES_HEATRAN) { Speed(40); Moves(MOVE_EARTHQUAKE, MOVE_FLAMETHROWER); }
        WITH_CONFIG(AI_REVERSE_BATTLER_LOGIC_ORDER_CHANCE, 0);
    } WHEN {
        TURN {
            EXPECT_MOVE(opponentRight, MOVE_FLAMETHROWER);
            if (flags & AI_FLAG_DEEP_PARTNER_THINKING)
            {
                EXPECT_MOVE(opponentLeft, MOVE_SCRATCH);
                SCORE_EQ_VAL(opponentLeft, MOVE_MAGNET_RISE, AI_SCORE_DEFAULT, target: playerLeft);
            }
            else
            {
                EXPECT_MOVE(opponentLeft, MOVE_MAGNET_RISE);
                SCORE_EQ_VAL(opponentLeft, MOVE_MAGNET_RISE, AI_SCORE_DEFAULT + DECENT_EFFECT, target: playerLeft);
            }
        }
    }
}

AI_DOUBLE_BATTLE_TEST("Combo Attack: AI_FLAG_DEEP_PARTNER_THINKING prevents poor selection of Magnet Rise (reversed)")
{
    u64 flags = 0;
    PARAMETRIZE { flags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT; }
    PARAMETRIZE { flags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_DEEP_PARTNER_THINKING; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_EARTHQUAKE) == EFFECT_EARTHQUAKE);
        ASSUME(GetMoveEffect(MOVE_MAGNET_RISE) == EFFECT_MAGNET_RISE);
        ASSUME(GetMoveEffect(MOVE_FLAMETHROWER) == EFFECT_HIT);
        AI_FLAGS(flags);
        TIE_BREAK_TARGET(TARGET_TIE_LO,0);
        PLAYER(SPECIES_LEAVANNY) { Speed(10); }
        PLAYER(SPECIES_LEAVANNY) { Speed(20); }
        OPPONENT(SPECIES_HEATRAN) { Speed(30); Moves(MOVE_MAGNET_RISE, MOVE_SCRATCH); }
        OPPONENT(SPECIES_HEATRAN) { Speed(40); Moves(MOVE_EARTHQUAKE, MOVE_FLAMETHROWER); }
        WITH_CONFIG(AI_REVERSE_BATTLER_LOGIC_ORDER_CHANCE, 100);
    } WHEN {
        TURN {
            EXPECT_MOVE(opponentRight, MOVE_FLAMETHROWER);
            // Here the Magnet Rise user thinks second, so it can see no EQ and passes in both cases
            EXPECT_MOVE(opponentLeft, MOVE_SCRATCH);
            SCORE_EQ_VAL(opponentLeft, MOVE_MAGNET_RISE, AI_SCORE_DEFAULT, target: playerLeft);
        }
    }
}
