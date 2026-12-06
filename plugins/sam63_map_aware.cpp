// SAM-63 эталон (в): map-awareness с backpressure-подписками.
//
// Только публичный SDK. Backpressure: телепорты читаются в caller-буфер
// (Into, без shared static), курсор last_seen не даёт обработать одно
// событие дважды; тяжёлых аллокаций нет, выдача — low::EmitOrder напрямую.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63MapAware {
  uint64_t tp_cursor_ = 0;
  float last_nudge_ = -1e9f;

public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;

    monitors::TeleportInfo tps[16]{};
    const size_t n = monitors::GetActiveTeleportsInto(
        std::span<monitors::TeleportInfo>(tps, 16));
    // Backpressure-курсор: обрабатываем только хвост новее курсора.
    // Каждый новый телепорт врага рядом с маршрутом форсирует отход.
    const size_t from =
        tp_cursor_ < n ? static_cast<size_t>(tp_cursor_) : n;
    bool tp_danger = false;
    for (size_t i = from; i < n; ++i) {
      const monitors::TeleportInfo &tp = tps[i];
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
    tp_cursor_ = n;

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
