#include "global.h"
#include "test/battle.h"
#include "battle_util.h"

SINGLE_BATTLE_TEST("Patina Same Tempo averages raw Speed unless Own Tempo blocks it")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_OWN_TEMPO; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_SAME_TEMPO, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->speed, ability == ABILITY_OWN_TEMPO ? 100 : 75);
        EXPECT_EQ(opponent->speed, ability == ABILITY_OWN_TEMPO ? 50 : 75);
    }
}

SINGLE_BATTLE_TEST("Patina Liquefy applies its mixed stat changes")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_LIQUEFY, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_EVASION], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        EXPECT(!player->volatiles.minimize);
    }
}

SINGLE_BATTLE_TEST("Patina Crystallize applies defenses and Speed to the target")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_CRYSTALLIZE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("Patina Dissolve applies defensive losses and Minimize to the target")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_DISSOLVE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_EVASION], DEFAULT_STAT_STAGE + 2);
        EXPECT(opponent->volatiles.minimize);
        EXPECT(!player->volatiles.minimize);
    }
}

SINGLE_BATTLE_TEST("Patina Strip Coating removes screens only on a successful hit")
{
    bool32 useProtect;
    PARAMETRIZE { useProtect = FALSE; }
    PARAMETRIZE { useProtect = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_REFLECT); }
        TURN { MOVE(opponent, MOVE_LIGHT_SCREEN); }
        TURN {
            if (useProtect) {
                MOVE(opponent, MOVE_PROTECT);
            }
            MOVE(player, MOVE_STRIP_COATING, hit: TRUE, criticalHit: FALSE);
        }
    } THEN {
        EXPECT_EQ(!!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_REFLECT), useProtect);
        EXPECT_EQ(!!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_LIGHTSCREEN), useProtect);
    }
}

SINGLE_BATTLE_TEST("Patina Shatter removes positive Defense stages after damage")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_IRON_DEFENSE); }
        TURN { MOVE(player, MOVE_SHATTER, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Shatter preserves negative Defense stages")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCREECH, hit: TRUE); }
        TURN { MOVE(player, MOVE_SHATTER, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("Patina Secret Ward costs half maximum HP and raises defenses")
{
    u32 hp;
    PARAMETRIZE { hp = 200; }
    PARAMETRIZE { hp = 100; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(200); HP(hp); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SECRET_WARD, target: player, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->hp, 100);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + (hp == 200 ? 3 : 0));
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + (hp == 200 ? 3 : 0));
    }
}

SINGLE_BATTLE_TEST("Patina Leach applies target ability independently of user boost")
{
    enum Ability ability;
    s32 targetDelta, userDelta;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; targetDelta = -1; userDelta = 1; }
    PARAMETRIZE { ability = ABILITY_SIMPLE; targetDelta = -2; userDelta = 1; }
    PARAMETRIZE { ability = ABILITY_CONTRARY; targetDelta = 1; userDelta = 1; }
    PARAMETRIZE { ability = ABILITY_CLEAR_BODY; targetDelta = 0; userDelta = 0; }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; targetDelta = 0; userDelta = 0; }
    PARAMETRIZE { ability = ABILITY_MIRROR_ARMOR; targetDelta = 0; userDelta = -1; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Attack(150); Defense(60); SpAttack(60); SpDefense(60); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEACH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + targetDelta);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + userDelta);
    }
}

SINGLE_BATTLE_TEST("Patina Leach respects Clear Amulet and triggers White Herb")
{
    enum Item item;
    s32 boost;
    PARAMETRIZE { item = ITEM_CLEAR_AMULET; boost = 0; }
    PARAMETRIZE { item = ITEM_WHITE_HERB; boost = 1; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Item(item); Attack(150); Defense(60); SpAttack(60); SpDefense(60); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEACH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + boost);
        EXPECT_EQ(opponent->item, item == ITEM_WHITE_HERB ? ITEM_NONE : ITEM_CLEAR_AMULET);
    }
}

