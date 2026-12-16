// SAM-190: Snap<T>::Value — только GameCtx (пин идентификатора читает живой
// мир, как Now). Воркер/кадр читают снимок через Frozen() без контекста;
// в хуке/ините/ожидании эпохи нет — там Live/Ghost.
// EXPECT: [SAM190-E13]
#include "dota/context.hpp"
#include "dota/entities.hpp"
#include "dota/value_kinds.hpp"

void Sam190E49SnapCtx() {
  dota::Snap<dota::CHero> snap;
  dota::ctx::HookCtx h;
  dota::ctx::IdleCtx i;
  dota::ctx::InitCtx n;
  dota::ctx::WorkerCtx w;
  dota::ctx::DrawCtx d;
  (void)snap.Value(h);
  (void)snap.Value(i);
  (void)snap.Value(n);
  (void)snap.Value(w);
  (void)snap.Value(d);
}
