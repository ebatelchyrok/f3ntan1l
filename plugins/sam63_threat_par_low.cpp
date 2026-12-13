// SAM-63 эталон (г-low): тяжёлый par-скоринг угроз целиком на low.
//
// Только low:: + fn::par: срез low::SnapshotNow, скоринг — par_for поверх
// колонок снапшота (та же точка Jobs_ParallelFor, что у par_query),
// решение читает scores_/tagged_ напрямую, выдача — low::EmitOrder.
// Подтверждение через core threat:: здесь не используется: low-эталон
// показывает, что тяжёлая математика разложима в low без потерь.

#include <dota/low.hpp>
#include <dota/menu_and_callbacks.hpp>
#include <fn/parallel.hpp>

using namespace dota;

class Sam63ThreatParLow {
  float scores_[256]{};
  uint8_t tagged_[256]{};

  // sqrt без libm: Ньютон со сведением аргумента к [1,4) сходится за
  // фиксированные 6 итераций на любых игровых дистанциях — та же формула
  // скоринга 1/(1+d/1200), что у core-эталона, без приближений.
  static float LowSqrt(float r) noexcept {
    if (r <= 0.0f)
      return 0.0f;
    float g = r;
    float scale = 1.0f;
    while (g >= 4.0f) {
      g *= 0.25f;
      scale *= 2.0f;
    }
    while (g < 1.0f) {
      g *= 4.0f;
      scale *= 0.5f;
    }
    float y = g * 0.5f;
    for (int k = 0; k < 6; ++k)
      y = 0.5f * (y + g / y);
    return y * scale;
  }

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
    const float my_hp =
        static_cast<float>(low::UnitHealth(me).ValueOr(0));
    const Vec3 here = low::UnitPos(me).ValueOr(Vec3{});

    fn::par::par_for(n, [&](size_t i) noexcept {
      const float hp = snap.cols.healths[i];
      float s = 0.0f;
      if (hp > 0) {
        const Vec3 p = snap.cols.positions[i];
        const float dx = p.x - here.x;
        const float dy = p.y - here.y;
        const float dist = LowSqrt(dx * dx + dy * dy);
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
