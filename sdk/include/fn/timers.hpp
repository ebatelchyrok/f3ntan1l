#pragma once

// fn::timers — таймеры как объекты ядра на общем колесе (plan_v3 K-13, SAM-179).
//
// Все таймеры живут в хосте на одном колесе (TickWheel под тики, по
// NanosWheel под каждые ns-часы — одна общая четвёрка на всех плагинов,
// не колесо на плагин). Таймер привязан к плагину (owner-токен) и к часам;
// колбэк срабатывает на игровом тике. Выгрузка закрывает все таймеры
// владельца (CloseOwner), поэтому висячий колбэк невозможен по построению.
//
// Часы смешивать нельзя на уровне типов: точка GameTime едет только в
// After(GameTime), точка Tick — только в After(Tick) и так далее; задержка
// Duration без точки требует явных часов (AfterGame/AfterEngine/AfterWall).

#include "dota/detail/abi_autogen.hpp"
#include "fn/clock.hpp"
#include "fn/units.hpp"

#include <cstdint>

namespace fn::timers {

// What: часы таймера (K-13: четыре вида, пауза останавливает Game/Tick).
// Low-level: чистый enum, маппинг на ядерные базы времени.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class ClockKind : uint8_t {
  Game = 0,  // время матча (стоит на паузе)
  Tick = 1,  // номер серверного тика
  Engine = 2, // время движка на клиенте (идёт на паузе)
  Wall = 3,  // монотонные часы ОС
};

// What: предел ожидания ARM (ядро режет бесконечные и нулевые задержки).
// Low-level: чистые константы, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
inline constexpr uint64_t kMaxTimerDelayNs = 86400ULL * 1000000000ULL;
inline constexpr uint64_t kMaxTimerPeriodNs = 86400ULL * 1000000000ULL;
inline constexpr uint64_t kMaxTimerDelayTicks = 30ULL * 86400ULL;

// What: уровень, на котором срабатывает колбэк (K-13).
// Low-level: чистый enum, едет младшим байтом верба Timer_Arm.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class FireLevel : uint8_t {
  Game = 0,  // на игровом тике, в BeginTick (детерминизм, порядок тика)
  Worker = 1, // в пуле задач хоста (тяжёлое, вне игрового потока)
};

// What: ручка ядерного таймера (invalidate-on-close, не индекс колеса).
// Low-level: тонкая обёртка id верба Timer_Arm (0 = отказ/пусто).
// Cost: 8 байт; отписка — один верб Timer_Cancel.
// Thread: arm/cancel — любой поток; колбэк — игровой тик.
struct Timer {
  uint64_t id_ = 0;

  constexpr Timer() noexcept = default;
  constexpr explicit Timer(uint64_t id) noexcept : id_(id) {}

  // What: жив ли таймер (был создан и ещё не сработал/отменён).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: любой поток.
  constexpr bool Alive() const noexcept { return id_ != 0; }
  constexpr explicit operator bool() const noexcept { return Alive(); }

  // What: отметить ручку мёртвой без верба (свой one-shot уже сработал).
  // Low-level: запись поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr void Invalidate() noexcept { id_ = 0; }

  // What: отменить таймер (повторная отмена — no-op, true).
  // Low-level: один верб Timer_Cancel (ядро идемпотентно: нет id = true).
  // Cost: O(1) в ядерной таблице.
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(1) в ядерной таблице.
  // Source: —
  // Since: —
  bool Cancel() noexcept {
    if (id_ == 0)
      return true;
    const bool ok =
        dota::detail::g_Api && dota::detail::g_Api->Timer_Cancel &&
        dota::detail::g_Api->Timer_Cancel(id_);
    if (ok)
      id_ = 0;
    return ok;
  }
};

