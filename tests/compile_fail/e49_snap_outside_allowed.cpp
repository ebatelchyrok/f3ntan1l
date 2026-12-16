// SAM-190: Snap<T> читается только из Game/Worker/Draw (снимок закрепляет
// эпоху кольца; в хуке/ините/ожидании её нет — там Live/Ghost).
// EXPECT: [SAM190-E13]
#include "dota/context.hpp"
#include "dota/entities.hpp"
#include "dota/value_kinds.hpp"

void Sam190E49SnapCtx() {
  dota::Snap<dota::CHero> snap;
  dota::ctx::HookCtx h;
  dota::ctx::IdleCtx i;
  dota::ctx::InitCtx n;
  (void)snap.Value(h);
  (void)snap.Value(i);
  (void)snap.Value(n);
}
