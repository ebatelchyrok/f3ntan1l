#pragma once

// dota/timers.hpp — игровые таймеры матча одной точкой (SAM-205, план v3 A-09).
//
// Руны, ночь, Рошан, аванпосты, лотосы, тормент: `g.Timers().Next<Tag>()`.
// Теги без committed-источника данных (аванпост, тормент) возвращают
// Duration{-1} — тот же sentinel «неизвестно», что у damage::TimeToKill, —
// вместо выдуманных таймингов патча.

#include "dota/monitors.hpp"
#include "dota/query.hpp"

#include <type_traits>

namespace dota::timers {

struct PowerRune {};
struct BountyRune {};
struct WisdomRune {};
struct Lotus {};
struct Night {};
struct Day {};
struct Roshan {};
struct Outpost {};
struct Tormentor {};

namespace detail_timers {

// What: метка неподдерживаемого тега для Next<Tag>: неизвестный тег обязан
// ломать сборку, а не молча возвращать sentinel (опечатка в Tag видна сразу).
// Low-level: чистая compile-time константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
template <typename>
struct UnsupportedTimerTag : std::false_type {};

// Границы суток и длина цикла в секундах: день — TimeOfDay
// [kDayStartFrac, kDayEndFrac), полный цикл — kDayCycleSec. Имена вместо
// голых литералов (zero-magic: как kPowerPeriodSec в query.hpp).
inline constexpr float kDayStartFrac = 0.25f;
inline constexpr float kDayEndFrac = 0.75f;
inline constexpr float kDayCycleSec = 600.0f;

// What: день ли сейчас по часам суток (TimeOfDay, а не IsDaytime: ульт
// Night Stalker зажигает IsNighttime днём, TimeOfDay не меняется, и
// UntilNight/UntilDay никогда не ноль одновременно).
// Low-level: сравнение с kDayStartFrac/kDayEndFrac, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any.
inline bool IsDayByClock(float tod) noexcept {
  return tod >= kDayStartFrac && tod < kDayEndFrac;
}

// What: время до ближайшей границы ночи (0 — ночь уже идёт по часам суток).
// Low-level: GameRules_GetTimeOfDay + арифметика kDayCycleSec-цикла.
// Cost: один верб; без аллокаций.
// Thread: game thread.
inline Duration UntilNight() noexcept {
  const float tod = GameRules::TimeOfDay();
  if (!IsDayByClock(tod))
    return Duration{0.0f};
  const float frac = kDayEndFrac - tod;
  return Duration{frac > 0.0f ? frac * kDayCycleSec : 0.0f};
}

// What: время до ближайшей границы дня (0 — день уже идёт по часам суток).
// Low-level: GameRules_GetTimeOfDay + арифметика kDayCycleSec-цикла.
// Cost: один верб; без аллокаций.
// Thread: game thread.
inline Duration UntilDay() noexcept {
  const float tod = GameRules::TimeOfDay();
  if (IsDayByClock(tod))
    return Duration{0.0f};
  const float frac = tod < kDayStartFrac ? (kDayStartFrac - tod)
                                         : (1.0f + kDayStartFrac - tod);
  return Duration{frac > 0.0f ? frac * kDayCycleSec : 0.0f};
}

// What: время до возрождения Рошана (0 — жив сейчас).
// Low-level: monitors::GetRoshanStatus (min_respawn_time) + GetGameTime.
// Cost: до двух вербов; без аллокаций.
// Thread: game thread.
inline Duration UntilRoshan() noexcept {
  const monitors::RoshanStatus st = monitors::GetRoshanStatus();
  if (st.is_alive)
    return Duration{0.0f};
  if (st.min_respawn_time <= 0.0f)
    return Duration{-1.0f};
  const float now = GameRules::GetGameTime();
  const float rem = st.min_respawn_time - now;
  return Duration{rem > 0.0f ? rem : 0.0f};
}

} // namespace detail_timers

struct Timers {
  // What: обратный отсчёт до события матча по тегу (руна, ночь, Рошан, ...).
  // Duration{-1} — нет committed-источника (аванпост, тормент) или время
  // неизвестно; 0 — событие активно сейчас.
  // Low-level: GameRules::Next*In / TimeOfDay / monitors::GetRoshanStatus.
  // Cost: до двух вербов; без аллокаций и блокировок.
  // Thread: game thread, любая фаза чтения сущностей.
  // Unit: Duration (тип возврата)
  // Thread level: Game
  // Phase: game thread, любая фаза чтения сущностей.
  // Price: Cheap — до двух вербов; без аллокаций и блокировок.
  // Source: —
  // Since: —
  template <typename Tag> Duration Next() const noexcept {
    if constexpr (std::is_same_v<Tag, PowerRune>)
      return GameRules::NextPowerRuneIn();
    else if constexpr (std::is_same_v<Tag, BountyRune>)
      return GameRules::NextBountyRuneIn();
    else if constexpr (std::is_same_v<Tag, WisdomRune>)
      return GameRules::NextWisdomIn();
    else if constexpr (std::is_same_v<Tag, Lotus>)
      return GameRules::NextLotusIn();
    else if constexpr (std::is_same_v<Tag, Night>)
      return detail_timers::UntilNight();
    else if constexpr (std::is_same_v<Tag, Day>)
      return detail_timers::UntilDay();
    else if constexpr (std::is_same_v<Tag, Roshan>)
      return detail_timers::UntilRoshan();
    else if constexpr (std::is_same_v<Tag, Outpost> ||
                       std::is_same_v<Tag, Tormentor>)
      // Теги без committed-источника: аванпост/тормент возвращают sentinel
      // «неизвестно» вместо выдуманных таймингов патча.
      return Duration{-1.0f};
    else {
      static_assert(detail_timers::UnsupportedTimerTag<Tag>::value,
                    "[SAM205-E03] dota::timers::Timers::Next: unsupported tag");
      return Duration{-1.0f};
    }
  }
};

} // namespace dota::timers
