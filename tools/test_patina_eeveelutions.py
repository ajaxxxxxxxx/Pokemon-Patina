"""Check permanent Patina Eeveelution learnsets and ability slots."""
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1] / 'engine'
data = root / 'src/data/pokemon'
level = (data / 'level_up_learnsets/patina.h').read_text()
pool = json.loads((data / 'patina_learnables.json').read_text())
excluded = json.loads((data / 'patina_teachable_exclusions.json').read_text())
capacity = int(re.search(r'#define MAX_RELEARNER_MOVES\s+(\d+)', (root / 'include/constants/move_relearner.h').read_text())[1])
species = (data / 'species_info/patina_families.h').read_text()

# Eevee's normal and hidden slots should each have a distinct outcome.
gen1 = (data / 'species_info/gen_1_families.h').read_text()
ability_slots = {
    'VAPOREON': ('WATER_ABSORB', 'GOOEY', 'HYDRATION'),
    'JOLTEON': ('VOLT_ABSORB', 'MOTOR_DRIVE', 'QUICK_FEET'),
    'FLAREON': ('FLASH_FIRE', 'FLAME_BODY', 'GUTS'),
    'ESPEON': ('SYNCHRONIZE', 'MAGIC_GUARD', 'MAGIC_BOUNCE'),
    'UMBREON': ('SYNCHRONIZE', 'ANGER_POINT', 'INNER_FOCUS'),
    'LEAFEON': ('LEAF_GUARD', 'HYPER_CUTTER', 'CHLOROPHYLL'),
    'GLACEON': ('SNOW_CLOAK', 'SNOW_WARNING', 'ICE_BODY'),
    'SYLVEON': ('CUTE_CHARM', 'SYNCHRONIZE', 'PIXILATE'),
    'FAMILIEON': ('ADAPTABILITY', 'TINTED_LENS', 'PROTEAN'),
    'CHAMPEON': ('GUTS', 'RIVALRY', 'INNER_FOCUS'),
    'ZEPHYREON': ('KEEN_EYE', 'CLOUD_NINE', 'GALE_WINGS'),
    'NOXEON': ('CORROSION', 'STENCH', 'STICKY_HOLD'),
    'LOAMEON': ('SAND_STREAM', 'SAND_VEIL', 'STAMINA'),
    'LITHEON': ('WEAK_ARMOR', 'SAND_RUSH', 'SKILL_LINK'),
    'PAPILEON': ('EFFECT_SPORE', 'COMPOUND_EYES', 'SHIELD_DUST'),
    'SPECTREON': ('CURSED_BODY', 'CLEAR_BODY', 'INFILTRATOR'),
    'FERREON': ('CLEAR_BODY', 'ANALYTIC', 'HEATPROOF'),
    'DRAKEON': ('SHED_SKIN', 'INTIMIDATE', 'MARVEL_SCALE'),
    'ERODEON': ('CAUSTIC_BODY', 'GOOEY', 'ACIDIFY'),
    'ZIRCEON': ('STURDY', 'MIRROR_ARMOR', 'STARFALL'),
    'JINXIEON': ('PRANKSTER', 'MAGICIAN', 'MAGIC_GUARD'),
    'LUNEON': ('FRIEND_GUARD', 'REGENERATOR', 'SYNCHRONIZE'),
    'EXPLOUDEON': ('AFTERMATH', 'SHEER_FORCE', 'RECKLESS'),
    'GLACEON_MEGA': ('SNOW_CLOAK', 'SNOW_CLOAK', 'SNOW_CLOAK'),
}
for key, expected in ability_slots.items():
    marker = '[SPECIES_' + key + '] ='
    source = gen1 if marker in gen1 else species
    block = source.split(marker, 1)[1].split('\n    },', 1)[0]
    field = re.search(r'\.abilities\s*=\s*\{([^}]+)\}', block)
    assert field, key
    actual = tuple(re.findall(r'ABILITY_(\w+)', field[1]))
    assert actual == expected, (key, actual, expected)
    if not key.endswith('_MEGA'):
        assert len(set(actual)) == 3 and 'NONE' not in actual, key

