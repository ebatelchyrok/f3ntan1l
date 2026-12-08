// SAM-63 эталон (г): тяжёлый par-скоринг угроз по снапшоту.
//
// Только публичный SDK: срез low::SnapshotNow, скоринг — fn::par::par_for
// поверх колонок снапшота (та же точка Jobs_ParallelFor, что у par_query),
// решение — threat:: helpers. Ноль строк-имён, ноль ручных перечислений.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63ThreatPar {
  float scores_[256]{};
  uint8_t tagged_[256]{};

public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;

    const low::SnapshotTick snap = low::SnapshotNow();
    if (!snap.has_tick || snap.cols.count == 0 || !snap.cols.healths)
      return;

    size_t n = snap.cols.count;
    if (n > 256)
      n = 256;
    const float my_hp =
        static_cast<float>(me.Health().ValueOr(0));
    const Vector here = me.Pos().ValueOr(Vector{});

    // Параллельный скоринг строк снапшота: только чтение колонок,
    // disjoint-слоты выхода. Детерминирован: порядок строк восходящий.
    fn::par::par_for(n, [&](size_t i) noexcept {
      const auto hp = snap.cols.healths[i];
      float s = 0.0f;
      if (hp > 0 && snap.cols.positions) {
        const auto p = snap.cols.positions[i];
        const float d = here.Dist2D(Vector{p.x, p.y, p.z});
        s = (my_hp > 0.0f ? (1.0f - static_cast<float>(hp) / (my_hp + 1.0f))
                          : 0.0f) *
            (1.0f / (1.0f + d / 1200.0f));
      }
      scores_[i] = s;
      tagged_[i] = s > 0.5f ? 1u : 0u;
    });

    // Решение — поверх par-скоринга выше: лучший индекс читается из
    // scores_/tagged_ (посчитаны par_for), threat:: — подтверждение.
    size_t best = 0;
    for (size_t i = 1; i < n; ++i) {
      if (scores_[i] > scores_[best])
        best = i;
    }
    const bool par_says_retreat = tagged_[best] != 0u;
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
