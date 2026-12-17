// SAM-190: вид Live<T> открывается только из GameCtx (чтение мира — игровой
// поток). Сама ручка хранится где угодно; live.Now(w) вне игры не соберётся.
// EXPECT: [SAM190-E12]
#include "dota/context.hpp"
#include "dota/entities.hpp"
#include "dota/value_kinds.hpp"

void Sam190E48LiveCtx() {
  dota::Live<dota::CHero> live;
  dota::ctx::HookCtx h;
  dota::ctx::DrawCtx d;
  dota::ctx::WorkerCtx w;
  dota::ctx::IdleCtx i;
  dota::ctx::InitCtx n;
  (void)live.Now(h);
  (void)live.Now(d);
  (void)live.Now(w);
  (void)live.Now(i);
  (void)live.Now(n);
}
