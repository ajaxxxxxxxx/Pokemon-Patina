#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_util.h"
#include "battle_main.h"
#include "battle_ai_switch.h"
#include "constants/hold_effects.h"

SINGLE_BATTLE_TEST("Patina Familial Bond breaks Focus Sash and applies contact effects twice")
{
    GIVEN {
        PLAYER(SPECIES_FAMILIEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_DRUDDIGON) { Ability(ABILITY_ROUGH_SKIN); Item(ITEM_FOCUS_SASH); MaxHP(2); HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, gimmick: GIMMICK_MEGA); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        HP_BAR(player);
        HP_BAR(opponent, hp: 0);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Patina Familial Bond repeats Power-Up Punch boosts and respects suppression")
{
    bool32 suppress;
    PARAMETRIZE { suppress = TRUE; }
    PARAMETRIZE { suppress = FALSE; }
    GIVEN {
        PLAYER(SPECIES_FAMILIEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP) { MaxHP(900); HP(900); Defense(300); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, suppress ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_POWER_UP_PUNCH); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (suppress ? 1 : 2));
    }
}

SINGLE_BATTLE_TEST("Patina Familial Bond leaves a fixed two-hit move at two hits")
{
    GIVEN {
        PLAYER(SPECIES_FAMILIEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP) { MaxHP(900); HP(900); Defense(300); }
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK, gimmick: GIMMICK_MEGA); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Patina Thick Bark halves Ice Bug Acid and Poison but leaves Fire damage alone", s16 damage)
{
    enum Move move;
    bool32 suppress;
    PARAMETRIZE { move = MOVE_ICE_BEAM; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; suppress = FALSE; }
    PARAMETRIZE { move = MOVE_BUG_BUZZ; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_BUG_BUZZ; suppress = FALSE; }
    PARAMETRIZE { move = MOVE_ACID; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_ACID; suppress = FALSE; }
    PARAMETRIZE { move = MOVE_SLUDGE_BOMB; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_SLUDGE_BOMB; suppress = FALSE; }
    PARAMETRIZE { move = MOVE_FLAMETHROWER; suppress = TRUE; }
    PARAMETRIZE { move = MOVE_FLAMETHROWER; suppress = FALSE; }
    GIVEN {
        PLAYER(SPECIES_LEAFEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP) { SpAttack(60); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, suppress ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(opponent, move, hit: TRUE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(0.5), results[3].damage);
        EXPECT_MUL_EQ(results[4].damage, Q_4_12(0.5), results[5].damage);
        EXPECT_MUL_EQ(results[6].damage, Q_4_12(0.5), results[7].damage);
        EXPECT_EQ(results[8].damage, results[9].damage);
    }
}

SINGLE_BATTLE_TEST("Patina Thick Bark cures a preexisting burn and blocks a fresh one")
{
    GIVEN {
        PLAYER(SPECIES_LEAFEON) { Item(ITEM_EEVEEITE); Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
        TURN { MOVE(opponent, MOVE_WILL_O_WISP, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_BURN, 0);
    }
}

SINGLE_BATTLE_TEST("Patina Thick Bark cures and prevents both Frozen and Frostbite")
{
    u32 status;
    enum MoveEffect effect;
    PARAMETRIZE { status = STATUS1_FREEZE; effect = MOVE_EFFECT_FREEZE; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; effect = MOVE_EFFECT_FROSTBITE; }
    GIVEN {
        PLAYER(SPECIES_LEAFEON) { Item(ITEM_EEVEEITE); Status1(status); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_THICK_BARK);
        EXPECT_EQ(player->status1 & STATUS1_ICY_ANY, 0);
        EXPECT(CanSetNonVolatileStatus(B_BATTLER_1, B_BATTLER_0, ABILITY_NONE, ABILITY_NONE, effect, CHECK_TRIGGER));
        EXPECT(!CanSetNonVolatileStatus(B_BATTLER_1, B_BATTLER_0, ABILITY_NONE, player->ability, effect, CHECK_TRIGGER));
    }
}

SINGLE_BATTLE_TEST("Patina Acidify converts Tackle with STAB and the modern ate bonus", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_CAUSTIC_BODY; }
    PARAMETRIZE { ability = ABILITY_ACIDIFY; }
    GIVEN {
        WITH_CONFIG(B_ATE_MULTIPLIER, GEN_7);
        PLAYER(SPECIES_ERODEON) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.8), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Patina Acidify leaves Hidden Power and rain Weather Ball unchanged")
{
    GIVEN {
        PLAYER(SPECIES_ERODEON) { Ability(ABILITY_ACIDIFY); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_DANCE); }
    } THEN {
        EXPECT_EQ(GetDynamicMoveType(NULL, MOVE_TACKLE, B_BATTLER_0, ABILITY_ACIDIFY, HOLD_EFFECT_NONE, MON_IN_BATTLE), TYPE_ACID);
        EXPECT_EQ(GetDynamicMoveType(NULL, MOVE_WEATHER_BALL, B_BATTLER_0, ABILITY_ACIDIFY, HOLD_EFFECT_NONE, MON_IN_BATTLE), TYPE_WATER);
        EXPECT_EQ(GetDynamicMoveType(NULL, MOVE_HIDDEN_POWER, B_BATTLER_0, ABILITY_ACIDIFY, HOLD_EFFECT_NONE, MON_IN_BATTLE),
                  GetDynamicMoveType(NULL, MOVE_HIDDEN_POWER, B_BATTLER_0, ABILITY_NONE, HOLD_EFFECT_NONE, MON_IN_BATTLE));
    }
}

SINGLE_BATTLE_TEST("Patina Auspex respects grounded Corrosive Terrain and Neutralizing Gas")
{
    bool32 gas;
    PARAMETRIZE { gas = TRUE; }
    PARAMETRIZE { gas = FALSE; }
    GIVEN {
        PLAYER(SPECIES_LUNEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_WEEZING) { Ability(gas ? ABILITY_NEUTRALIZING_GAS : ABILITY_LEVITATE); Attack(200); SpAttack(100); }
    } WHEN {
        TURN { MOVE(opponent, gas ? MOVE_CELEBRATE : MOVE_CORROSIVE_TERRAIN); }
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_LUNEON_MEGA);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina capped Auspex does not redirect its boost to the weaker category")
{
    GIVEN {
        PLAYER(SPECIES_LUNEON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP) { Attack(200); SpAttack(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_IRON_DEFENSE); }
        TURN { MOVE(player, MOVE_IRON_DEFENSE); }
        TURN { MOVE(player, MOVE_IRON_DEFENSE); }
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], MAX_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Mega field abilities establish terrain or preserve entry weather")
{
    enum Species species;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_ZIRCEON; ability = ABILITY_STARFALL; }
    PARAMETRIZE { species = SPECIES_LOAMEON; ability = ABILITY_SAND_STREAM; }
    PARAMETRIZE { species = SPECIES_JINXIEON; ability = ABILITY_PRANKSTER; }
    PARAMETRIZE { species = SPECIES_ERODEON; ability = ABILITY_ACIDIFY; }
    GIVEN {
        PLAYER(species) { Ability(ability); Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        if (species == SPECIES_JINXIEON)
            EXPECT(gFieldTimers.terrain == B_TERRAIN_ENCHANTED);
        if (species == SPECIES_LOAMEON)
            EXPECT(gBattleWeather & B_WEATHER_SANDSTORM);
        if (species == SPECIES_ZIRCEON)
            EXPECT(gBattleWeather & B_WEATHER_METEOR_SHOWER);
        if (species == SPECIES_ERODEON)
            EXPECT(gBattleWeather & B_WEATHER_ACID_RAIN);
    }
}

SINGLE_BATTLE_TEST("Patina Mega Zephyreon immediately blocks opposing Rain Dance")
{
    GIVEN {
        PLAYER(SPECIES_ZEPHYREON) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_RAIN_DANCE); }
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_INSISTENT);
        EXPECT_EQ(gBattleWeather & B_WEATHER_RAIN, 0);
    }
}

AI_SINGLE_BATTLE_TEST("Patina Auspex switch simulation selects the defense facing the stronger offense")
{
    u16 atk;
    PARAMETRIZE { atk = 150; }
    PARAMETRIZE { atk = 50; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_MAGIKARP) { Attack(atk); SpAttack(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_LUNEON) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        enum Ability saved = gAiLogicData->abilities[B_BATTLER_1];
        gAiLogicData->abilities[B_BATTLER_1] = ABILITY_AUSPEX;
        TestPatinaSwitchStages(B_BATTLER_1, B_BATTLER_0);
        gAiLogicData->abilities[B_BATTLER_1] = saved;
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (atk > 100));
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + (atk < 100));
    }
}

AI_SINGLE_BATTLE_TEST("Patina Amplifier AI applies one boost and weather penalties only to Sound typing")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_PERCUSSION; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; }
    PARAMETRIZE { move = MOVE_EAR_SPLITTER; }
    PARAMETRIZE { move = MOVE_TACKLE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_EXPLOUDEON) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        struct AiCalcValues calc = { .move = move, .weather = B_WEATHER_NONE };
        enum Ability saved = gAiLogicData->abilities[B_BATTLER_1];
        gAiLogicData->abilities[B_BATTLER_1] = ABILITY_NONE;
        s32 plain = AI_CalcDamage(&calc, B_BATTLER_1, B_BATTLER_0).median;
        gAiLogicData->abilities[B_BATTLER_1] = ABILITY_AMPLIFIER;
        s32 boosted = AI_CalcDamage(&calc, B_BATTLER_1, B_BATTLER_0).median;
        calc.weather = B_WEATHER_RAIN;
        s32 wet = AI_CalcDamage(&calc, B_BATTLER_1, B_BATTLER_0).median;
        gAiLogicData->abilities[B_BATTLER_1] = saved;
        EXPECT_GT(plain, 0);
        if (move == MOVE_TACKLE)
            EXPECT_EQ(plain, boosted);
        else
            EXPECT_LE(abs((s32)Q_4_12_TO_INT(plain * Q_4_12(1.3)) - boosted), 10);
        if (GetMoveType(move) == TYPE_SOUND)
            EXPECT_LE(abs((s32)Q_4_12_TO_INT(boosted * Q_4_12(0.9)) - wet), 10);
        else
            EXPECT_EQ(boosted, wet);
    }
}

