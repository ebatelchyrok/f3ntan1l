// SAM-63 эталон (в): map-awareness с backpressure-подписками.
//
// Только публичный SDK. Backpressure: телепорты читаются в caller-буфер
// (Into, без shared static), seen-set (герой + точка выхода) не даёт
// обработать одно событие дважды; тяжёлых аллокаций нет,
// выдача — low::EmitOrder напрямую.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63MapAware {
  // Backpressure seen-set: идентичность телепорта (герой + точка выхода),
  // а не индекс хвоста. Снятие телепорта сдвигает индексы: новый телепорт
  // мог оказаться на индексе < курсора и быть пропущенным навсегда.
  struct SeenTp {
    uint64_t hero_raw = 0;
    float x = 0.0f;
    float y = 0.0f;
  };
  SeenTp seen_[16]{};
  size_t seen_n_ = 0;
  float last_nudge_ = -1e9f;

  static bool Seen(const SeenTp *seen, size_t n,
                   const monitors::TeleportInfo &tp) noexcept {
    const uint64_t raw = tp.hero.Id().raw;
    for (size_t i = 0; i < n; ++i) {
      if (seen[i].hero_raw == raw && seen[i].x == tp.end_pos.x &&
          seen[i].y == tp.end_pos.y)
        return true;
    }
    return false;
  }

public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;

    monitors::TeleportInfo tps[16]{};
    const size_t n = monitors::GetActiveTeleportsInto(
        std::span<monitors::TeleportInfo>(tps, 16));
    // Обрабатываем только телепорты, которых не видели раньше.
    // Каждый новый телепорт врага рядом с маршрутом форсирует отход.
    bool tp_danger = false;
    for (size_t i = 0; i < n; ++i) {
      const monitors::TeleportInfo &tp = tps[i];
      if (Seen(seen_, seen_n_, tp))
        continue;
      if (!tp.hero || tp.Remaining() <= 0.0f)
        continue;
      if (tp.hero.Team() == me.Team())
        continue;
      const Vector here = me.Pos().ValueOr(Vector{});
      const Vector home = World::AlliedFountainPos(me);
      const float d = here.Dist2D(tp.end_pos) + home.Dist2D(tp.end_pos);
      if (d < here.Dist2D(home) + 1200.0f)
        tp_danger = true;
    }
    // Курсор — весь текущий список: повторный тик без новых событий молчит,
    // снятые записи забываются и не занимают seen-set.
    seen_n_ = n < 16 ? n : 16;
    for (size_t i = 0; i < seen_n_; ++i) {
      seen_[i] = SeenTp{tps[i].hero.Id().raw, tps[i].end_pos.x,
                        tps[i].end_pos.y};
    }

    const Vector home = World::AlliedFountainPos(me);
    const Vector here = me.Pos().ValueOr(Vector{});
    const map_aware::DangerField field = map_aware::PathDanger(here, home);
    if (field.score < 3.0f && !tp_danger)
      return;

    const float now = GameRules::GetGameTime();
    if (now - last_nudge_ < 1.0f)
      return;
    last_nudge_ = now;

    OrderEvent ev{};
    ev.order = OrderType::MoveToPosition;
    ev.issuer = me.Id();
    ev.target_pos =
        Vec3{field.safest.x, field.safest.y, field.safest.z};
    ev.queue = false;
    ev.is_from_script = true;
    low::EmitOrder(ev, (int32_t)Enum::OrderPriority::EscapeMove, 250);
  }
};

DOTA_SCRIPT(Sam63MapAware)
