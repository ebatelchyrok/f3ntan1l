// SAM-63 эталон (б): farm/last-hit помощник.
//
// Только публичный SDK (farm:: + World::), ноль строк-имён, ноль ручных
// перечислений (World::Creeps-цепочка), выдача — один ордер в тик.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63FarmAssist {
public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive() || !me.CanAttack())
      return;
    auto plan = farm::BestLastHit(me);
    if (!plan.HasValue())
      return;
    const CNPC creep = plan->creep;
    if (!creep || !creep.IsAlive())
      return;
    // Tower-aware выжидание уже внутри plan->wait; бьём следующим ударом.
    me.AttackTarget(creep, Enum::OrderPriority::StandardCast);
  }
};

// Low-level эквивалент выдачи (без farm.hpp):
//   OrderEvent ev{}; ev.order = OrderType::AttackTarget; ev.issuer = me.Id();
//   ev.target_unit = creep.Id(); low::EmitOrder(ev, (int32_t)Enum::OrderPriority::StandardCast, 250);

DOTA_SCRIPT(Sam63FarmAssist)
