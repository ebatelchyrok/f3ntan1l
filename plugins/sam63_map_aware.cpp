// SAM-63 эталон (в): map-awareness через push-подписки с backpressure.
//
// Только публичный SDK. Телепорты приходят push-подпиской OnTeleportChanged
// (а не polling GetActiveTeleportsInto + seen-set): старт/конец складывается
// в ограниченный кольцевой буфер с коалесцированием по герою. Backpressure —
// явная политика: cap 16, переполнение — drop-oldest, дубли схлопываются,
// истёкшие дропаются в тике. Скоринг — сендер-конвейером Just|Then
// (SyncWait, без shared static), выдача — low::EmitOrder напрямую.

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63MapAware {
  // Backpressure-буфер: ограниченный (cap 16), коалесцирование по герою,
  // завершённые (started=false) снимают запись сразу в подписке.
  struct PendingTp {
    CHero hero{};
    float x = 0.0f;
    float y = 0.0f;
    float end_game = 0.0f;
    bool live = false;
  };
  PendingTp pending_[16]{};
  float last_nudge_ = -1e9f;

  void Upsert(const monitors::TeleportInfo& tp) noexcept {
    for (auto& s : pending_) {
      if (s.live && s.hero.Id() == tp.hero.Id()) {
        s.x = tp.end_pos.x;
        s.y = tp.end_pos.y;
        s.end_game = tp.end_game_time;
        return;
      }
    }
    for (auto& s : pending_) {
      if (!s.live) {
        s.hero = tp.hero;
        s.x = tp.end_pos.x;
        s.y = tp.end_pos.y;
        s.end_game = tp.end_game_time;
        s.live = true;
        return;
      }
    }
    // Переполнение: drop-oldest (слот 0 — самый старый), сдвиг влево.
    for (size_t i = 1; i < 16; ++i)
      pending_[i - 1] = pending_[i];
    pending_[15].hero = tp.hero;
    pending_[15].x = tp.end_pos.x;
    pending_[15].y = tp.end_pos.y;
    pending_[15].end_game = tp.end_game_time;
    pending_[15].live = true;
  }

  void Remove(CHero hero) noexcept {
    for (auto& s : pending_) {
      if (s.live && s.hero.Id() == hero.Id())
        s.live = false;
    }
  }

public:
  // Push-подписка: телепорт пришёл сам, тик его не опрашивает.
  void OnTeleportChanged(const monitors::TeleportInfo& tp, bool started) {
    if (!tp.hero)
      return;
    if (started)
      Upsert(tp);
    else
      Remove(tp.hero);
  }

  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;

    const float now = GameRules::GetGameTime();
    // Асинхронность — сендером: скоринг висящих телепортов собирается
    // конвейером Just|Then (тот же пул, что у .par()), результат —
    // синхронно через SyncWait, без shared static.
    auto res = fn::exec::SyncWait(fn::exec::Just() | fn::exec::Then([&] {
                 bool danger = false;
                 const Vector here = me.Pos().ValueOr(Vector{});
                 const Vector home = World::AlliedFountainPos(me);
                 const float base = here.Dist2D(home);
                 for (const auto& s : pending_) {
                   if (!s.live || !s.hero || !me.IsEnemy(s.hero))
                     continue;
                   if (s.end_game - now <= 0.0f)
                     continue; // истёк — тихий дроп, слот чистится ниже
                   const Vector end{s.x, s.y, here.z};
                   if (here.Dist2D(end) + home.Dist2D(end) <
                       base + 1200.0f)
                     danger = true;
                 }
                 return danger;
               }));
    if (!res.IsOk())
      return;
    // Истёкшие записи больше не висят: чистка в тике, не в подписке.
    for (auto& s : pending_) {
      if (s.live && s.end_game - now <= 0.0f)
        s.live = false;
    }
    if (!res.Value())
      return;

    const Vector home = World::AlliedFountainPos(me);
    const Vector here = me.Pos().ValueOr(Vector{});
    const map_aware::DangerField field = map_aware::PathDanger(here, home);
    if (field.score < 3.0f)
      return;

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