// What: поставить одно-shot срабатывание на точку часов (тип точки = часы).
// Low-level: один верб Timer_Arm (задержка = точка минус сейчас, минимум 1).
// Cost: O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
// Source: —
// Since: —
inline Timer After(GameTime at, void (*fn)(void *ctx), void *ctx,
                   uint64_t owner = dota::detail::g_PluginOwnerToken,
                   FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const float now =
      dota::detail::g_Api->GameRules_GetGameTime
          ? dota::detail::g_Api->GameRules_GetGameTime()
          : 0.0f;
  float dt = at.Seconds() - now;
  if (!(dt > 0.0f))
    dt = 1.0f / kDefaultTickHz;
  const uint64_t ns = static_cast<uint64_t>(static_cast<double>(dt) * 1e9);
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Game), ns, 0, fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: поставить одно-shot срабатывание на тик (тип точки = часы Tick).
// Low-level: один верб Timer_Arm (задержка — в тиках, минимум 1).
// Cost: O(1) в колесе; срабатывает на тике BeginTick.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе; срабатывает на тике BeginTick.
// Source: —
// Since: —
inline Timer After(Tick at, void (*fn)(void *ctx), void *ctx,
                   uint64_t owner = dota::detail::g_PluginOwnerToken,
                   FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const uint32_t now =
      dota::detail::g_Api->GameRules_GetTick
          ? dota::detail::g_Api->GameRules_GetTick()
          : 0;
  const int32_t now_s = static_cast<int32_t>(now);
  int32_t dt = at.Count() - now_s;
  if (dt < 1)
    dt = 1;
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Tick), static_cast<uint64_t>(dt), 0, fn,
      ctx, owner, static_cast<uint8_t>(level))};
}

// What: поставить одно-shot срабатывание на точку движка.
// Low-level: один верб Timer_Arm (задержка = точка минус сейчас, минимум тик).
// Cost: O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
// Source: —
// Since: —
inline Timer After(EngineTime at, void (*fn)(void *ctx), void *ctx,
                   uint64_t owner = dota::detail::g_PluginOwnerToken,
                   FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const float now =
      dota::detail::g_Api->Clock_GetEngineTime
          ? dota::detail::g_Api->Clock_GetEngineTime()
          : 0.0f;
  float dt = at.Seconds() - now;
  if (!(dt > 0.0f))
    dt = 1.0f / kDefaultTickHz;
  const uint64_t ns = static_cast<uint64_t>(static_cast<double>(dt) * 1e9);
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Engine), ns, 0, fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: поставить одно-shot срабатывание на точку монотонных часов.
// Low-level: один верб Timer_Arm (задержка = точка минус сейчас, минимум тик).
// Cost: O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
// Source: —
// Since: —
inline Timer After(WallTime at, void (*fn)(void *ctx), void *ctx,
                   uint64_t owner = dota::detail::g_PluginOwnerToken,
                   FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const double now =
      dota::detail::g_Api->Clock_GetRealTime
          ? static_cast<double>(dota::detail::g_Api->Clock_GetRealTime())
          : 0.0;
  double dt = at.Seconds() - now;
  if (!(dt > 0.0))
    dt = 1.0 / static_cast<double>(kDefaultTickHz);
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Wall),
      static_cast<uint64_t>(dt * 1e9), 0, fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: задержка на игровых часах (точка = сейчас + d).
// Low-level: After(GameTime) поверх GameRules_GetGameTime.
// Cost: O(1) в колесе.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе.
// Source: —
// Since: —
inline Timer AfterGame(Duration d, void (*fn)(void *ctx), void *ctx,
                       uint64_t owner = dota::detail::g_PluginOwnerToken,
                       FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const float now =
      dota::detail::g_Api->GameRules_GetGameTime
          ? dota::detail::g_Api->GameRules_GetGameTime()
          : 0.0f;
  return After(GameTime::FromSeconds(now + d.Raw()), fn, ctx, owner, level);
}

// What: периодический таймер на игровых часах (первое срабатывание через d).
// Low-level: один верб Timer_Arm с периодом; остановка — Cancel/выгрузка.
// Cost: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Source: —
// Since: —
inline Timer EveryGame(Duration d, void (*fn)(void *ctx), void *ctx,
                       uint64_t owner = dota::detail::g_PluginOwnerToken,
                       FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  float sec = d.Raw();
  if (!(sec > 0.0f))
    sec = 1.0f / kDefaultTickHz;
  const uint64_t ns = static_cast<uint64_t>(static_cast<double>(sec) * 1e9);
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Game), ns, ns, fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: задержка в тиках (точка = сейчас + d).
// Low-level: Timer_Arm на шкале Tick (минимум 1 тик).
// Cost: O(1) в колесе.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе.
// Source: —
// Since: —
inline Timer AfterTick(Duration d, void (*fn)(void *ctx), void *ctx,
                       uint64_t owner = dota::detail::g_PluginOwnerToken,
                       FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const uint32_t now =
      dota::detail::g_Api->GameRules_GetTick
          ? dota::detail::g_Api->GameRules_GetTick()
          : 0;
  return After(Tick{static_cast<int32_t>(now) + Tick::FromDuration(d).Count()},
               fn, ctx, owner, level);
}

