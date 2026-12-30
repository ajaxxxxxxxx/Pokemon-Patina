# Team Aqua character choices

The map graphics picker uses the OBJ_EVENT_GFX identifiers below. Trainer Pic values are for the battle trainer data. They do not automatically follow the selected map graphic. Existing story assignments are unchanged.

![NPC strips](npc.png)

| Map object | Source |
| --- | --- |
| `OBJ_EVENT_GFX_AQUA_BW_ACE_TRAINER_F` | Overworld Trainer Sprites/Kasen/bw_ace_trainer_f.png |
| `OBJ_EVENT_GFX_AQUA_BW_ACE_TRAINER_M` | Overworld Trainer Sprites/Kasen/bw_ace_trainer_m.png |
| `OBJ_EVENT_GFX_AQUA_GEN4_BREEDER_F` | Overworld Trainer Sprites/Kasen/gen4_breeder_f.png |
| `OBJ_EVENT_GFX_AQUA_GEN4_BREEDER_M` | Overworld Trainer Sprites/Kasen/gen4_breeder_m.png |
| `OBJ_EVENT_GFX_AQUA_HEXMANIAC_OBJECT` | Overworld Trainer Sprites/Kasen/hexmaniac_object.png |
| `OBJ_EVENT_GFX_AQUA_OLD_MAN` | Overworld Trainer Sprites/Kasen/old_man.png |
| `OBJ_EVENT_GFX_AQUA_SHOVELDUDE` | Overworld Trainer Sprites/PurrfectDoodle/RSE/shoveldude.png |
| `OBJ_EVENT_GFX_AQUA_LITTLE_GIRL` | Overworld Trainer Sprites/ShinyDragonHunter/little_girl.png |
| `OBJ_EVENT_GFX_AQUA_SCOUT_F` | Overworld Trainer Sprites/ShinyDragonHunter/scout_f.png |
| `OBJ_EVENT_GFX_AQUA_SCOUT_M` | Overworld Trainer Sprites/ShinyDragonHunter/scout_m.png |
| `OBJ_EVENT_GFX_AQUA_HEX_MANIAC` | Overworld Trainer Sprites/aveontrainer/hex_maniac.png |
| `OBJ_EVENT_GFX_AQUA_GATE_GUARD` | Overworld Trainer Sprites/redtruth/gate_guard.png |
| `OBJ_EVENT_GFX_AQUA_IDOL` | Overworld Trainer Sprites/ryuujiryu/idol.png |
| `OBJ_EVENT_GFX_AQUA_NURSE_M` | Overworld Trainer Sprites/ryuujiryu/nurse_m.png |
| `OBJ_EVENT_GFX_AQUA_OFFICER_F` | Overworld Trainer Sprites/ryuujiryu/officer_f.png |
| `OBJ_EVENT_GFX_AQUA_OFFICER_M` | Overworld Trainer Sprites/ryuujiryu/officer_m.png |
| `OBJ_EVENT_GFX_PATINA_ZEPHYREON_NORMAL` | graphics/pokemon/zephyreon/overworld.png |
| `OBJ_EVENT_GFX_PATINA_ZEPHYREON_SHINY` | graphics/pokemon/zephyreon/overworld.png |
| `OBJ_EVENT_GFX_PATINA_FERREON_NORMAL` | graphics/pokemon/ferreon/overworld.png |
| `OBJ_EVENT_GFX_PATINA_FERREON_SHINY` | graphics/pokemon/ferreon/overworld.png |

The two Patina species reuse existing walking art with separate normal and shiny palettes. Stationary guard, shovel worker and nurse reuse facing frames when walking. Do not rely on a full walk cycle for these. The other NPCs use nine frame slots. Check the wider 32px graphics in tight spaces.

![Trainer gallery](front.png)