generator = (root / 'tools/learnset_helpers/make_teachables.py').read_text()
inherit = re.search(r'for species in (\[.*?\]):\s+all_learnables\[species\] = sorted\(set\(all_learnables\["EEVEE"\]\)', generator)
assert inherit
names = 'Familieon Champeon Zephyreon Noxeon Loameon Litheon Papileon Spectreon Ferreon Drakeon Erodeon Zirceon Jinxieon Luneon Exploudeon'.split()
levels = {}
for name in names:
    key = name.upper()
    assert key in json.loads(inherit[1]) and key in pool, name
    base = species.split('[SPECIES_' + key + '] =', 1)[1].split('\n    },', 1)[0]
    mega = species.split('[SPECIES_' + key + '_MEGA] =', 1)[1].split('\n    },', 1)[0]
    assert 'sEeveeEggMoveLearnset' in base, name
    for form in (base, mega):
        for suffix in ('LevelUpLearnset', 'TeachableLearnset'):
            assert 's' + name + suffix in form, name
    block = level.split('s' + name + 'LevelUpLearnset[] = {')[1].split('};')[0]
    entries = re.findall(r'\{\s*(MOVE_\w+),\s*(\d+)', block)
    assert 0 < len(entries) < capacity - 1, name
    assert list(map(int, (v for _, v in entries))) == sorted(int(v) for _, v in entries), name
    levels[key] = {m for m, _ in entries}
    assert 'MOVE_LAST_RESORT' in levels[key], name

spells = {b.split(']')[0] for b in (root / 'src/data/moves_info.h').read_text().split('\n    [')[1:] if '.spellMove = TRUE' in b}
# Match IsZMove's enum range, including signature Z-Moves and aliases.
move_ids = (root / 'include/constants/moves.h').read_text()
z_block = move_ids.split('FIRST_Z_MOVE =', 1)[1].split('LAST_Z_MOVE =', 1)[0]
z_moves = set(re.findall(r'^\s*(MOVE_\w+)\b', z_block, re.MULTILINE))
assert 'MOVE_SURPRISE' in z_moves & spells, 'Surprise! must remain a Spell Z-Move'

# Add future non-Z signature Spells here only if unavailable to both species.
exclusive_spells = set()
assert exclusive_spells <= spells, exclusive_spells - spells
required_spells = spells - z_moves - exclusive_spells
assert 'MOVE_CURSE' in required_spells
for key in ('JINXIEON', 'ZIRCEON'):
    assert required_spells <= levels[key], (key, required_spells - levels[key])
    forbidden = (z_moves | exclusive_spells) & (levels[key] | set(pool[key]))
    assert not forbidden, (key, forbidden)

required = set('MOVE_HYPERSONIC MOVE_FINAL_GAMBIT MOVE_SELF_DESTRUCT MOVE_EXPLOSION MOVE_HEALING_WISH MOVE_MEMENTO MOVE_PARTING_SHOT MOVE_POWER_CHORD MOVE_HYPER_VOICE MOVE_PERISH_SONG'.split())
banned = set('MOVE_BOOMBURST MOVE_BELLY_DRUM MOVE_FEINT MOVE_FEINT_ATTACK MOVE_FAKE_OUT MOVE_SUCKER_PUNCH MOVE_FEEDBACK MOVE_TORCH_SONG'.split())
assert required <= levels['EXPLOUDEON']
assert not banned.intersection(levels['EXPLOUDEON'])
assert not banned.intersection(pool['EXPLOUDEON'])
assert banned <= set(excluded['EXPLOUDEON'])
assert {'MOVE_MOONLIGHT', 'MOVE_COSMIC_RAY', 'MOVE_METEOR_SHOWER'} <= levels['LUNEON']

print('Patina Eeveelution learnsets and ability slots passed.')
