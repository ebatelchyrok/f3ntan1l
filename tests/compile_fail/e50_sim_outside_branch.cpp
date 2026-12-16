// SAM-190: Sim<T> читается только внутри ветви через Branch (ветвь выдаётся
// из WorkerCtx): и Value, и Frozen — только с токеном. Чтение из любого
// контекста напрямую не соберётся — включая WorkerCtx: контекст — не ветвь.
// EXPECT: [SAM190-E14]
#include "dota/context.hpp"
#include "dota/entities.hpp"
#include "dota/value_kinds.hpp"

void Sam190E50SimCtx() {
  dota::Sim<dota::CHero> sim;
  dota::ctx::GameCtx g;
  dota::ctx::HookCtx h;
  dota::ctx::DrawCtx d;
  dota::ctx::WorkerCtx w;
  dota::ctx::IdleCtx i;
  dota::ctx::InitCtx n;
  (void)sim.Value(g);
  (void)sim.Value(h);
  (void)sim.Value(d);
  (void)sim.Value(w);
  (void)sim.Value(i);
  (void)sim.Value(n);
  (void)sim.Frozen(g);
  (void)sim.Frozen(w);
}
