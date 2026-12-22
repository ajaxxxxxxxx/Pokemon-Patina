#include "global.h"
#include "battle.h"
#include "field_move.h"
#include "party_menu.h"
#include "pokemon.h"
#include "test/test.h"

#define TEST_MENU_DIR_DOWN     1
#define TEST_MENU_DIR_UP      -1
#define TEST_MENU_DIR_RIGHT    2

static void SetTestPartySize(enum BattleTrainer trainer, u8 partySize)
{
    for (enum PartySlot i = 0; i < PARTY_SIZE; i++)
        ZeroMonData(&gParties[trainer][i]);

    for (u32 i = 0; i < partySize; i++)
        CreateMon(&gParties[trainer][i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PRESET(0));

    gPartiesCount[trainer] = partySize;
}

TEST("Full multi partner party menu stops down navigation at partner party count")
{
    SetTestPartySize(B_TRAINER_PLAYER, PARTY_SIZE);
    SetTestPartySize(B_TRAINER_PARTNER, 2);
    gPartyMenu.layout = PARTY_LAYOUT_MULTI_FULL_PARTNER;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_DOWN, FALSE, 0), PARTY_SIZE + 1);
}

TEST("Full multi partner party menu allows down navigation through partner party count")
{
    SetTestPartySize(B_TRAINER_PLAYER, 2);
    SetTestPartySize(B_TRAINER_PARTNER, PARTY_SIZE);
    gPartyMenu.layout = PARTY_LAYOUT_MULTI_FULL_PARTNER;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_DOWN, FALSE, 0), 2);
}

TEST("Full multi partner party menu wraps cancel up to partner party count")
{
    SetTestPartySize(B_TRAINER_PLAYER, PARTY_SIZE);
    SetTestPartySize(B_TRAINER_PARTNER, 2);
    gPartyMenu.layout = PARTY_LAYOUT_MULTI_FULL_PARTNER;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(PARTY_SIZE + 1, TEST_MENU_DIR_UP, FALSE, 0), 1);
}

static void PrepareFieldMon(struct Pokemon *mon, u16 hp, u32 status)
{
    u16 maxHp = 100;
    SetMonData(mon, MON_DATA_MAX_HP, &maxHp);
    SetMonData(mon, MON_DATA_HP, &hp);
    SetMonData(mon, MON_DATA_STATUS, &status);
}

static void TeachFieldMove(struct Pokemon *mon, enum FieldMove move)
{
    u8 pp = 2;
    SetMonMoveSlot(mon, FieldMove_GetMoveId(move), MOVESLOT_3);
    SetMonData(mon, MON_DATA_PP4, &pp);
}

TEST("Patina field moves charge the known slot only and reject exhausted, sleeping or fainted users")
{
    SetTestPartySize(B_TRAINER_PLAYER, 1);
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 count = 0;
    for (u32 i = 0; i < FIELD_MOVES_COUNT; i++)
    {
        enum FieldMove move = (enum FieldMove)i;
        if (!gFieldMoveInfo[move].usesPP)
            continue;
        count++;
        EXPECT(IsFieldMoveUnlocked(move));
        TeachFieldMove(mon, move);
        u8 original = GetMonData(mon, MON_DATA_PP1);
        PrepareFieldMon(mon, 0, STATUS1_NONE);
        EXPECT(!CanUseFieldMove(mon, move));
        PrepareFieldMon(mon, 50, STATUS1_SLEEP_TURN(2));
        EXPECT(!CanUseFieldMove(mon, move));
        PrepareFieldMon(mon, 50, STATUS1_FREEZE);
        EXPECT(CanUseFieldMove(mon, move));
        EXPECT(SpendFieldMovePP(mon, move));
        EXPECT_EQ(GetMonData(mon, MON_DATA_PP4), 1);
        EXPECT(SpendFieldMovePP(mon, move));
        EXPECT(!CanUseFieldMove(mon, move));
        EXPECT(!SpendFieldMovePP(mon, move));
        EXPECT_EQ(GetMonData(mon, MON_DATA_PP4), 0);
        EXPECT_EQ(GetMonData(mon, MON_DATA_PP1), original);
    }
    EXPECT_EQ(count, 28);
}

