// SAM-216 golden fixture: input (old spellings; comments and strings stay).
#include <dota/orders.hpp>

void Tick(CHero me) {
  for (CHero e : World::Heroes().EnemiesOf(me).Alive()) {
    (void)e;
  }
  CHero local = World::LocalHero();
  nx::Sleeper gate;
  auto hp = me.Health().ValueOr(0) + me.MaxHealth().ValueOr(0);
  auto snap = World::Snapshot();
  (void)local;
  (void)gate;
  (void)hp;
  (void)snap;
  // World::Heroes() in a comment stays.
  const char *s = "World::Heroes() in a string stays.";
  (void)s;
}