SINGLE_BATTLE_TEST("Patina Leach triggers Defiant and Competitive")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_DEFIANT; }
    PARAMETRIZE { ability = ABILITY_COMPETITIVE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Attack(60); Defense(150); SpAttack(60); SpDefense(60); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEACH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponent->statStages[ability == ABILITY_DEFIANT ? STAT_ATK : STAT_SPATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Patina Leach cannot increase user stats in Corrosive Terrain")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Attack(150); Defense(60); SpAttack(60); SpDefense(60); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_CORROSIVE_TERRAIN); }
        TURN { MOVE(player, MOVE_LEACH, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Redshift transfers stages additively and resets user")
{
    enum Ability ability;
    s32 atk, def;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; atk = 2; def = -1; }
    PARAMETRIZE { ability = ABILITY_CONTRARY; atk = -2; def = 1; }
    PARAMETRIZE { ability = ABILITY_SIMPLE; atk = 4; def = -2; }
    PARAMETRIZE { ability = ABILITY_CLEAR_BODY; atk = 2; def = 0; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_TAIL_WHIP, hit: TRUE); }
        TURN { MOVE(player, MOVE_REDSHIFT, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + atk);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + def);
    }
}

SINGLE_BATTLE_TEST("Patina Redshift cleanses even when Corrosive Terrain blocks every transferred boost")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); }
        TURN { MOVE(opponent, MOVE_CORROSIVE_TERRAIN); }
        TURN { MOVE(player, MOVE_REDSHIFT, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Patina Appraisal marks the target and consumes the mark on damage")
{
    bool32 attack;
    PARAMETRIZE { attack = FALSE; }
    PARAMETRIZE { attack = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_APPRAISAL, hit: TRUE); }
        TURN { if (attack) MOVE(player, MOVE_TACKLE, hit: TRUE); else MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(!!opponent->volatiles.appraised, !attack);
    }
}

SINGLE_BATTLE_TEST("Patina Harmonize grants the next turn bonus unless Own Tempo blocks")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_OWN_TEMPO; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_HARMONIZE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->types[0] == TYPE_SOUND, ability != ABILITY_OWN_TEMPO);
        EXPECT_EQ((u32)player->volatiles.harmonizeTimer, ability == ABILITY_OWN_TEMPO ? 0 : 1);
    }
}

SINGLE_BATTLE_TEST("Patina Resonate and Deharmonize replace each other")
{
    bool32 dampen;
    PARAMETRIZE { dampen = TRUE; }
    PARAMETRIZE { dampen = FALSE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { if (dampen) MOVE(player, MOVE_RESONATE); else MOVE(player, MOVE_DEHARMONIZE); }
        TURN { if (dampen) MOVE(player, MOVE_DEHARMONIZE); else MOVE(player, MOVE_RESONATE); }
    } THEN {
        EXPECT_EQ(gFieldTimers.resonateTimer, dampen ? 0 : 2);
        EXPECT_EQ(gFieldTimers.deharmonizeTimer, dampen ? 4 : 0);
    }
}

SINGLE_BATTLE_TEST("Patina Feedback remembers Sound use from the previous turn")
{
    bool32 sound;
    PARAMETRIZE { sound = FALSE; }
    PARAMETRIZE { sound = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { if (sound) MOVE(opponent, MOVE_HYPER_VOICE, hit: TRUE); else MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(!!opponent->volatiles.usedSoundLastTurn, sound);
        EXPECT(!opponent->volatiles.usedSoundThisTurn);
    }
}

SINGLE_BATTLE_TEST("Patina Jinx cannot damage after the first turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_JINX, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->hp, 500);
    }
}

SINGLE_BATTLE_TEST("Patina Sheer Force boosts Jinx and suppresses its flinch", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_SHEER_FORCE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_JINX, hit: TRUE, criticalHit: FALSE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
        if (ability == ABILITY_SHEER_FORCE)
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        else
            MESSAGE("The opposing Wobbuffet flinched and couldn't move!");
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_GT(results[0].damage, 0);
    }
}

DOUBLE_BATTLE_TEST("Patina Secret Ward charges the user rather than the ally")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Speed(80); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(40); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SECRET_WARD, target: playerRight, hit: TRUE); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, 100);
        EXPECT_EQ(playerRight->hp, 200);
        EXPECT_EQ(playerRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 3);
        EXPECT_EQ(playerRight->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("Patina Tar Pit traps at the shared binding-move timing only on a hit")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_TAR_PIT, MOVE_EFFECT_WRAP));
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN {
            if (protect)
                MOVE(opponent, MOVE_PROTECT);
            MOVE(player, MOVE_TAR_PIT, hit: TRUE, criticalHit: FALSE);
        }
    } THEN {
        EXPECT_EQ(!!opponent->volatiles.wrapped, !protect);
        if (!protect)
            EXPECT_EQ((enum Move)opponent->volatiles.wrappedMove, MOVE_TAR_PIT);
    }
}