// What: задержка на часах движка (точка = сейчас + d).
// Low-level: Timer_Arm на шкале Engine (идёт на паузе).
// Cost: O(1) в колесе.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе.
// Source: —
// Since: —
inline Timer AfterEngine(Duration d, void (*fn)(void *ctx), void *ctx,
                         uint64_t owner = dota::detail::g_PluginOwnerToken,
                         FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const float now =
      dota::detail::g_Api->Clock_GetEngineTime
          ? dota::detail::g_Api->Clock_GetEngineTime()
          : 0.0f;
  return After(EngineTime::FromSeconds(now + d.Raw()), fn, ctx, owner, level);
}

// What: задержка на монотонных часах (точка = сейчас + d).
// Low-level: Timer_Arm на шкале Wall.
// Cost: O(1) в колесе.
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) в колесе.
// Source: —
// Since: —
inline Timer AfterWall(Duration d, void (*fn)(void *ctx), void *ctx,
                       uint64_t owner = dota::detail::g_PluginOwnerToken,
                       FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  const double now =
      dota::detail::g_Api->Clock_GetRealTime
          ? static_cast<double>(dota::detail::g_Api->Clock_GetRealTime())
          : 0.0;
  return After(WallTime::FromSeconds(now + d.Raw()), fn, ctx, owner, level);
}

// What: периодический таймер на тиках (первое срабатывание через d).
// Low-level: один верб Timer_Arm с периодом в тиках.
// Cost: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Source: —
// Since: —
inline Timer EveryTick(Duration d, void (*fn)(void *ctx), void *ctx,
                       uint64_t owner = dota::detail::g_PluginOwnerToken,
                       FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  int32_t ticks = Tick::FromDuration(d).Count();
  if (ticks < 1)
    ticks = 1;
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Tick), static_cast<uint64_t>(ticks),
      static_cast<uint64_t>(ticks), fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: периодический таймер на часах движка (первое срабатывание через d).
// Low-level: один верб Timer_Arm с периодом в наносекундах.
// Cost: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Source: —
// Since: —
inline Timer EveryEngine(Duration d, void (*fn)(void *ctx), void *ctx,
                         uint64_t owner = dota::detail::g_PluginOwnerToken,
                         FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  float sec = d.Raw();
  if (!(sec > 0.0f))
    sec = 1.0f / kDefaultTickHz;
  const uint64_t ns = static_cast<uint64_t>(static_cast<double>(sec) * 1e9);
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Engine), ns, ns, fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: периодический таймер на монотонных часах (первое через d).
// Low-level: один верб Timer_Arm с периодом в наносекундах.
// Cost: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Thread: любой поток; колбэк — уровень level.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) на срабатывание; дрейф не копится (от огневого штампа).
// Source: —
// Since: —
inline Timer EveryWall(Duration d, void (*fn)(void *ctx), void *ctx,
                       uint64_t owner = dota::detail::g_PluginOwnerToken,
                       FireLevel level = FireLevel::Game) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_Arm || !fn)
    return Timer{};
  float sec = d.Raw();
  if (!(sec > 0.0f))
    sec = 1.0f / kDefaultTickHz;
  const uint64_t ns = static_cast<uint64_t>(static_cast<double>(sec) * 1e9);
  return Timer{dota::detail::g_Api->Timer_Arm(
      static_cast<uint8_t>(ClockKind::Wall), ns, ns, fn, ctx, owner,
      static_cast<uint8_t>(level))};
}

// What: отменить все таймеры владельца (аварийный/тестовый путь выгрузки).
// Low-level: один верб Timer_CancelByOwner.
// Cost: O(n) отменённых.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(n) отменённых.
// Source: —
// Since: —
inline uint32_t CancelByOwner(uint64_t owner) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_CancelByOwner)
    return 0;
  return dota::detail::g_Api->Timer_CancelByOwner(owner);
}

// What: число живых таймеров владельца (гейт выгрузки: после unload — 0).
// Low-level: один верб Timer_AliveCount.
// Cost: O(1) счётчик реестра.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1) счётчик реестра.
// Source: —
// Since: —
inline uint32_t AliveCount(uint64_t owner) noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Timer_AliveCount)
    return 0;
  return dota::detail::g_Api->Timer_AliveCount(owner);
}

} // namespace fn::timers
