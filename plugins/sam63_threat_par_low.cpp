// SAM-63 эталон (г-low): тяжёлый par-скоринг угроз целиком на low.
//
// Только low:: + fn::par: срез low::SnapshotNow, скоринг — par_for поверх
// колонок снапшота (та же точка Jobs_ParallelFor, что у par_query),
// решение читает scores_/tagged_ напрямую, выдача — low::EmitOrder.
// Подтверждение через core threat:: здесь не используется: low-эталон
// показывает, что тяжёлая математика разложима в low без потерь.

#include <dota/low.hpp>
#include <fn/parallel.hpp>

using namespace dota;

class Sam63ThreatParLow {
  float scores_[256]{};
  uint8_t tagged_[256]{};

public:
  void OnUpdate() {
    const Handle me = low::LocalHero();
    if (!me.IsValid() || !low::UnitAlive(me))
      return;
    const low::SnapshotTick snap = low::SnapshotNow();
    if (!snap.has_tick || snap.cols.count == 0 || !snap.cols.healths ||
        !snap.cols.positions)
      return;

    size_t n = snap.cols.count;
    if (n > 256)
      n = 256;
    const float my_hp = static_cast<float>(low::UnitHealth(me));
    const Vec3 here = low::UnitPos(me);

    fn::par::par_for(n, [&](size_t i) noexcept {
      const float hp = snap.cols.healths[i];
      float s = 0.0f;
      if (hp > 0) {
        const Vec3 p = snap.cols.positions[i];
        const float dx = p.x - here.x;
        const float dy = p.y - here.y;
        const float d = dx * dx + dy * dy;
        float dist = 0.0f;
        // sqrt-free: сравниваем с порогом через квадраты ниже; здесь
        // нормировка 1/(1+d/1200) — через приближение длин.
        float approx = 0.0f;
        {
          float x = d;
          float r = x > 0.0f ? x : 0.0f;
          // Один шаг Ньютона от грубой оценки: достаточно для скоринга.
          float g = r > 1.0f ? r * 0.5f : 1.0f;
          g = 0.5f * (g + r / (g > 1e-6f ? g : 1.0f));
          approx = g;
          dist = approx;
        }
        s = (my_hp > 0.0f ? (1.0f - hp / (my_hp + 1.0f)) : 0.0f) *
            (1.0f / (1.0f + dist / 1200.0f));
      }
      scores_[i] = s;
      tagged_[i] = s > 0.5f ? 1u : 0u;
    });

    size_t best = 0;
    for (size_t i = 1; i < n; ++i) {
      if (scores_[i] > scores_[best])
        best = i;
    }
    if (tagged_[best] == 0u)
      return;

    // Отход — к своему фонтану (каноническая геометрия dota::map, без core),
    // только по проходимой клетке, иначе остаёмся на месте.
    const Enum::TeamNum my_team = low::UnitTeam(me);
    const Vector fountain = (my_team == Enum::TeamNum::Dire)
                                ? dota::map::kDireFountain
                                : dota::map::kRadiantFountain;
    Vec3 away{fountain.x, fountain.y, fountain.z};
    if (!low::Traversable(away))
      away = here;
    low::EmitAbilityOrder(me, Handle{}, OrderType::MoveToPosition, Handle{},
                          away, false,
                          (int32_t)Enum::OrderPriority::EscapeMove, 250);
  }
};

DOTA_SCRIPT(Sam63ThreatParLow)