SINGLE_BATTLE_TEST("Patina Acid status moves apply their declared nonvolatile effect")
{
    enum Move move;
    u32 status;
    bool32 protect;
    PARAMETRIZE { move = MOVE_CAUSTIC_COATING; status = STATUS1_BURN; protect = FALSE; }
    PARAMETRIZE { move = MOVE_CAUSTIC_COATING; status = STATUS1_BURN; protect = TRUE; }
    PARAMETRIZE { move = MOVE_CHEMICAL_CONTAMINATION; status = STATUS1_TOXIC_POISON; protect = FALSE; }
    PARAMETRIZE { move = MOVE_CHEMICAL_CONTAMINATION; status = STATUS1_TOXIC_POISON; protect = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); MaxHP(500); HP(500); }
    } WHEN {
        TURN {
            if (protect)
                MOVE(opponent, MOVE_PROTECT);
            MOVE(player, move, hit: TRUE);
        }
    } THEN {
        EXPECT_EQ(!!(opponent->status1 & status), !protect);
    }
}

DOUBLE_BATTLE_TEST("Patina Shatter clears the actual right-hand target's positive Defense")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(90); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(40); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_IRON_DEFENSE); MOVE(opponentRight, MOVE_IRON_DEFENSE); }
        TURN { MOVE(playerLeft, MOVE_SHATTER, target: opponentRight, hit: TRUE, criticalHit: FALSE); }
    } THEN {
        EXPECT_EQ(opponentLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(opponentRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Patina Strip Coating removes screens when only the right-hand target is hit")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(90); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(40); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_REFLECT); MOVE(opponentRight, MOVE_LIGHT_SCREEN); }
        TURN {
            if (protect)
                MOVE(opponentRight, MOVE_PROTECT);
            MOVE(playerLeft, MOVE_STRIP_COATING, target: opponentRight, hit: TRUE, criticalHit: FALSE);
        }
    } THEN {
        EXPECT_EQ(!!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_REFLECT), protect);
        EXPECT_EQ(!!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_LIGHTSCREEN), protect);
    }
}

DOUBLE_BATTLE_TEST("Patina Appraisal is consumed separately for each damaged spread target")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(90); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(500); HP(500); Speed(40); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_APPRAISAL, target: opponentLeft, hit: TRUE);
            MOVE(playerRight, MOVE_APPRAISAL, target: opponentRight, hit: TRUE);
        }
        TURN {
            if (protect)
                MOVE(opponentRight, MOVE_PROTECT);
            MOVE(playerLeft, MOVE_ROCK_SLIDE, hit: TRUE);
        }
    } THEN {
        EXPECT(!opponentLeft->volatiles.appraised);
        EXPECT_EQ(!!opponentRight->volatiles.appraised, protect);
    }
}

SINGLE_BATTLE_TEST("Patina Osmotic Strike and Caustic Squall target Special Defense", s16 damage)
{
    enum Move move;
    u32 def, spDef;
    PARAMETRIZE { move = MOVE_OSMOTIC_STRIKE; def = 70; spDef = 240; }
    PARAMETRIZE { move = MOVE_OSMOTIC_STRIKE; def = 240; spDef = 70; }
    PARAMETRIZE { move = MOVE_CAUSTIC_SQUALL; def = 70; spDef = 240; }
    PARAMETRIZE { move = MOVE_CAUSTIC_SQUALL; def = 240; spDef = 70; }
    GIVEN {
        ASSUME(GetMoveEffect(move) == EFFECT_OSMOTIC_STRIKE);
        ASSUME(GetMoveCategory(move) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Attack(120); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Defense(def); SpDefense(spDef); MaxHP(500); HP(500); Speed(50); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_GT(results[3].damage, results[2].damage);
    }
}


SINGLE_BATTLE_TEST("Patina Leach and Strip Coating allow Eject items to cancel the replaced battler's action")
{
    enum Move move;
    enum Item item;
    PARAMETRIZE { move = MOVE_LEACH; item = ITEM_EJECT_PACK; }
    PARAMETRIZE { move = MOVE_STRIP_COATING; item = ITEM_EJECT_BUTTON; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Item(item); Attack(150); Defense(60); SpAttack(60); SpDefense(60); Speed(50); MaxHP(500); HP(500); }
        OPPONENT(SPECIES_WYNAUT) { Ability(ABILITY_TELEPATHY); Speed(40); }
    } WHEN {
        TURN { MOVE(player, move, hit: TRUE); MOVE(opponent, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ITEM_POPUP(opponent, item);
        MESSAGE("2 sent out Wynaut!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_WYNAUT);
        if (move == MOVE_LEACH)
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}
