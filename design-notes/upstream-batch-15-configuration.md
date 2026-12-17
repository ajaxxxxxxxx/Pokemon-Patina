# Batch 15 configuration and battle information

Compared integration at bdbf23923c6f with recovery 7c89a66ef2f3 and expansion upcoming b53cd9fafbce. Ledger row numbers refer to the original patch review.

| Row | Upstream | Resolution |
| --- | --- | --- |
| 127 | #10990 | Keep the existing battle status menu and its enable guards. Opponent details and exact extended durations remain disabled. |
| 187 | #11089 | Keep the upstream ability and held effect checks independent. Use GetBattlerTrainer for the shared record and debug view so trainers using the same party index have separate records. Ordinary doubles still share one party per side. Allies and explicit omniscience retain full information. |
| 215 | #10842 | Keep the migration tooling. Disable automatic updates in experimental_make.py via MAKE_AUTO_UPDATE_ACTIVE. Patina imports pinned revisions into engine/ and a build should not merge upcoming into the enclosing repository. |

## Configuration audit

Compared all 27 config headers by blob and inspected object-like definitions in differing headers. Before this batch only battle.h differed from recovery. This batch changes only the updater switch. The comparison is textual and does not evaluate preprocessor conditions.

| Setting | Recovery | Batch 15 |
| --- | --- | --- |
| MAKE_AUTO_UPDATE_ACTIVE | TRUE | FALSE |
| B_SHEER_FORCE_TIMING | GEN_LATEST | GEN_CHAMPIONS |
| B_RUN_AWAY | GEN_LATEST | GEN_CHAMPIONS |
| B_SELECT_NO_EFFECT_ITEMS | Absent | GEN_LATEST |
| B_MEGA | Absent | TRUE |
| B_Z_MOVE | Absent | TRUE |
| B_DYNAMAX | Absent | FALSE |
| B_TERASTAL | Absent | TRUE |

The five upstream-only definitions B_HEALER, B_FLASH_FIRE_PERSISTS, B_STALWART_SUBSTITUTE, B_TOXIC_BOOST and B_COMMANDER remain absent. No new Champions behavior was enabled. Inverse battles remain encounter-controlled.

## Checks

An isolated host C harness exercised the trainer resolver, record lookup and effectiveness knowledge checks with shared and separate parties, equal slot numbers, switching, independent ability and item knowledge, allies and omniscience. A mocked experimental build invoked nproc and make only. The ROM build and full battle regression suite remain pending.
