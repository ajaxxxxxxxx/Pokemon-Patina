#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina Amplifier boosts Sound-type and sound-flagged moves once each", s16 damage)
{
    enum Move move;
    bool32 suppressed;
    PARAMETRIZE { move = MOVE_PERCUSSION; suppressed = TRUE; }
    PARAMETRIZE { move = MOVE_PERCUSSION; suppressed = FALSE; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; suppressed = TRUE; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; suppressed = FALSE; }
    PARAMETRIZE { move = MOVE_EAR_SPLITTER; suppressed = TRUE; }
    PARAMETRIZE { move = MOVE_EAR_SPLITTER; suppressed = FALSE; }
    PARAMETRIZE { move = MOVE_TACKLE; suppressed = TRUE; }
    PARAMETRIZE { move = MOVE_TACKLE; suppressed = FALSE; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_PERCUSSION) == TYPE_SOUND);
        ASSUME(!IsSoundMove(MOVE_PERCUSSION));
        ASSUME(GetMoveType(MOVE_HYPER_VOICE) != TYPE_SOUND);
        ASSUME(IsSoundMove(MOVE_HYPER_VOICE));
        ASSUME(GetMoveType(MOVE_EAR_SPLITTER) == TYPE_SOUND);
        ASSUME(IsSoundMove(MOVE_EAR_SPLITTER));
        ASSUME(GetMoveType(MOVE_TACKLE) != TYPE_SOUND);
        ASSUME(!IsSoundMove(MOVE_TACKLE));
        PLAYER(SPECIES_MUSEON) { Item(ITEM_EEVEEITE); Ability(ABILITY_AFTERMATH); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); MOVE(opponent, suppressed ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(player, move, hit: TRUE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_LE(abs((s32)Q_4_12_TO_INT(results[0].damage * Q_4_12(1.3)) - results[1].damage), 10);
        EXPECT_LE(abs((s32)Q_4_12_TO_INT(results[2].damage * Q_4_12(1.3)) - results[3].damage), 10);
        EXPECT_LE(abs((s32)Q_4_12_TO_INT(results[4].damage * Q_4_12(1.3)) - results[5].damage), 10);
        EXPECT_EQ(results[6].damage, results[7].damage);
    }
}

SINGLE_BATTLE_TEST("Patina Amplifier does not reduce incoming sound move damage", s16 damage)
{
    bool32 suppressed;
    PARAMETRIZE { suppressed = TRUE; }
    PARAMETRIZE { suppressed = FALSE; }
    GIVEN {
        PLAYER(SPECIES_MUSEON) { Ability(ABILITY_AFTERMATH); Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); MOVE(opponent, suppressed ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_HYPER_VOICE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Patina Amplifier cannot bypass Soundproof with flagged Normal or unflagged Sound moves")
{
    GIVEN {
        ASSUME(IsSoundMove(MOVE_HYPER_VOICE));
        ASSUME(!IsSoundMove(MOVE_PERCUSSION));
        ASSUME(GetMoveType(MOVE_PERCUSSION) == TYPE_SOUND);
        PLAYER(SPECIES_MUSEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_EXPLOUD) { Ability(ABILITY_SOUNDPROOF); }
    } WHEN {
        TURN { MOVE(player, MOVE_HYPER_VOICE, gimmick: GIMMICK_MEGA, hit: TRUE); }
        TURN { MOVE(player, MOVE_PERCUSSION, hit: TRUE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_SOUNDPROOF);
        MESSAGE("It doesn't affect the opposing Exploud…");
        ABILITY_POPUP(opponent, ABILITY_SOUNDPROOF);
        MESSAGE("It doesn't affect the opposing Exploud…");
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP);
    }
}
