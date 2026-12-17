// SAM-197: q::Enemy()/Ally() read the local hero from the live world, so a
// Snap/Sim query must name its observer explicitly (EnemyOf(snap_hero)).
// EXPECT: [SAM197-E11]
#include "dota/q.hpp"

void Sam197E56SnapImplicitEnemy(dota::SnapshotView &snap) {
  (void)dota::q::SnapHeroes(snap).Enemy();
}
