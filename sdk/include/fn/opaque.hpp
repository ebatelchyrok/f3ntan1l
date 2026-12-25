#pragma once

// fn::Opaque<T, Tag> — непрозрачный индекс/дескриптор без смешивания доменов.
//
// Закрывает ошибку «передал индекс игрока вместо индекса сущности»:
// Opaque<int32_t, PlayerSlotTag> не конвертируется ни в голый int32_t,
// ни в Opaque<int32_t, ДругойТег>. Цена — ноль: тот же машинный код,
// что у голого T (тривиально копируемый value-тип размером sizeof(T)).

#include <compare>
#include <cstdint>
#include <type_traits>

namespace fn {

// Именованный концепт: внутри Opaque только арифметика или enum class.
template <typename T>
concept OpaqueValue = std::is_arithmetic_v<T> || std::is_enum_v<T>;

template <typename T, typename Tag>
struct Opaque {
  static_assert(OpaqueValue<T>,
                "[SAM166-E20] fn::Opaque<T, Tag> хранит только арифметику или "
                "enum class (std::is_arithmetic_v/std::is_enum_v). Тег Tag — "
                "пустой struct-маркер домена.");

  constexpr Opaque() noexcept = default;

  // What: голое значение индекса (единственный явный выход из обёртки).
  // Low-level: чистое чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr T Raw() const noexcept { return raw_; }

  constexpr explicit Opaque(T v) noexcept : raw_(v) {}

  constexpr bool operator==(const Opaque&) const = default;
  constexpr auto operator<=>(const Opaque&) const = default;

private:
  T raw_{};
};

} // namespace fn
