// SAM-197: Where over a column without a scalar snapshot lane is rejected
// with a hint (Armor is verb-backed; Team/Pos go through EnemyOf/InRadius).
// EXPECT: [SAM197-E02]
#include "dota/q.hpp"

void Sam197E54WhereUnknownColumn() {
  dota::q::Heroes().Where(dota::q::Armor() < 1.0f);
}
