# Team Aqua map art for Patina

This branch includes a selection of original map art from [Team Aqua's Asset Repo](https://github.com/TeamAquasHideout/Team-Aquas-Asset-Repo/tree/4c859ae0ce6acab0bcb213858c5d3414f2c10f89/Tilesets). The [source file list](sources.tsv) maps every imported file to its upstream path and blob ID.

## Expanded selection

[Character previews, map IDs, battle portraits and credits](characters/README.md)

[Additional scenery metatile index](scenery/index.tsv) covers 42 extra secondary choices. Use these with an Emerald primary. All 81 choices are independent secondary banks. Switching banks changes the appearance of existing secondary cells. Use the tileset editor to combine selections for a single map.

| Secondary suffix after gTileset_Aqua | Content | Upstream sheet |
| --- | --- | --- |
| Cavern1 | Rock and water | 19 |
| Farm1 | Barns and farm props | 12 |
| Garden1–5 | Greenery | Roger Wrightshoe |
| Lava1–2 | Lava borders | 19 |
| Seasons1–24 | Seasonal terrain | 11 |
| Shore1 | Shoreline | 14 |
| Wilds1–3 | Terrain, dig sites and props | 3 |
| Workshop1–5 | Interior floors, walls and furniture | 13 |

Numbered sheets come from Voluptuas Collected Tilesets under Tilesets/Other Tilesets. The coordinates in the scenery index refer to the prepared sheets. Cavern starts at (16,240), Lava at (16,16), Shore is half size. The compiler drops empty cells, packs 8px tiles into palettes 6 through 12 and quantizes colors. Loose cells are static with default behavior. Assemble larger shapes and set behavior, collision and elevation during mapping.

For the new sets, place just the six numbered PNGs and greenery.png in scenery/maps. Run node prep.cjs with sharp, then python scenery.py with Pillow from scenery in a fresh scratch directory. The original import uses the separate instructions below.

## Using the art

Open the engine project in Porymap in Emerald mode. Keep an Emerald primary such as gTileset_General. Select a secondary such as gTileset_AquaOffice1, gTileset_AquaSewer1 or gTileset_AquaMeteor1. Each numbered bank is a separate secondary choice. Back up a layout before switching its secondary as that changes the artwork for all its secondary metatiles. No existing layout has been switched.

[Look up metatiles by source ID or sheet coordinate](index.tsv). IDs are decimal and start at 512 in each bank. For example aqua_clearsewer_2 corresponds to gTileset_AquaClearsewer2. The Desert primary was baked into independent secondary banks. Desert references to secondary graphics use Village. The Pyramid source has no populated metatile records.

The conversion preserves two lower layers when the upper layer is empty. Otherwise it merges the lower layers and retains the upper one. Animation frames are archived separately. All registered tilesets are static. Loose art is sliced in 16px cells from the upper left with edge padding. Oomer's connected corner backgrounds are removed. Some source sheets need manual arrangements or cleanup. Check layering, behaviors, collision and elevation during mapping. Do not assume a source map can be copied by metatile ID.

## Reproducing the conversion

In a fresh copy of this directory, run `python convert.py` with Python 3.12 and Pillow 13. It writes to out/engine/data/tilesets/secondary and regenerates index.tsv. It reads back all banks and checks tile ranges, palettes, pixel differences and transparency. Registration lives in engine/src/data/tilesets/{graphics,metatiles,headers}.h. Keep these in sync if bank counts change.

## Credits and terms

Team Aqua's Asset Repo — selected map art
https://github.com/TeamAquasHideout/Team-Aquas-Asset-Repo/tree/4c859ae0ce6acab0bcb213858c5d3414f2c10f89/Tilesets
Source notes and original credits in assets/team-aqua/src. These assets retain their own terms.
Patina converted static art to two-layer Emerald secondary tilesets, repacked palettes and split sheets into banks.

Desert, Desert Village and Desert Pyramid Exterior source art — KingTapir, Ekat, TheDeadHeroAlistair, Skillmen, Rahtak.
Distortion World — Phyromatical, spaceemotion, Rahtak.
Gatehouse Alt — princess-phoenix, Rahtak.
Little Office — Ekat, imported by Kumatora. Non-commercial projects only.
Sewer and Clear Water Sewer — Magiscarf, Kyle Dove, Kane89, Aveontrainer, Rahtak.
Space Meteor — Rahtak, TheDeadHeroAlistair, Serg!o, Remy, Fangking Omega, Kyledove, J-Treecko252, Ekat99, KingTapir, Skillmen.
Fence — KyuZee. Greenery — FM, Zeikaro, ported by Rahtak.
Objects and plants — Oomer. Furniture — yoshord.
Snow — Droid779. Dripstone Cave, stairs and trees — Roger Wrightshoe (gray ninja).

Upstream notes are reproduced with the source files. Some refer to upstream previews or unused assets that are omitted here.

## Upstream folder coverage

Unimported folders may contain commercial game art, mixed or unverified credits, or additional projects. This list does not imply permission to use them. The upstream Maps directory contains Palladium map renders. These are excluded, as are unrelated projects and unreviewed non-map collections.

| Folder | Import |
| --- | --- |
| Droid779 | Snowtiles |
| Ewraz Collected Tilesets | Not imported |
| Pokemon Crystal - G2S_Ports | Not imported |
| Roger Wrightshoe | Selected cave, tree, greenery and stair sheets |
| Sacred Phoenix | Not imported |
| Voluptuas Collected Tilesets | 3, 11, 12, 13, 14, 19 (selected regions) |
| Alternative General Primary | Not imported |
| Alternative Pokecenter Secondary | Not imported |
| Autumn Ruins Secondary | Not imported |
| Beach Cave Secondary | Not imported |
| Brick Cafe Interior Secondary | Not imported |
| Brick City Secondary | Not imported |
| Bright General Primary | Not imported |
| Caves Alt Primary | Not imported |
| Caves Alt Secondary | Not imported |
| Desert Primary | Desert |
| Desert Pyramid Exterior Secondary | Source only, empty metatile table |
| Desert Village Secondary | Village |
| Distortion World Secondary | Distortion |
| Dojo Exterior Secondary | Not imported |
| Dojo Interior Secondary | Not imported |
| Emerald Slide | Not imported |
| Gate Platinum Secondary | Not imported |
| Gatehouse Secondary Alt | Gatehouse |
| Gatehouse Secondary | Not imported |
| Gen 4 Cave Secondary | Not imported |
| Gen 4 Interior Secondary | Not imported |
| Hidden Grotto Primary FRLG | Not imported |
| Legend of Zelda House Secondary | Not imported |
| LeoB ORAS | Not imported |
| LeoB Zelda Minish Quest | Not imported |
| Little Office Interior Secondary | Office |
| Lugia Movie Altar Secondary | Not imported |
| Pyramid Interior Primary | Not imported |
| Pyramid Interior Secondary | Not imported |
| Sewer (Clear water) Secondary | ClearSewer |
| Sewer Secondary | Sewer |
| Shady Forest Secondary | Not imported |
| Small town with lab Secondary | Not imported |
| Space Meteor Secondary | Meteor |
| Underwater Primary | Not imported |
| Underwater Reef Secondary | Not imported |
| Underwater Secondary | Not imported |
| Valencia Island | Not imported |
| Volcano Secondary | Not imported |
| KyuZee | Fence |
| Oomer | Loose objects |
| Rahtak | Tileset (greenery) |
| yoshord | Selected decor |
