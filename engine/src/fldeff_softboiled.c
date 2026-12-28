#include "global.h"
#include "field_move.h"
#include "pokemon.h"
#include "constants/abilities.h"
#include "constants/battle.h"

static bool32 IsFieldRecipient(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonData(mon, MON_DATA_HP) != 0;
}

static u32 FindFieldMoveSlot(struct Pokemon *mon, enum FieldMove fieldMove)
{
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == FieldMove_GetMoveId(fieldMove))
            return i;
    return MAX_MON_MOVES;
}

bool32 CanUseFieldMove(struct Pokemon *mon, enum FieldMove fieldMove)
{
    if ((u32)fieldMove >= FIELD_MOVES_COUNT || !IsFieldRecipient(mon)
        || (GetMonData(mon, MON_DATA_STATUS) & STATUS1_SLEEP))
        return FALSE;

    u32 slot = FindFieldMoveSlot(mon, fieldMove);
    return slot < MAX_MON_MOVES && GetMonData(mon, MON_DATA_PP1 + slot) != 0;
}

// Call only at the effect's commit point, after target selection or confirmation.
bool32 SpendFieldMovePP(struct Pokemon *mon, enum FieldMove fieldMove)
{
    if ((u32)fieldMove >= FIELD_MOVES_COUNT || !gFieldMoveInfo[fieldMove].usesPP)
        return FALSE;
    u32 slot = FindFieldMoveSlot(mon, fieldMove);
    if (slot == MAX_MON_MOVES)
        return FALSE;
    u8 pp = GetMonData(mon, MON_DATA_PP1 + slot);
    if (pp == 0)
        return FALSE;
    pp--;
    SetMonData(mon, MON_DATA_PP1 + slot, &pp);
    return TRUE;
}

static bool32 HasFieldAilment(struct Pokemon *mon)
{
    return IsFieldRecipient(mon) && (GetMonData(mon, MON_DATA_STATUS) & STATUS1_ANY);
}

static bool32 CureFieldParty(struct Pokemon *party, struct Pokemon *user, enum FieldMove fieldMove)
{
    bool32 used = FALSE;
    u32 clear = STATUS1_NONE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (!HasFieldAilment(&party[i]))
            continue;
        if (!used && !SpendFieldMovePP(user, fieldMove))
            return FALSE;
        used = TRUE;
        SetMonData(&party[i], MON_DATA_STATUS, &clear);
    }
    return used;
}

bool32 TryFieldRecovery(struct Pokemon *party, u32 user, u32 target, enum FieldMove fieldMove)
{
    if (user >= PARTY_SIZE || target >= PARTY_SIZE || (u32)fieldMove >= FIELD_MOVES_COUNT
        || !gFieldMoveInfo[fieldMove].recovery || !CanUseFieldMove(&party[user], fieldMove))
        return FALSE;
    if (!gFieldMoveInfo[fieldMove].chooseTarget && user != target)
        return FALSE;

    struct Pokemon *source = &party[user];
    struct Pokemon *recipient = &party[target];
    if (!IsFieldRecipient(recipient))
        return FALSE;

    struct Pokemon *heal = recipient;
    u32 status = GetMonData(recipient, MON_DATA_STATUS);
    u32 nextStatus = status;
    u32 amount = GetMonData(recipient, MON_DATA_MAX_HP) / 2;

    switch (fieldMove)
    {
    case FIELD_MOVE_HEAL_BELL:
    case FIELD_MOVE_AROMATHERAPY:
        return CureFieldParty(party, source, fieldMove);
    case FIELD_MOVE_REST:
    {
        enum Ability ability = GetMonAbility(source);
        if (ability == ABILITY_INSOMNIA || ability == ABILITY_VITAL_SPIRIT
            || ability == ABILITY_COMATOSE || ability == ABILITY_PURIFYING_SALT
            || ability == ABILITY_SWEET_VEIL
            || (ability == ABILITY_SHIELDS_DOWN
                && GetFormIdFromFormSpeciesId(GetMonData(source, MON_DATA_SPECIES)) < GetFormIdFromFormSpeciesId(SPECIES_MINIOR_CORE_RED)))
            return FALSE;
        if (!(status & STATUS1_ANY) && GetMonData(source, MON_DATA_HP) == GetMonData(source, MON_DATA_MAX_HP))
            return FALSE;
        amount = GetMonData(source, MON_DATA_MAX_HP);
        nextStatus = STATUS1_SLEEP_TURN(3);
        break;
    }
    case FIELD_MOVE_REFRESH:
    case FIELD_MOVE_TAKE_HEART:
        if (!(status & STATUS1_ANY))
            return FALSE;
        nextStatus = STATUS1_NONE;
        amount = 0;
        break;
    case FIELD_MOVE_PURIFY:
        if (user == target || !(status & STATUS1_ANY))
            return FALSE;
        nextStatus = STATUS1_NONE;
        heal = source;
        amount = GetMonData(source, MON_DATA_MAX_HP) / 2;
        break;
    case FIELD_MOVE_HEAL_PULSE:
    case FIELD_MOVE_FLORAL_HEALING:
        if (user == target)
            return FALSE;
        break;
    case FIELD_MOVE_WISH:
        amount = GetMonData(source, MON_DATA_MAX_HP) / 2;
        break;
    case FIELD_MOVE_JUNGLE_HEALING:
    case FIELD_MOVE_LUNAR_BLESSING:
        if (status & STATUS1_ANY)
            nextStatus = STATUS1_NONE;
        [[fallthrough]];
    case FIELD_MOVE_LIFE_DEW:
        amount = GetMonData(recipient, MON_DATA_MAX_HP) / 4;
        break;
    default:
        // Standard recovery, including weather moves, Milk Drink and Soft-Boiled.
        break;
    }

    u32 hp = GetMonData(heal, MON_DATA_HP);
    u32 maxHp = GetMonData(heal, MON_DATA_MAX_HP);
    u16 nextHp = min(hp + amount, maxHp);
    if ((hp == nextHp && status == nextStatus) || !SpendFieldMovePP(source, fieldMove))
        return FALSE;
    if (hp != nextHp)
        SetMonData(heal, MON_DATA_HP, &nextHp);
    if (status != nextStatus)
        SetMonData(recipient, MON_DATA_STATUS, &nextStatus);
    return TRUE;
}
