// SAM-190: Now<T> читается только из GameCtx — через now.Value(g).
// Приобретение вида уже GameCtx-only (live.Now(g)), хранение запрещено через
// RequireTickLocal. Все остальные контексты отвергаются с подсказкой.
// EXPECT: [SAM190-E11]
#include "dota/context.hpp"
#include "dota/entities.hpp"
#include "dota/live.hpp"

void Sam190E47NowCtx() {
  dota::Live<dota::CHero> live;
  dota::ctx::HookCtx h;
  dota::ctx::DrawCtx d;
  dota::ctx::WorkerCtx w;
  dota::ctx::IdleCtx i;
  dota::ctx::InitCtx n;
  auto v = live.Now(dota::ctx::g);
  (void)v->Value(h);
  (void)v->Value(d);
  (void)v->Value(w);
  (void)v->Value(i);
  (void)v->Value(n);
}
