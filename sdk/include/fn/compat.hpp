#pragma once

// fn::compat — переносимые обёртки C++20/23 для MSVC и Clang (SAM-188,
// план v3 F-21). Только то, что реально различается между компиляторами:
// deducing this, `if consteval`, `[[assume]]`, конец с unreachable,
// bit_cast и to_underlying.
//
// Правила использования (никаких макросов, AGENTS.md §5):
//   - `if consteval`, `[[assume(cond)]]` и явный `this` пишутся напрямую
//     в коде плагина; здесь только константы kHas*, по которым выбирается
//     запасной путь через `if constexpr`;
//   - `Unreachable()` — единственный переносимый конец недостижимой ветви
//     без CRT (std::abort/terminate в COFF-плагине запрещены);
//   - `BitCast`/`ToUnderlying` — поверх std там, где он есть, и поверх
//     ручной реализации там, где компилятор его не умеет.

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#if defined(__cpp_lib_bit_cast)
#include <bit>
#endif

namespace fn::compat {

// Признаки компилятора: по ним `if constexpr` выбирает основной или
// запасной путь. Значения берутся из feature-test макросов языка, а не
// из версий конкретных компиляторов.
#if defined(__cpp_explicit_this_parameter) && (__cpp_explicit_this_parameter >= 202110L)
inline constexpr bool kHasDeducingThis = true;
#else
inline constexpr bool kHasDeducingThis = false;
#endif

#if defined(__cpp_if_consteval) && (__cpp_if_consteval >= 202106L)
inline constexpr bool kHasIfConsteval = true;
#else
inline constexpr bool kHasIfConsteval = false;
#endif

#if defined(__cpp_assume_attribute)
inline constexpr bool kHasAssumeAttr = true;
#elif defined(_MSC_VER) && (_MSC_VER >= 1934)
inline constexpr bool kHasAssumeAttr = true;
#elif defined(__has_attribute)
#if __has_attribute(assume)
inline constexpr bool kHasAssumeAttr = true;
#else
inline constexpr bool kHasAssumeAttr = false;
#endif
#else
inline constexpr bool kHasAssumeAttr = false;
#endif

#if defined(__cpp_lib_bit_cast)
inline constexpr bool kHasBitCast = true;
#else
inline constexpr bool kHasBitCast = false;
#endif

#if defined(__cpp_lib_to_underlying)
inline constexpr bool kHasToUnderlying = true;
#else
inline constexpr bool kHasToUnderlying = false;
#endif

// Именованный концепт: побитово копируемый тип того же размера.
// Сообщение при нарушении — [SAM188-E01] в BitCast ниже, а не каскад.
template <typename To, typename From>
concept BitCastable = (sizeof(To) == sizeof(From)) &&
                      std::is_trivially_copyable_v<To> &&
                      std::is_trivially_copyable_v<From>;

// What: конец недостижимой ветви без CRT (вместо std::abort/terminate).
// Low-level: __assume (MSVC) или __builtin_unreachable (Clang/GCC).
// Cost: ноль в рантайме; подсказка оптимизатору.
// Thread: any.
[[noreturn]] inline void Unreachable() noexcept {
#if defined(_MSC_VER)
  __assume(false);
#elif defined(__GNUC__) || defined(__clang__)
  __builtin_unreachable();
#else
  for (;;) {
  }
#endif
}

// What: значение scoped enum голым целочисленным типом.
// Low-level: std::to_underlying там, где есть, иначе static_cast.
// Cost: ноль; чистое чтение.
// Thread: any; constant-evaluated.
//
// Note: тип возврата — deduced `auto`, а не std::underlying_type_t<E> в
// сигнатуре: иначе при E=non-enum подстановка падает в самой сигнатуре
// (MSVC C2672) и static_assert с [SAM188-E06] никогда не инстанцируется.
template <typename E>
constexpr auto ToUnderlying(E e) noexcept {
  static_assert(std::is_enum_v<E>,
                "[SAM188-E06] fn::compat::ToUnderlying принимает только enum "
                "(например Level или AbilityId): арифметику приводите явно "
                "через static_cast к нужному целочисленному типу.");
#if defined(__cpp_lib_to_underlying)
  return std::to_underlying(e);
#else
  return static_cast<std::underlying_type_t<E>>(e);
#endif
}

// What: побитовая копия значения в другой тривиально копируемый тип.
// Low-level: std::bit_cast там, где есть, иначе memcpy.
// Cost: копия sizeof(To) байт, без аллокаций.
// Thread: any.
template <typename To, typename From>
To BitCast(const From& src) noexcept {
  static_assert(BitCastable<To, From>,
                "[SAM188-E01] fn::compat::BitCast требует два тривиально "
                "копируемых типа одного размера (например float <-> "
                "uint32_t): размеры сторон не совпадают или тип нетривиален.");
#if defined(__cpp_lib_bit_cast)
  return std::bit_cast<To>(src);
#else
  To dst{};
  std::memcpy(&dst, &src, sizeof(To));
  return dst;
#endif
}

} // namespace fn::compat
