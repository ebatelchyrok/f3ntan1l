#pragma once

// fn::Flags<E> — битовые флаги только для своего enum class.
//
// Тонкий адаптер над fn::EnumFlags<E> с короткой ошибкой компиляции
// [SAM166-E10] вместо каскада при Flags<int>. Вся логика (Has/Set/Remove,
// Toggle, |, &, ^, ~) — в базовом EnumFlags; здесь только именованный
// концепт EnumMask и static_assert. Операции между разными enum не
// компилируются: преобразования Flags<A> в Flags<B> не существует.

#include "fn/enum_flags.hpp"

#include <type_traits>

namespace fn {

// Именованный концепт: маска флага — только enum class, никогда голое число
// и никогда unscoped enum (он неявно конвертируется в underlying-целое,
// поэтому маской быть не может). Проверка underlying — через requires,
// чтобы для не-enum (Flags<int>) не было жёсткой ошибки вместо [SAM166-E10].
template <typename T>
concept EnumMask = std::is_enum_v<T> && requires {
  typename std::underlying_type<T>::type;
  requires !std::is_convertible_v<T, typename std::underlying_type<T>::type>;
};

template <typename E>
struct Flags : EnumFlags<E> {
  static_assert(EnumMask<E>,
                "[SAM166-E10] fn::Flags<E> требует enum class "
                "(scoped enum без неявной конвертации в целое). Объявите "
                "enum class для маски и используйте Flags<ВашEnum>; голые "
                "int/uint32_t и unscoped enum запрещены.");

  constexpr Flags() noexcept = default;
  // NOLINTNEXTLINE(неявный из своего enum — маски складываются без шума)
  constexpr Flags(E flag) noexcept : EnumFlags<E>(flag) {}
  // Сырое целое маской не является: сборка Flags{raw} запрещена, только
  // явный заявительный путь через свой enum (E) или готовые флаги.
  // Member-template (а не обычный конструктор): underlying_type не
  // инстанцируется при Flags<int>, и [SAM166-E10] остаётся в выводе.
  template <typename U = E>
  constexpr explicit Flags(std::underlying_type_t<U>) noexcept = delete;
  // Конвертер из базовых операций (|, &, ^, ~ возвращают EnumFlags<E>):
  // `Flags f = a | b` снова собирается, тип результата — Flags<E>.
  // NOLINTNEXTLINE(конвертер из результата своей же операции)
  constexpr Flags(EnumFlags<E> b) noexcept : EnumFlags<E>(b) {}

  constexpr Flags operator|(Flags o) const noexcept {
    return Flags{static_cast<const EnumFlags<E>&>(*this) | static_cast<const EnumFlags<E>&>(o)};
  }
  constexpr Flags operator&(Flags o) const noexcept {
    return Flags{static_cast<const EnumFlags<E>&>(*this) & static_cast<const EnumFlags<E>&>(o)};
  }
  constexpr Flags operator^(Flags o) const noexcept {
    return Flags{static_cast<const EnumFlags<E>&>(*this) ^ static_cast<const EnumFlags<E>&>(o)};
  }
  constexpr Flags operator~() const noexcept {
    return Flags{~static_cast<const EnumFlags<E>&>(*this)};
  }
};

} // namespace fn
