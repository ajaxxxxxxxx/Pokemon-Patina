"""Run with python3 from the repo. Exercise lab branches with scripted menu replies."""
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1] / 'engine'
data = root / 'src/data/pokemon'
lab = root / 'data/maps/PatinaLabDemo'
level = (data / 'level_up_learnsets/patina.h').read_text()
pool = json.loads((data / 'patina_learnables.json').read_text())
excluded = json.loads((data / 'patina_teachable_exclusions.json').read_text())
capacity = int(re.search(r'#define MAX_RELEARNER_MOVES\s+(\d+)', (root / 'include/constants/move_relearner.h').read_text())[1])
species = (data / 'species_info/patina_families.h').read_text()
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

spells = {b.split(']')[0] for b in (root / 'src/data/moves_info.h').read_text().split('\n    [')[1:] if '.spellMove = TRUE' in b}
assert 'MOVE_CURSE' in spells
for key in ('JINXIEON', 'ZIRCEON'):
    assert spells <= levels[key], (key, spells - levels[key])
required = set('MOVE_HYPERSONIC MOVE_FINAL_GAMBIT MOVE_SELF_DESTRUCT MOVE_EXPLOSION MOVE_HEALING_WISH MOVE_MEMENTO MOVE_PARTING_SHOT MOVE_POWER_CHORD MOVE_HYPER_VOICE MOVE_PERISH_SONG'.split())
banned = set('MOVE_BOOMBURST MOVE_BELLY_DRUM MOVE_FEINT MOVE_FEINT_ATTACK MOVE_FAKE_OUT MOVE_SUCKER_PUNCH MOVE_FEEDBACK MOVE_TORCH_SONG'.split())
assert required <= levels['EXPLOUDEON']
assert not banned.intersection(levels['EXPLOUDEON'])
assert not banned.intersection(pool['EXPLOUDEON'])
assert banned <= set(excluded['EXPLOUDEON'])
assert {'MOVE_MOONLIGHT', 'MOVE_COSMIC_RAY', 'MOVE_METEOR_SHOWER'} <= levels['LUNEON']

npc = 'PatinaLabDemo_Relearner'
events = json.loads((lab / 'map.json').read_text())
assert sum(o['script'] == npc for o in events['object_events']) == 1
def body(ext):
    return (lab / ('scripts.' + ext)).read_text().split(npc + '::')[1].split('PatinaLabDemo_RelearnPrompt:')[0].strip()
assert body('inc') == body('pory')
lines = [x.strip() for x in body('inc').splitlines() if x.strip()]
labels = {x.rstrip(':'): i for i, x in enumerate(lines) if x.endswith(':')}
def check(replies, expected):
    # Reject any command outside this free-service subset, including item/money changes.
    pc = lessons = 0
    released = False
    for _ in range(120):
        line = lines[pc]
        pc += 1
        if line.endswith(':') or line in ('lock', 'faceplayer', 'waitstate', 'setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES'):
            continue
        if line.startswith('msgbox '):
            if line.endswith('MSGBOX_YESNO'):
                result = replies.pop(0)
        elif line == 'chooseboxmon SELECT_PC_MON_MOVE_RELEARNER':
            selected = replies.pop(0)
        elif line in ('special IsSelectedMonEgg', 'special Special_HasMoveToRelearn', 'special TeachMoveRelearnerMove'):
            result = replies.pop(0)
            lessons += int(line.endswith('TeachMoveRelearnerMove') and result == 'TRUE')
        elif line.startswith('goto_if_eq '):
            var, value, target = line.split(' ', 1)[1].split(', ')
            assert var in ('VAR_RESULT', 'VAR_0x8004')
            if (result if var == 'VAR_RESULT' else selected) == value:
                pc = labels[target]
        elif line.startswith('goto '):
            pc = labels[line.split()[1]]
        elif line == 'release':
            released = True
        elif line == 'end':
            assert released and not replies and lessons == expected
            return
        else:
            raise AssertionError(line)
    raise AssertionError('Lab script failed to exit')
cancel = 'PARTY_SLOT_CANCEL'
lesson = ['mon', 'FALSE', 'TRUE', 'TRUE']
check(['NO'], 0)
check(['YES', cancel], 0)
check(['YES', 'egg', 'TRUE', cancel], 0)
check(['YES', 'mon', 'FALSE', 'FALSE', cancel], 0)
check(['YES', 'mon', 'FALSE', 'TRUE', 'FALSE'], 0)
check(['YES'] + lesson + ['YES'] + lesson + ['NO'], 2)
print('Patina Eeveelution learnsets and six free Move Relearner paths passed.')