SINGLE_BATTLE_TEST("Patina Electrify removes Amplifier eligibility from unflagged Percussion", s16 damage)
{
    bool32 suppress;
    PARAMETRIZE { suppress = FALSE; }
    PARAMETRIZE { suppress = TRUE; }
    GIVEN {
        PLAYER(SPECIES_EXPLOUDEON) { Speed(100); Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP) { Speed(500); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, suppress ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_ELECTRIFY); MOVE(player, MOVE_PERCUSSION); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

AI_DOUBLE_BATTLE_TEST("Patina Auspex switch prediction sums both foes but boosts once")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_MAGIKARP) { Attack(150); SpAttack(100); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_MAGIKARP) { Attack(50); SpAttack(200); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_LUNEON) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MAGIKARP) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE); }
    } THEN {
        enum Ability saved = gAiLogicData->abilities[B_BATTLER_1];
        gAiLogicData->abilities[B_BATTLER_1] = ABILITY_AUSPEX;
        TestPatinaSwitchStages(B_BATTLER_1, B_BATTLER_0);
        TestPatinaSwitchStages(B_BATTLER_1, B_BATTLER_2);
        gAiLogicData->abilities[B_BATTLER_1] = saved;
        EXPECT_EQ(opponentLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponentLeft->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
    }
}
