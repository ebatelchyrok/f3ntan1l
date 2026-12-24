// SAM-216 golden fixture: input (old spellings; comments and strings stay).
#include <dota/orders.hpp>

void Tick(CHero me) {
  for (CHero e : ::dota::Entities::Heroes().EnemiesOf(me).Alive()) {
    (void)e;
  }
  CHero local = ::dota::Heroes::GetLocal();
  fn::Sleeper gate;
  auto hp = me.Hp().ValueOr(0) + me.MaxHp().ValueOr(0);
  auto snap = SnapshotAcquire();
  (void)local;
  (void)gate;
  (void)hp;
  (void)snap;
  // World::Heroes() in a comment stays.
  const char *s = "World::Heroes() in a string stays.";
  (void)s;
}
