#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Patina regional and custom Mega forms revert at battle end")
{
    enum Species species;
    enum Item item;
    PARAMETRIZE { species = SPECIES_BEEDRILL; item = ITEM_BEEDRILLITE; }
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; item = ITEM_BEEDRILLITE; }
    PARAMETRIZE { species = SPECIES_FAMILIEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_CHAMPEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ZEPHYREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_NOXEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LOAMEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LITHEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_PAPILEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_SPECTREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_FERREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_DRAKEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ERODEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ZIRCEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_JINXIEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LUNEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_EXPLOUDEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_VAPOREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_JOLTEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_FLAREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ESPEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_UMBREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LEAFEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_GLACEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_SYLVEON; item = ITEM_EEVEEITE; }
    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), species);
    }
}

SINGLE_BATTLE_TEST("Patina regional and custom Mega forms revert on fainting")
{
    enum Species species;
    enum Item item;
    PARAMETRIZE { species = SPECIES_BEEDRILL_PATINA; item = ITEM_BEEDRILLITE; }
    PARAMETRIZE { species = SPECIES_FAMILIEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_CHAMPEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ZEPHYREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_NOXEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LOAMEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LITHEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_PAPILEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_SPECTREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_FERREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_DRAKEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ERODEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ZIRCEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_JINXIEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LUNEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_EXPLOUDEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_VAPOREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_JOLTEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_FLAREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_ESPEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_UMBREON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_LEAFEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_GLACEON; item = ITEM_EEVEEITE; }
    PARAMETRIZE { species = SPECIES_SYLVEON; item = ITEM_EEVEEITE; }
    GIVEN {
        WITH_CONFIG(B_FAINTING_KEEPS_FORM, GEN_9);
        PLAYER(species) { HP(1); Item(item); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(75); }
        OPPONENT(SPECIES_MAGIKARP) { Speed(50); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA, hit: TRUE);
            MOVE(opponent, MOVE_AERIAL_ACE, hit: TRUE);
            SEND_OUT(player, 1);
        }
        TURN { USE_ITEM(player, ITEM_REVIVE, 0); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(player->species, species);
    }
}

SINGLE_BATTLE_TEST("Patina Eeveeite grants the correct Mega species, type and ability")
{
    enum Species species, mega;
    enum Type type;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_FAMILIEON; mega = SPECIES_FAMILIEON_MEGA; type = TYPE_NORMAL; ability = ABILITY_FAMILIAL_BOND; }
    PARAMETRIZE { species = SPECIES_CHAMPEON; mega = SPECIES_CHAMPEON_MEGA; type = TYPE_FIGHTING; ability = ABILITY_TECHNICIAN; }
    PARAMETRIZE { species = SPECIES_ZEPHYREON; mega = SPECIES_ZEPHYREON_MEGA; type = TYPE_FLYING; ability = ABILITY_INSISTENT; }
    PARAMETRIZE { species = SPECIES_NOXEON; mega = SPECIES_NOXEON_MEGA; type = TYPE_POISON; ability = ABILITY_TOXIC_DEBRIS; }
    PARAMETRIZE { species = SPECIES_LOAMEON; mega = SPECIES_LOAMEON_MEGA; type = TYPE_GROUND; ability = ABILITY_SAND_FORCE; }
    PARAMETRIZE { species = SPECIES_LITHEON; mega = SPECIES_LITHEON_MEGA; type = TYPE_ROCK; ability = ABILITY_ROCK_HEAD; }
    PARAMETRIZE { species = SPECIES_PAPILEON; mega = SPECIES_PAPILEON_MEGA; type = TYPE_BUG; ability = ABILITY_TINTED_LENS; }
    PARAMETRIZE { species = SPECIES_SPECTREON; mega = SPECIES_SPECTREON_MEGA; type = TYPE_GHOST; ability = ABILITY_MUMMY; }
    PARAMETRIZE { species = SPECIES_FERREON; mega = SPECIES_FERREON_MEGA; type = TYPE_STEEL; ability = ABILITY_PRISM_ARMOR; }
    PARAMETRIZE { species = SPECIES_DRAKEON; mega = SPECIES_DRAKEON_MEGA; type = TYPE_DRAGON; ability = ABILITY_TECHNICIAN; }
    PARAMETRIZE { species = SPECIES_ERODEON; mega = SPECIES_ERODEON_MEGA; type = TYPE_ACID; ability = ABILITY_TOX_AIR; }
    PARAMETRIZE { species = SPECIES_ZIRCEON; mega = SPECIES_ZIRCEON_MEGA; type = TYPE_CRYSTAL; ability = ABILITY_SPELL_PRISM; }
    PARAMETRIZE { species = SPECIES_JINXIEON; mega = SPECIES_JINXIEON_MEGA; type = TYPE_MAGIC; ability = ABILITY_ENCHANTED_SURGE; }
    PARAMETRIZE { species = SPECIES_LUNEON; mega = SPECIES_LUNEON_MEGA; type = TYPE_COSMIC; ability = ABILITY_AUSPEX; }
    PARAMETRIZE { species = SPECIES_EXPLOUDEON; mega = SPECIES_EXPLOUDEON_MEGA; type = TYPE_SOUND; ability = ABILITY_AMPLIFIER; }
    PARAMETRIZE { species = SPECIES_VAPOREON; mega = SPECIES_VAPOREON_MEGA; type = TYPE_WATER; ability = ABILITY_LIGHTNING_ROD; }
    PARAMETRIZE { species = SPECIES_JOLTEON; mega = SPECIES_JOLTEON_MEGA; type = TYPE_ELECTRIC; ability = ABILITY_HUGE_POWER; }
    PARAMETRIZE { species = SPECIES_FLAREON; mega = SPECIES_FLAREON_MEGA; type = TYPE_FIRE; ability = ABILITY_SHEER_FORCE; }
    PARAMETRIZE { species = SPECIES_ESPEON; mega = SPECIES_ESPEON_MEGA; type = TYPE_PSYCHIC; ability = ABILITY_PSYCHIC_SURGE; }
    PARAMETRIZE { species = SPECIES_UMBREON; mega = SPECIES_UMBREON_MEGA; type = TYPE_DARK; ability = ABILITY_FUR_COAT; }
    PARAMETRIZE { species = SPECIES_LEAFEON; mega = SPECIES_LEAFEON_MEGA; type = TYPE_GRASS; ability = ABILITY_THICK_BARK; }
    PARAMETRIZE { species = SPECIES_GLACEON; mega = SPECIES_GLACEON_MEGA; type = TYPE_ICE; ability = ABILITY_SNOW_WARNING; }
    PARAMETRIZE { species = SPECIES_SYLVEON; mega = SPECIES_SYLVEON_MEGA; type = TYPE_FAIRY; ability = ABILITY_DAZZLING; }
    GIVEN {
        PLAYER(species) { Item(ITEM_EEVEEITE); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, mega);
        EXPECT_EQ(player->types[0], type);
        EXPECT_EQ(player->ability, ability);
    }
}
