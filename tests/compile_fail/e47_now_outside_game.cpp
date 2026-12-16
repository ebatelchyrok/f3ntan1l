// SAM-190: Now<T> читается только из GameCtx (вид приобретается через
// live.Now(g), хранение запрещено через RequireTickLocal). Все остальные
// контексты отвергаются с подсказкой.
// EXPECT: [SAM190-E11]
#include "dota/value_kinds.hpp"

void Sam190E47NowCtx() {
  dota::RequireNowIn<dota::ctx::HookCtx>();
  dota::RequireNowIn<dota::ctx::DrawCtx>();
  dota::RequireNowIn<dota::ctx::WorkerCtx>();
  dota::RequireNowIn<dota::ctx::IdleCtx>();
  dota::RequireNowIn<dota::ctx::InitCtx>();
}
