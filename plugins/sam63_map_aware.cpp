// SAM-63 эталон (в): map-awareness с backpressure-подписками.
//
// Только публичный SDK. Push: хост доставляет OnTeleportChanged
// (AutoWire декодирует Abi-wire в домен на границе). Poll-сторона: хвост
// телепортов читается в caller-буфер (Into, без shared static) и кладётся
// в тот же буфер — в тестах harness дёргает только OnUpdate, поэтому обе
// стороны кормят один EventBuffer. Backpressure: fn::exec::EventBuffer
// (bounded, DropOldest) — это `.buffer(N, policy)` из exec-доков;
// `.subscribe` — цикл drain в OnUpdate: каждое событие обрабатывается
// ровно один раз. Дедуп повторных доставок (push + poll видят один
// телепорт) — identity seen-set (герой + точка выхода), сдвиг индексов
// хвоста его не обманывает. Тяжёлых аллокаций нет, решение — сендером
// в fn::Scope (inline-sync), выдача — low::EmitOrder напрямую.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63MapAware {
  // Сэмпл телепорта для буфера: POD, nothrow-перемещаемый.
  struct TpSample {
    uint64_t hero_raw = 0;
    Vector end_pos{};
    float end_game = 0.0f;
  };
  // Backpressure seen-set: идентичность телепорта (герой + точка выхода),
  // а не индекс хвоста. Снятие телепорта сдвигает индексы: новый телепорт
  // мог оказаться на индексе < курсора и быть пропущенным навсегда.
  struct SeenTp {
    uint64_t hero_raw = 0;
    float x = 0.0f;
    float y = 0.0f;
  };
  fn::exec::EventBuffer<TpSample> buf_{16, fn::exec::Overflow::DropOldest};
  fn::Scope scope_{};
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

  void MarkSeen(const monitors::TeleportInfo &tp) noexcept {
    if (seen_n_ >= 16) {
      for (size_t i = 1; i < 16; ++i)
        seen_[i - 1] = seen_[i];
      seen_n_ = 15;
    }
    seen_[seen_n_++] =
        SeenTp{tp.hero.Id().raw, tp.end_pos.x, tp.end_pos.y};
  }

  void PushTeleport(const monitors::TeleportInfo &tp) noexcept {
    if (!tp.hero)
      return;
    if (Seen(seen_, seen_n_, tp))
      return;
    if (tp.Remaining() <= 0.0f)
      return;
    MarkSeen(tp);
    // Backpressure на Push: полный буфер дропает старейшее (политика
    // DropOldest); счётчик потерь — buf_.Dropped(). OOM буфера (Push false)
    // бывает только без квоты — тогда событие пропускаем, тик молчит.
    buf_.Push(TpSample{tp.hero.Id().raw, tp.end_pos, tp.end_game_time});
  }

  // Потребитель подписки: свежий остаток + вражеский герой + маршрут.
  static bool ConsumeSample(const TpSample &s, CHero me, const Vector &here,
                            const Vector &home) noexcept {
    const CEntity hero{Handle{s.hero_raw}};
    if (!hero || hero.Team() == me.Team())
      return false;
    const float now = GameRules::GetGameTime();
    if (s.end_game - now <= 0.0f)
      return false;
    const float d = here.Dist2D(s.end_pos) + home.Dist2D(s.end_pos);
    return d < here.Dist2D(home) + 1200.0f;
  }

  void EmitNudge(CHero me, const map_aware::DangerField &field) noexcept {
    OrderEvent ev{};
    ev.order = OrderType::MoveToPosition;
    ev.issuer = me.Id();
    ev.target_pos =
        Vec3{field.safest.x, field.safest.y, field.safest.z};
    ev.queue = false;
    ev.is_from_script = true;
    low::EmitOrder(ev, (int32_t)Enum::OrderPriority::EscapeMove, 250);
  }

public:
  void OnUnload() { scope_.Clear(); }

  // Push-сторона подписки (живая игра): декодированный домен с границы.
  void OnTeleportChanged(const monitors::TeleportInfo &tp, bool started) {
    if (!started)
      return;
    PushTeleport(tp);
  }

  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;

    const Vector here = me.Pos().ValueOr(Vector{});
    const Vector home = World::AlliedFountainPos(me);

    // Poll-сторона подписки: хвост хоста — в caller-буфер, новинки — в тот
    // же EventBuffer (дедуп через seen-set выше).
    monitors::TeleportInfo tps[16]{};
    const size_t n = monitors::GetActiveTeleportsInto(
        std::span<monitors::TeleportInfo>(tps, 16));
    for (size_t i = 0; i < n; ++i)
      PushTeleport(tps[i]);

    // Subscribe-цикл: drain буфера, каждое событие — ровно один раз.
    bool tp_danger = false;
    TpSample s{};
    while (buf_.Pop(s)) {
      if (ConsumeSample(s, me, here, home))
        tp_danger = true;
    }

    const map_aware::DangerField field = map_aware::PathDanger(here, home);
    if (field.score < 3.0f && !tp_danger)
      return;

    const float now = GameRules::GetGameTime();
    if (now - last_nudge_ < 1.0f)
      return;
    last_nudge_ = now;

    // Решение — сендером в scope (inline-sync: завершается в Spawn).
    auto emit = fn::exec::Just() | fn::exec::Then([this, me, field]() noexcept {
                  EmitNudge(me, field);
                });
    if (!scope_.Spawn(std::move(emit)))
      EmitNudge(me, field);
    scope_.Clear();
  }
};

DOTA_SCRIPT(Sam63MapAware)
