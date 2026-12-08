// SAM-63 эталон (г): тяжёлый par-скоринг угроз по снапшоту.
//
// Только публичный SDK: срез low::SnapshotNow, строки снапшота как
// par-источник (dota::SnapRow + ParFromSpan/.par().filter().collect_into —
// та же точка Jobs_ParallelFor, что у par_query, воркеры читают только
// колонки), решение — threat:: helpers. Ноль строк-имён, ноль ручных
// перечислений. Асинхронность — сендер-конвейер решения (fn::exec::Just/Then)
// в fn::Scope (inline-sync: завершается в Spawn, детерминирован).

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63ThreatPar {
  fn::Scope scope_{};

  void EmitRetreat(CHero me, const Vector &home) noexcept {
    OrderEvent ev{};
    ev.order = OrderType::MoveToPosition;
    ev.issuer = me.Id();
    ev.target_pos = Vec3{home.x, home.y, home.z};
    ev.queue = false;
    ev.is_from_script = true;
    low::EmitOrder(ev, (int32_t)Enum::OrderPriority::EscapeMove, 250);
  }

public:
  void OnUnload() { scope_.Clear(); }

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

    // Строки снапшота — POD (вид + индекс), хранилище у вызывающего.
    SnapRow rows[256]{};
    for (size_t i = 0; i < n; ++i)
      rows[i] = SnapRow{&snap.cols, static_cast<uint32_t>(i)};

    // Параллельный отбор (.par) живых строк в caller-буфер; скоринг дальше —
    // серийно по индексному порядку (детерминирован: порядок восходящий).
    const auto *positions = snap.cols.positions;
    SnapRow live[256]{};
    const size_t n_live =
        ParFromSpan(std::span<const SnapRow>(rows, n))
            .filter([positions](const SnapRow &r) noexcept {
              return positions != nullptr && r.Hp() > 0.0f;
            })
            .collect_into(std::span<SnapRow>(live, 256));

    float scores[256]{};
    for (size_t i = 0; i < n_live; ++i) {
      const Vec3 sp = live[i].Pos();
      const float d = here.Dist2D(Vector{sp.x, sp.y, sp.z});
      const float ratio = my_hp > 0.0f
                              ? (1.0f - live[i].Hp() / (my_hp + 1.0f))
                              : 0.0f;
      scores[i] = ratio * (1.0f / (1.0f + d / 1200.0f));
    }

    // Решение — поверх par-скоринга выше: лучший индекс читается из
    // scores (посчитаны .par-отбором выше), threat:: — подтверждение.
    bool par_says_retreat = false;
    if (n_live > 0) {
      size_t best = 0;
      for (size_t i = 1; i < n_live; ++i) {
        if (scores[i] > scores[best])
          best = i;
      }
      par_says_retreat = scores[best] > 0.5f;
    }
    const threat::RetreatVerdict verdict = threat::ShouldRetreat(me);
    if (par_says_retreat || verdict.retreat) {
      const Vector home = World::AlliedFountainPos(me);
      // Выдача — сендером в scope (inline-sync: завершается в Spawn).
      auto emit = fn::exec::Just() | fn::exec::Then([this, me, home]() noexcept {
                    EmitRetreat(me, home);
                  });
      if (!scope_.Spawn(std::move(emit)))
        EmitRetreat(me, home);
      scope_.Clear();
    }
  }
};

DOTA_SCRIPT(Sam63ThreatPar)
