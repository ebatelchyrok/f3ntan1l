// SAM-63 эталон (б): farm/last-hit помощник.
//
// Только публичный SDK (farm:: + World::), ноль строк-имён, ноль ручных
// перечислений (World::Creeps-цепочка), выдача — один ордер в тик.
// Асинхронность — сендер-конвейер тика (fn::exec::Just/Then) в fn::Scope:
// завершается inline в Spawn, поэтому детерминирован и не блокирует
// игровой поток; scope даёт границу жизни и отмену при выгрузке.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63FarmAssist {
  fn::Scope scope_{};

  void EmitIfReady(CHero me, const fn::Option<farm::LastHitPlan> &plan) noexcept {
    if (!me || !plan.HasValue())
      return;
    const CNPC creep = plan->creep;
    if (!creep || !creep.IsAlive())
      return;
    // plan->wait — время до оптимального удара (OptimalAttackWaitTime):
    // при wait > 0 удар сейчас промахнётся/не добьёт — ждём этот тик.
    if (plan->wait.seconds > 0.25f)
      return;
    me.AttackTarget(creep, Enum::OrderPriority::StandardCast);
  }

public:
  void OnUnload() { scope_.Clear(); }

  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive() || !me.CanAttack())
      return;
    // Сендер-конвейер тика в scope (inline-sync): план → решение → выдача.
    // Fallback при переполнении scope — тот же шаг напрямую.
    auto tick = fn::exec::Just() | fn::exec::Then([this, me]() noexcept {
                  EmitIfReady(me, farm::BestLastHit(me));
                });
    if (!scope_.Spawn(std::move(tick)))
      EmitIfReady(me, farm::BestLastHit(me));
    scope_.Clear();
  }
};

// Low-level эквивалент выдачи (без farm.hpp):
//   OrderEvent ev{}; ev.order = OrderType::AttackTarget; ev.issuer = me.Id();
//   ev.target_unit = creep.Id(); low::EmitOrder(ev, (int32_t)Enum::OrderPriority::StandardCast, 250);

DOTA_SCRIPT(Sam63FarmAssist)
