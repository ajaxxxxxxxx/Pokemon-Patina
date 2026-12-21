# Batch 17 — Graphics asset compatibility

Integration baseline `d7cb0a301044581ae2d49802064540878884d007`. Upstream comparison pin `b53cd9fafbce919ca5d46471bc2310e08d78f407`.

## Source dispositions

| Ledger row | Upstream | Disposition |
|---|---|---|
| 250 | 02ee5da8147a699b0619c92e7202e7d3d2a68c38 (#10991) | Retained: all 51 asset path postimages (including removed paths) and all 51 source hunks already present. |
| 252 | 67b77651be4cdd5f4487bc0bfd9ba292e147deb4 (#11191) | Imported Komala front/back sprite and both palettes as a coherent set. |
| 298 | 22e8a3248a2bea6c9acc031feee1bd8b11cd1bf6 (#10921) | Imported Drampa overworld/palettes with 64x64 frame metadata and Wooloo overworld/palettes plus two-frame battle animation. Replaced Wooloo's old single-frame front file. Klawf's folder already matches the pinned upstream. |
| 299 | 684f55edd3ef6b0dfd8605f0e1cede1085032444 (#10977) | Imported 43 updated overworld PNGs and six paired palettes. Reconciled animation selection for all corresponding forms. |

## Preservation

Every asset selected for change matched the affected upstream commit's first-parent blob (or absence for an added file). Every imported blob matches the final pinned upstream SHA. No locally diverged asset was overwritten. The source updates are restricted to the upstream graphics/animation hunks, plus the Patina Sneasler form's matching asymmetrical animation table because it shares the same overworld sprite and palette as standard Sneasler. Regional battle graphics, other custom sprites and palettes, expanded type icons, weather UI, healthboxes, stats, moves, gameplay configurations, maps and credits are untouched.

## Verification

- Compared 112 unique changed asset paths against the upstream commit parents and final pin: 51 already matched, 61 safe transitions (60 blobs written including one addition, one obsolete path removed), no conflicts. Uploaded asset blobs verified by exact SHA.
- Reconciled source hunks against the current files, rather than replacing entire species headers with upstream versions. Identical-context hunks for the two forms of Sinistea, Polteageist, Poltchageist and Sinistcha were matched to their species records. Both Sneasler entries use the shared asymmetrical overworld sheet.
- Checked all 60 new/replacement file headers: 48 indexed PNGs with <=16 palette entries and 12 16-color JASC palettes. Checked overworld frame dimensions and consumers: 256x32 sheets use 32x32 asymmetric animations, six-frame 192x32 sheets retain the symmetric table, Drampa's 384x64 sheet uses 64x64 tiles. Ogerpon form macro selects the asymmetric table. Wooloo front is 64x128, and its old front.png reference is replaced.
- A target ROM build and actual in-game graphics validation remain pending; visual checks should cover normal and shiny Komala, Wooloo's front animation, large Drampa follower and walking/turning on both sides with asymmetric species (including both Sneasler forms). These checks do not establish runtime VRAM or ROM-size headroom.

All changes are under engine/ except this report. Batch 18 is the next regression-reconciliation step.
