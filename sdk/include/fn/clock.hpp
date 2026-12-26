#pragma once

// fn::GameTime / fn::Tick / fn::WallTime — три несмешиваемых часа (SAM-171,
// план v3 F-14/K-13/A-09). Общий язык разностей и сдвигов — fn::Duration
// из fn/units.hpp; у каждого часа своя точка, вычитание точек разных часов
// не компилируется ([SAM171-E01]).
//
//   GameTime — время матча по серверу (стоит на паузе, бывает отрицательным);
//   Tick     — номер серверного тика (kDefaultTickHz тиков в секунду);
//   WallTime — монотонные часы ОС, только профайлер/логи (не детерминизм).
//
// g.Now() -> GameTime и g.Tick() -> Tick зафиксированы концептом
// GameClockSource на уровне типов; подключение к контекстам — волна 2.
// Литералы s/ms/ticks живут в fn/units.hpp (B1-12) и делят с Tick один
// источник частоты kDefaultTickHz.

#include "fn/units.hpp"

#include <compare>
#include <cstdint>
#include <type_traits>

namespace fn {

struct GameClock {}; // Время матча (паузы останавливают часы)
struct TickClock {}; // Номера серверных тиков
struct EngineClock {}; // Время движка на клиенте (идёт на паузе)
struct WallClock {}; // Монотонные часы ОС (профайлер/логи, не детерминизм)

// Точка каких-либо часов: несёт вложенный тег Clock (Game/Tick/Wall).
template <typename T>
concept ClockPointLike = requires { typename T::Clock; };

namespace detail_clock {

// Округление секунд в целое число тиков (половина — от нуля, как в
// dota::Duration::ToTicks): одна реализация на Tick::FromDuration,
// GameTime::ToTick и Tick::operator+(Duration).
constexpr int32_t RoundToTicks(float seconds) noexcept {
  const float t = seconds * kDefaultTickHz;
  return static_cast<int32_t>(t >= 0.0f ? (t + 0.5f) : (t - 0.5f));
}

} // namespace detail_clock

struct Tick {
  using Clock = TickClock;
  using Point = Tick; // GameTime::Point-стиль: точка этих часов — сам тип

  int32_t count_ = 0;

  constexpr Tick() noexcept = default;
  constexpr explicit Tick(int32_t count) noexcept : count_(count) {}

  // What: номер тика голым числом (единственный явный выход из единицы).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  constexpr int32_t Count() const noexcept { return count_; }

  // What: тик в длительность через частоту тика хоста (30 тиков/с).
  // Low-level: чистое constexpr-умножение, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr Duration ToDuration() const noexcept {
    return Duration{static_cast<float>(count_) / kDefaultTickHz};
  }

  // What: длительность в тик с округлением до ближайшего (RoundToTicks).
  // Low-level: чистое constexpr-умножение, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  static constexpr Tick FromDuration(Duration d) noexcept {
    return Tick{detail_clock::RoundToTicks(d.Raw())};
  }

  constexpr Tick operator+(int32_t n) const noexcept { return Tick{count_ + n}; }
  constexpr Tick operator-(int32_t n) const noexcept { return Tick{count_ - n}; }
  constexpr Tick operator+(Duration d) const noexcept {
    return FromDuration(ToDuration() + d);
  }
  constexpr Tick operator-(Duration d) const noexcept {
    return FromDuration(ToDuration() - d);
  }
  constexpr Duration operator-(Tick o) const noexcept {
    return Duration{static_cast<float>(count_ - o.count_) / kDefaultTickHz};
  }
  constexpr Tick& operator+=(int32_t n) noexcept { count_ += n; return *this; }
  constexpr Tick& operator-=(int32_t n) noexcept { count_ -= n; return *this; }

  constexpr bool operator==(const Tick&) const = default;
  constexpr auto operator<=>(const Tick&) const = default;

  // Разность с точкой чужих часов: короткая [SAM171-E01] вместо каскада
  // overload-resolution. Концепт отсекает не-точки,
  // одноимённый нешаблонный operator- точнее для своих точек.
  template <ClockPointLike Other>
  constexpr Duration operator-(Other) const noexcept {
    static_assert(std::is_same_v<typename Other::Clock, Clock>,
                  "[SAM171-E01] Нельзя вычитать точки разных часов "
                  "(например GameTime::Point - WallTime::Point): у разности "
                  "нет смысла. Приведите обе точки к fn::Duration.");
    return Duration{};
  }
};

struct GameTime {
  using Clock = GameClock;
  using Point = GameTime; // GameTime::Point-стиль: точка этих часов — сам тип

  float seconds_ = 0.0f;