| Battle portrait | Source |
| --- | --- |
| `TRAINER_PIC_AQUA_HEX_MANIAC` | Trainer Front Sprites/Estellar/hex_maniac.png |
| `TRAINER_PIC_AQUA_SOLDIER` | Trainer Front Sprites/Francis III/soldier.png |
| `TRAINER_PIC_AQUA_HOOLIGAN_1` | Trainer Front Sprites/Gygablastre/hooligan_1.png |
| `TRAINER_PIC_AQUA_HOOLIGAN_2` | Trainer Front Sprites/Gygablastre/hooligan_2.png |
| `TRAINER_PIC_AQUA_MEDIUM` | Trainer Front Sprites/Gygablastre/medium.png |
| `TRAINER_PIC_AQUA_HEXMANIAC_FRONTPIC` | Trainer Front Sprites/Kasen/hexmaniac_frontpic.png |
| `TRAINER_PIC_AQUA_HEXMANIAC_FRONTPIC_V2` | Trainer Front Sprites/Kasen/hexmaniac_frontpic_v2.png |
| `TRAINER_PIC_AQUA_TRAINER_BW_ACE_TRAINER_F` | Trainer Front Sprites/Kasen/trainer_bw_ace_trainer_f.png |
| `TRAINER_PIC_AQUA_TRAINER_BW_ACE_TRAINER_M` | Trainer Front Sprites/Kasen/trainer_bw_ace_trainer_m.png |
| `TRAINER_PIC_AQUA_BUILDER` | Trainer Front Sprites/Nico/builder.png |
| `TRAINER_PIC_AQUA_DEVON_EMPLOYEE` | Trainer Front Sprites/Nico/devon_employee.png |
| `TRAINER_PIC_AQUA_MINER` | Trainer Front Sprites/Nico/miner.png |
| `TRAINER_PIC_AQUA_KIMONO_GIRL` | Trainer Front Sprites/PurrfectDoodle/kimono_girl.png |
| `TRAINER_PIC_AQUA_PUNK` | Trainer Front Sprites/RafaelSanna/punk.png |
| `TRAINER_PIC_AQUA_LITTLE_GIRL` | Trainer Front Sprites/ShinyDragonHunter/little_girl.png |
| `TRAINER_PIC_AQUA_SCOUT_F` | Trainer Front Sprites/ShinyDragonHunter/scout_f.png |
| `TRAINER_PIC_AQUA_SCOUT_M` | Trainer Front Sprites/ShinyDragonHunter/scout_m.png |
| `TRAINER_PIC_AQUA_LASS` | Trainer Front Sprites/mudskip/Custom/lass.png |
| `TRAINER_PIC_AQUA_YOUNGSTER` | Trainer Front Sprites/mudskip/Custom/youngster.png |
| `TRAINER_PIC_AQUA_NURSE` | Trainer Front Sprites/ryuujiryu/Nurse.png |
| `TRAINER_PIC_AQUA_PSYCHICF` | Trainer Front Sprites/ryuujiryu/PsychicF.png |
| `TRAINER_PIC_AQUA_PSYCHICM` | Trainer Front Sprites/ryuujiryu/PsychicM.png |

The small ember graphic in Battle effects/Oome is active for the existing small ember tag when B_NEW_EMBER_PARTICLES is FALSE. This affects every move sharing that tag. The alternate particle and move scripts are unchanged.

## Credits

Team Aqua expansion — https://github.com/TeamAquasHideout/Team-Aquas-Asset-Repo/tree/4c859ae0ce6acab0bcb213858c5d3414f2c10f89
Original credits remain with contributors. See assets/team-aqua/characters/README.md for individual source paths.
Overworld and trainer art — Kasen, ShinyDragonHunter (Josh), ryuujiryu (Ryuuji).
Additional overworld sprites — PurrfectDoodle (Eva), aveontrainer, redtruth.
Trainer portraits — Estellar, Francis III (criminediguerra), Gygablastre and Ringloom, Nico, PurrfectDoodle (Eva), RafaelSanna, mudskip.
Small ember particle — Oome. Used for the default small ember animation graphics and palette.
Voluptuas Collected Tilesets — sheet 3 Kyledove, Skillmen, Loreena. Sheet 11 Kyle-Dove and Sagaxxy. Sheet 12 Spherical Ice. Sheet 13 Kyledove, Newtiteuf, Thegreatblaid. Sheet 14 Rayquaza-dot. Sheet 19 peekeychew.
Greenery — Roger Wrightshoe (gray ninja).
Patina adapted frame order, sizes and indexed palettes. Map art was cropped, sliced and repacked for Emerald.
