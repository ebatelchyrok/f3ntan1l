#pragma once

// SAM-202 (plan_v3 Y-08/Y-09, тривиальное улучшение Y): имя типа как uint64.
//
// Состояния автоматов, узлы деревьев и события идентифицируются типом, а не
// строкой: TypeId<T>() — FNV-1a от сигнатуры компилятора. В трассе, снимках
// и дампах лежит только число; строковые таблицы имён нигде не хранятся.

#include "fn/hash.hpp"

#include <cstdint>
#include <string_view>

namespace fn {

// What: 64-битный идентификатор типа (имя состояния/узла/события без строк).
// Low-level: FNV-1a от __FUNCSIG__/__PRETTY_FUNCTION__, чистый constexpr.
// Cost: compile time; runtime — константа, без аллокаций.
// Thread: любой (константа времени компиляции).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — compile time; runtime — константа, без аллокаций.
// Source: —
// Since: —
template <typename T> constexpr uint64_t TypeId() noexcept {
#if defined(_MSC_VER)
  constexpr std::string_view sig{__FUNCSIG__};
#else
  constexpr std::string_view sig{__PRETTY_FUNCTION__};
#endif
  return Fnv1a64(sig);
}

} // namespace fn