  constexpr GameTime() noexcept = default;
  constexpr explicit GameTime(float seconds) noexcept : seconds_(seconds) {}

  // What: секунды матча голым числом (единственный явный выход из единицы).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  constexpr float Seconds() const noexcept { return seconds_; }

  // What: точка из секунд матча (чтение GameRules_GetGameTime на стороне хоста).
  // Low-level: тонкая обёртка, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  static constexpr GameTime FromSeconds(float seconds) noexcept {
    return GameTime{seconds};
  }

  // What: точка в номер тика через частоту тика хоста (округление RoundToTicks).
  // Low-level: чистое constexpr-умножение, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr Tick ToTick() const noexcept {
    return Tick{detail_clock::RoundToTicks(seconds_)};
  }

  // What: номер тика в точку матча (тик k = k/30 с).
  // Low-level: чистое constexpr-деление, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  static constexpr GameTime FromTick(Tick t) noexcept {
    return GameTime{static_cast<float>(t.Count()) / kDefaultTickHz};
  }

  constexpr GameTime operator+(Duration d) const noexcept {
    return GameTime{seconds_ + d.Raw()};
  }
  constexpr GameTime operator-(Duration d) const noexcept {
    return GameTime{seconds_ - d.Raw()};
  }
  constexpr Duration operator-(GameTime o) const noexcept {
    return Duration{seconds_ - o.seconds_};
  }
  constexpr GameTime& operator+=(Duration d) noexcept {
    seconds_ += d.Raw();
    return *this;
  }
  constexpr GameTime& operator-=(Duration d) noexcept {
    seconds_ -= d.Raw();
    return *this;
  }

  constexpr bool operator==(const GameTime&) const = default;
  constexpr auto operator<=>(const GameTime&) const = default;

  // Разность с точкой чужих часов: короткая [SAM171-E01] вместо каскада
  // overload-resolution. Концепт отсекает не-точки,
  // одноимённый нешаблонный operator- точнее для своих точек.
  template <ClockPointLike Other>
  constexpr Duration operator-(Other) const noexcept {
    static_assert(std::is_same_v<typename Other::Clock, Clock>,
                  "[SAM171-E01] Нельзя вычитать точки разных часов "
                  "(например GameTime::Point - WallTime::Point): у разности "
                  "нет смысла. Приведите обе точки к fn::Duration.");
    return Duration{};
  }
};

struct EngineTime {
  using Clock = EngineClock;
  using Point = EngineTime; // GameTime::Point-стиль: точка этих часов — сам тип

  float seconds_ = 0.0f;

  constexpr EngineTime() noexcept = default;
  constexpr explicit EngineTime(float seconds) noexcept : seconds_(seconds) {}

  // What: секунды движка голым числом (идёт на паузе, в отличие от GameTime).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  constexpr float Seconds() const noexcept { return seconds_; }

  // What: точка из секунд движка (чтение Clock_GetEngineTime на стороне хоста).
  // Low-level: тонкая обёртка, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  static constexpr EngineTime FromSeconds(float seconds) noexcept {
    return EngineTime{seconds};
  }

  constexpr EngineTime operator+(Duration d) const noexcept {
    return EngineTime{seconds_ + d.Raw()};
  }
  constexpr EngineTime operator-(Duration d) const noexcept {
    return EngineTime{seconds_ - d.Raw()};
  }
  constexpr Duration operator-(EngineTime o) const noexcept {
    return Duration{seconds_ - o.seconds_};
  }
  constexpr EngineTime& operator+=(Duration d) noexcept {
    seconds_ += d.Raw();
    return *this;
  }
  constexpr EngineTime& operator-=(Duration d) noexcept {
    seconds_ -= d.Raw();
    return *this;
  }

  constexpr bool operator==(const EngineTime&) const = default;
  constexpr auto operator<=>(const EngineTime&) const = default;

  // Разность с точкой чужих часов: короткая [SAM171-E01] вместо каскада
  // overload-resolution. Концепт отсекает не-точки,
  // одноимённый нешаблонный operator- точнее для своих точек.
  template <ClockPointLike Other>
  constexpr Duration operator-(Other) const noexcept {
    static_assert(std::is_same_v<typename Other::Clock, Clock>,
                  "[SAM171-E01] Нельзя вычитать точки разных часов "
                  "(например GameTime::Point - WallTime::Point): у разности "
                  "нет смысла. Приведите обе точки к fn::Duration.");
    return Duration{};
  }
};

struct WallTime {
  using Clock = WallClock;
  using Point = WallTime; // GameTime::Point-стиль: точка этих часов — сам тип

  double seconds_ = 0.0;

  constexpr WallTime() noexcept = default;
  constexpr explicit WallTime(double seconds) noexcept : seconds_(seconds) {}

