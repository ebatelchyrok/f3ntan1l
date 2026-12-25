#pragma once

// fn::Refined<T, Pred> — значение с проверяемым при создании предикатом.
//
//   using Level = fn::Refined<int32_t, fn::Range<1, 30>>;
//   auto lvl = Level::Make(25);          // fn::Result<Level, RefineFault>
//   constexpr auto kLvl = Level::MakeChecked<25>(); // вне диапазона — [SAM166-E30]
//
// Рантайм-путь возвращает Err (никаких исключений), литеральный путь
// проверяется при компиляции через static_assert в MakeChecked.

#include "fn/result_core.hpp"

#include <cstdint>
#include <type_traits>

namespace fn {

// Предикат диапазона как NTTP: Range<0, 100> для float, Range<1, 30> для int.
template <auto Lo, auto Hi>
struct Range {
  constexpr bool operator()(auto v) const noexcept { return v >= Lo && v <= Hi; }
};

// Единственная ошибка уточнённого типа: значение вне диапазона предиката.
enum class RefineFault : uint8_t { OutOfRange = 0 };

template <typename T, typename Pred>
struct Refined {
  // Дефолтного конструктора нет сознательно: T{} (например 0 для Level
  // с Range<1, 30>) обычно вне предиката, единственный путь создания —
  // проверяемые Make (рантайм, Err) и MakeChecked (компиляция, [SAM166-E30]).

  // What: проверяемое создание; вне диапазона предиката — Err(OutOfRange).
  // Low-level: чистый предикат + Result, ни во что не lowers.
  // Cost: 0 байт в .obj сверх Result; предикат инлайнится.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj сверх Result; предикат инлайнится.
  // Source: —
  // Since: —
  static Result<Refined, RefineFault> Make(T v) noexcept {
    return Pred{}(v) ? Result<Refined, RefineFault>::Ok(Refined{v})
                     : Result<Refined, RefineFault>::Err(RefineFault::OutOfRange);
  }

  // What: создание с проверкой при компиляции; вне диапазона — [SAM166-E30].
  // Low-level: static_assert над предикатом, ни во что не lowers.
  // Cost: только время компиляции; в .obj попадает готовое значение.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: только время компиляции; в .obj попадает готовое значение.
  // Source: —
  // Since: —
  template <auto V>
  static constexpr Refined MakeChecked() noexcept {
    static_assert(Pred{}(static_cast<T>(V)),
                  "[SAM166-E30] fn::Refined вне диапазона: значение не "
                  "удовлетворяет предикату. Используйте значение внутри "
                  "диапазона или рантайм-проверку Make (возвращает Err).");
    return Refined{static_cast<T>(V)};
  }

  // What: голое значение (единственный явный выход из обёртки).
  // Low-level: чистое чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr T Value() const noexcept { return value_; }

  constexpr bool operator==(const Refined&) const = default;
  constexpr auto operator<=>(const Refined&) const = default;

private:
  // Приватный сознательно: прямая сборка Refined{v} в обход предиката
  // запрещена; Make/MakeChecked — члены класса и доступ не теряют.
  constexpr explicit Refined(T v) noexcept : value_(v) {}

  T value_{};
};

} // namespace fn
