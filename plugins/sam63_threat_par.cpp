// SAM-63 эталон (г): тяжёлый par-скоринг угроз по снапшоту.
//
// Только публичный SDK: срез low::SnapshotNow, скоринг — цепочкой .par()
// (UnitStream::par → ParQuery, та же точка Jobs_ParallelFor, что у par_query)
// как сендер collect_sender + SyncWait: счёт на пуле, сбор в индексном
// порядке, детерминирован. Решение — threat:: helpers. Ноль строк-имён,
// ноль ручных перечислений.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63ThreatPar {
public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;

    const low::SnapshotTick snap = low::SnapshotNow();
    if (!snap.has_tick || snap.cols.count == 0)
      return;

    const float my_hp =
        static_cast<float>(me.Health().ValueOr(0));
    const Vector here = me.Pos().ValueOr(Vector{});

    // Параллелизм — один .par(): фильтр + map в скоры, collect_sender —
    // сендер на пуле. Детерминирован: сборка в индексном порядке.
    auto res = fn::exec::SyncWait(
        World::Heroes()
            .EnemiesOf(me)
            .Alive()
            .NotDormant()
            .ExcludeIllusions()
            .par()
            .map([here, my_hp](const CHero& h) noexcept {
              float s = 0.0f;
              const float hp = static_cast<float>(h.Health().ValueOr(0));
              if (hp > 0.0f) {
                const Vector p = h.Pos().ValueOr(Vector{});
                const float d = here.Dist2D(p);
                s = (my_hp > 0.0f ? (1.0f - hp / (my_hp + 1.0f)) : 0.0f) *
                    (1.0f / (1.0f + d / 1200.0f));
              }
              return s;
            })
            .collect_sender());
    if (!res.IsOk())
      return;
    const fn::Vec<float>& scores = res.Value();
    if (scores.Size() == 0)
      return;

    size_t best = 0;
    for (uint32_t i = 1; i < scores.Size(); ++i) {
      if (scores[i] > scores[best])
        best = i;
    }
    const bool par_says_retreat = scores[best] > 0.5f;
    const threat::RetreatVerdict verdict = threat::ShouldRetreat(me);
    if (par_says_retreat || verdict.retreat) {
      const Vector home = World::AlliedFountainPos(me);
      OrderEvent ev{};
      ev.order = OrderType::MoveToPosition;
      ev.issuer = me.Id();
      ev.target_pos = Vec3{home.x, home.y, home.z};
      ev.queue = false;
      ev.is_from_script = true;
      low::EmitOrder(ev, (int32_t)Enum::OrderPriority::EscapeMove, 250);
    }
  }
};

DOTA_SCRIPT(Sam63ThreatPar)