  // What: секунды монотонных часов ОС (только профайлер/логи, не детерминизм).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any (обычно поток профайлера/логов); constant-evaluated.
  constexpr double Seconds() const noexcept { return seconds_; }

  // What: точка из секунд монотонных часов ОС (чтение NanoTime на стороне хоста).
  // Low-level: тонкая обёртка, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any (обычно поток профайлера/логов); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  static constexpr WallTime FromSeconds(double seconds) noexcept {
    return WallTime{seconds};
  }

  constexpr WallTime operator+(Duration d) const noexcept {
    return WallTime{seconds_ + static_cast<double>(d.Raw())};
  }
  constexpr WallTime operator-(Duration d) const noexcept {
    return WallTime{seconds_ - static_cast<double>(d.Raw())};
  }
  constexpr Duration operator-(WallTime o) const noexcept {
    return Duration{static_cast<float>(seconds_ - o.seconds_)};
  }
  constexpr WallTime& operator+=(Duration d) noexcept {
    seconds_ += static_cast<double>(d.Raw());
    return *this;
  }
  constexpr WallTime& operator-=(Duration d) noexcept {
    seconds_ -= static_cast<double>(d.Raw());
    return *this;
  }

  constexpr bool operator==(const WallTime&) const = default;
  constexpr auto operator<=>(const WallTime&) const = default;

  // Разность с точкой чужих часов: короткая [SAM171-E01] вместо каскада
  // overload-resolution. Концепт отсекает не-точки,
  // одноимённый нешаблонный operator- точнее для своих точек.
  template <ClockPointLike Other>
  constexpr Duration operator-(Other) const noexcept {
    static_assert(std::is_same_v<typename Other::Clock, Clock>,
                  "[SAM171-E01] Нельзя вычитать точки разных часов "
                  "(например GameTime::Point - WallTime::Point): у разности "
                  "нет смысла. Приведите обе точки к fn::Duration.");
    return Duration{};
  }
};

// Контракт источника часов для волны 2: контекст отдаёт GameTime из Now()
// и Tick из Tick() (имена по тексту SAM-171, не TickNo() из черновика A-09).
template <typename G>
concept GameClockSource = requires(const G& g) {
  { g.Now() } -> std::same_as<GameTime>;
  { g.Tick() } -> std::same_as<Tick>;
};

namespace clock_checks {
// Проверки без фигурных скобок в строках: api_docs-парсер видит static_assert
// первым словом и пропускает строку целиком (как в fn::unit_checks).
// Нулевая цена в .obj: типы — тривиально копируемые value-типы без vtable.
static_assert(sizeof(GameTime) == 4);
static_assert(sizeof(Tick) == 4);
static_assert(sizeof(EngineTime) == 4);
static_assert(sizeof(WallTime) == 8);
static_assert(std::is_trivially_copyable_v<GameTime>);
static_assert(std::is_trivially_copyable_v<Tick>);
static_assert(std::is_trivially_copyable_v<EngineTime>);
static_assert(std::is_trivially_copyable_v<WallTime>);
// Арифметика внутри своих часов и переводы тик<->секунды (30 тиков/с).
constexpr Tick kTick90{90};
constexpr Tick kTick30{30};
constexpr EngineTime kEng5{5.0f};
constexpr EngineTime kEng2{2.0f};
constexpr GameTime kGame3{3.0f};
constexpr GameTime kGame1{1.0f};
constexpr WallTime kWall10{10.0};
constexpr WallTime kWall7{7.0};
constexpr Duration kDur3{3.0f};
constexpr Duration kDur2{2.0f};
static_assert(kTick90.ToDuration().Raw() > 2.999f);
static_assert(kTick90.ToDuration().Raw() < 3.001f);
static_assert(Tick::FromDuration(kDur3).Count() == 90);
static_assert((kTick90 - kTick30).Raw() > 1.999f);
static_assert(GameTime::FromTick(kTick90).Seconds() > 2.999f);
static_assert(kGame3.ToTick().Count() == 90);
static_assert((kGame3 - kGame1) == kDur2);
static_assert((kWall10 - kWall7) == kDur3);
static_assert((kEng5 - kEng2) == kDur3);
static_assert(EngineTime::FromSeconds(2.0f).Seconds() == 2.0f);
// Концепт проверяется на минимальном источнике в detail (подключение — волна 2).
} // namespace clock_checks

namespace detail_clock {
struct StubClock {
  constexpr GameTime Now() const noexcept { return GameTime{}; }
  constexpr ::fn::Tick Tick() const noexcept { return ::fn::Tick{}; }
};
static_assert(GameClockSource<StubClock>);
} // namespace detail_clock

} // namespace fn
