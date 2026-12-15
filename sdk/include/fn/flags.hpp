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

// Именованный концепт: маска флага — только enum class, никогда голое число.
template <typename T>
concept EnumMask = std::is_enum_v<T>;

template <typename E>
struct Flags : EnumFlags<E> {
  static_assert(EnumMask<E>,
                "[SAM166-E10] fn::Flags<E> требует enum class "
                "(std::is_enum_v<E>). Объявите enum class для маски и "
                "используйте Flags<ВашEnum>; голые int/uint32_t запрещены.");
  using EnumFlags<E>::EnumFlags;
};

} // namespace fn
