// SAM-63 эталон (г): тяжёлый par-скоринг угроз по снапшоту.
//
// Только публичный SDK: срез low::SnapshotNow, строки снапшота как
// par-источник (dota::SnapRow + ParFromSpan/.par().filter().collect_into —
// та же точка Jobs_ParallelFor, что у par_query, воркеры читают только
// колонки), решение — threat:: helpers. Ноль строк-имён, ноль ручных
// перечислений.
//
// Параллелизм — настоящий и полный: и отбор живых строк, и сам скоринг идут
// через пул (ParFromSpan-фильтр + fn::par::par_for поверх caller-буферов;
// детерминирован: каждый индекс пишется ровно одним воркером, редукция —
// восходящая). Выдача синхронна на игровом потоке — осознанно, по закону
// affinity (CanEmitOrders<WorkerPoolScheduler> == false; SyncWait* на главном
// потоке запрещён). Прошлый вариант держал серийный скоринг и Just|Then-театр
// (завершался inline в Spawn) — оба пункта исправлены.
// Замечание про sender-цепочки поверх строк снапшота: для SnapRow они
// запрещены static_assert'ом (par_query.hpp: пар без пина хост-колонок), —
// блокирующий par-join внутри тика здесь и есть каноническая форма.

#include <dota/omni.hpp>
#include <fn/parallel.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63ThreatPar {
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
  void OnUnload() {}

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

    // Параллельный отбор (.par) живых строк в caller-буфер.
    const auto *positions = snap.cols.positions;
    SnapRow live[256]{};
    const size_t n_live =
        ParFromSpan(std::span<const SnapRow>(rows, n))
            .filter([positions](const SnapRow &r) noexcept {
              return positions != nullptr && r.Hp() > 0.0f;
            })
            .collect_into(std::span<SnapRow>(live, 256));

    // Параллельный скоринг отобранных строк: индекс i пишет только воркер i.
    float scores[256]{};
    fn::par::par_for(n_live, [&](size_t i) noexcept {
      const float hp = live[i].Hp();
      float s = 0.0f;
      if (hp > 0.0f) {
        const Vec3 sp = live[i].Pos();
        const float d = here.Dist2D(Vector{sp.x, sp.y, sp.z});
        const float ratio = my_hp > 0.0f
                                ? (1.0f - hp / (my_hp + 1.0f))
                                : 0.0f;
        s = ratio * (1.0f / (1.0f + d / 1200.0f));
      }
      scores[i] = s;
    });

    // Серийная восходящая редукция: лучший индекс детерминирован.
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
      EmitRetreat(me, home);
    }
  }
};

DOTA_SCRIPT(Sam63ThreatPar)
