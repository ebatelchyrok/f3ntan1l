#pragma once

// fn::EnumInfo<E> — compile-time descriptor for one enum class (SAM-177/D-20).
// Game-agnostic primary: specializations live next to the enums they describe
// (dota/generated/enum_strings.gen.hpp for every schema/KV/domain enum).
// Unknown values from a newer patch are never dropped: they are preserved by
// FromUnderlying (plain static_cast) and printed as `Name(value)` by ToString.

#include <array>
#include <cstddef>
#include <string_view>
#include <type_traits>

namespace fn {

// Primary: deliberately undefined. Using EnumInfo<E> without a generated
// specialization is a compile error naming the missing enum, not a silent gap.
// Specializations (tools/gen_enum_strings.py) carry kName/kCount plus two
// parallel arrays: kRaw (underlying values, exact width) and kNames.
template <typename E>
struct EnumInfo;

namespace detail {
template <typename E>
concept EnumWithInfo = std::is_enum_v<E> && requires {
    { EnumInfo<E>::kCount } -> std::convertible_to<size_t>;
    { EnumInfo<E>::kName } -> std::convertible_to<std::string_view>;
    { EnumInfo<E>::kRaw } -> std::convertible_to<const std::array<std::underlying_type_t<E>, EnumInfo<E>::kCount>&>;
    { EnumInfo<E>::kNames } -> std::convertible_to<const std::array<std::string_view, EnumInfo<E>::kCount>&>;
};
} // namespace detail

} // namespace fn