TEST("Patina field recovery heals once without donating HP and rejects full or invalid targets")
{
    SetTestPartySize(B_TRAINER_PLAYER, 3);
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    u32 count = 0;
    for (u32 i = 0; i < FIELD_MOVES_COUNT; i++)
    {
        enum FieldMove move = (enum FieldMove)i;
        if (!gFieldMoveInfo[move].recovery)
            continue;
        count++;
        u32 target = gFieldMoveInfo[move].chooseTarget ? 1 : 0;
        PrepareFieldMon(&party[0], 100, STATUS1_NONE);
        PrepareFieldMon(&party[1], 100, STATUS1_NONE);
        PrepareFieldMon(&party[2], 100, STATUS1_NONE);
        TeachFieldMove(party, move);
        EXPECT(!TryFieldRecovery(party, 0, PARTY_SIZE, move));
        EXPECT(!TryFieldRecovery(party, 0, target, move));
        EXPECT_EQ(GetMonData(party, MON_DATA_PP4), 2);
        PrepareFieldMon(&party[target], 20, STATUS1_CORRODED);
        PrepareFieldMon(&party[2], 10, STATUS1_FROSTBITE);
        EXPECT(TryFieldRecovery(party, 0, target, move));
        EXPECT_EQ(GetMonData(party, MON_DATA_PP4), 1);
        EXPECT_EQ(GetMonData(&party[2], MON_DATA_HP), 10);
        bool32 all = move == FIELD_MOVE_AROMATHERAPY || move == FIELD_MOVE_HEAL_BELL;
        EXPECT_EQ(GetMonData(&party[2], MON_DATA_STATUS), all ? STATUS1_NONE : STATUS1_FROSTBITE);
        bool32 cure = all || move == FIELD_MOVE_REFRESH || move == FIELD_MOVE_TAKE_HEART || move == FIELD_MOVE_PURIFY;
        bool32 mixed = move == FIELD_MOVE_JUNGLE_HEALING || move == FIELD_MOVE_LUNAR_BLESSING;
        u32 expected = move == FIELD_MOVE_REST ? 100 : cure ? 20 : (mixed || move == FIELD_MOVE_LIFE_DEW) ? 45 : 70;
        EXPECT_EQ(GetMonData(&party[target], MON_DATA_HP), expected);
        EXPECT_EQ(GetMonData(&party[target], MON_DATA_STATUS), move == FIELD_MOVE_REST ? STATUS1_SLEEP_TURN(3) : (mixed || cure) ? STATUS1_NONE : STATUS1_CORRODED);
        if (target != 0)
            EXPECT_EQ(GetMonData(party, MON_DATA_HP), 100);
    }
    EXPECT_EQ(count, 22);
}

TEST("Patina Wish uses caster HP, Purify requires status and Rest sleeps the user")
{
    SetTestPartySize(B_TRAINER_PLAYER, 2);
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    PrepareFieldMon(party, 20, STATUS1_NONE);
    u16 maxHp = 140;
    SetMonData(party, MON_DATA_MAX_HP, &maxHp);
    PrepareFieldMon(&party[1], 10, STATUS1_SLEEP_TURN(1));
    TeachFieldMove(party, FIELD_MOVE_WISH);
    EXPECT(TryFieldRecovery(party, 0, 1, FIELD_MOVE_WISH));
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_HP), 80);
    TeachFieldMove(party, FIELD_MOVE_PURIFY);
    EXPECT(TryFieldRecovery(party, 0, 1, FIELD_MOVE_PURIFY));
    EXPECT_EQ(GetMonData(party, MON_DATA_HP), 90);
    EXPECT(!TryFieldRecovery(party, 0, 1, FIELD_MOVE_PURIFY));
    EXPECT_EQ(GetMonData(party, MON_DATA_PP4), 1);
    PrepareFieldMon(party, 100, STATUS1_BURN);
    TeachFieldMove(party, FIELD_MOVE_REST);
    EXPECT(TryFieldRecovery(party, 0, 0, FIELD_MOVE_REST));
    EXPECT_EQ(GetMonData(party, MON_DATA_STATUS), STATUS1_SLEEP_TURN(3));
    EXPECT(!TryFieldRecovery(party, 0, 0, FIELD_MOVE_REST));
    EXPECT_EQ(GetMonData(party, MON_DATA_PP4), 1);
}

TEST("Patina field recovery cannot revive, heal eggs, or spend PP on a failed attempt")
{
    SetTestPartySize(B_TRAINER_PLAYER, 3);
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    PrepareFieldMon(party, 50, STATUS1_NONE);
    PrepareFieldMon(&party[1], 0, STATUS1_POISON);
    PrepareFieldMon(&party[2], 10, STATUS1_BURN);
    u8 egg = TRUE;
    SetMonData(&party[2], MON_DATA_IS_EGG, &egg);
    TeachFieldMove(party, FIELD_MOVE_HEAL_PULSE);
    EXPECT(!TryFieldRecovery(party, 0, 0, FIELD_MOVE_HEAL_PULSE));
    EXPECT(!TryFieldRecovery(party, 0, 1, FIELD_MOVE_HEAL_PULSE));
    EXPECT(!TryFieldRecovery(party, 0, 2, FIELD_MOVE_HEAL_PULSE));
    EXPECT_EQ(GetMonData(party, MON_DATA_PP4), 2);
    TeachFieldMove(party, FIELD_MOVE_HEAL_BELL);
    EXPECT(!TryFieldRecovery(party, 0, 0, FIELD_MOVE_HEAL_BELL));
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_STATUS), STATUS1_POISON);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_STATUS), STATUS1_BURN);
    EXPECT_EQ(GetMonData(party, MON_DATA_PP4), 2);
}
