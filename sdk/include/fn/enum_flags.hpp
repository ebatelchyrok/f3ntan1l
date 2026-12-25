#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace fn {

template <typename E>
class EnumFlags {
    using U = std::underlying_type_t<E>;
    U mask_ = 0;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr U BitOf(E flag) noexcept { return static_cast<U>(flag); }

public:
    constexpr EnumFlags() noexcept = default;
    constexpr EnumFlags(E flag) noexcept : mask_(BitOf(flag)) {}
    constexpr explicit EnumFlags(U raw) noexcept : mask_(raw) {}

    constexpr bool Has(E flag) const noexcept { return (mask_ & BitOf(flag)) == BitOf(flag); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool HasAny(EnumFlags o) const noexcept { return (mask_ & o.mask_) != 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr void Set(E flag) noexcept { mask_ |= BitOf(flag); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr void Remove(E flag) noexcept { mask_ &= ~BitOf(flag); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr void Toggle(E flag) noexcept { mask_ ^= BitOf(flag); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr void Clear() noexcept { mask_ = 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr U    Raw() const noexcept { return mask_; }
    constexpr explicit operator bool() const noexcept { return mask_ != 0; }

    constexpr EnumFlags  operator|(EnumFlags o) const noexcept { return EnumFlags(static_cast<U>(mask_ | o.mask_)); }
    constexpr EnumFlags  operator&(EnumFlags o) const noexcept { return EnumFlags(static_cast<U>(mask_ & o.mask_)); }
    constexpr EnumFlags  operator^(EnumFlags o) const noexcept { return EnumFlags(static_cast<U>(mask_ ^ o.mask_)); }
    constexpr EnumFlags  operator~() const noexcept { return EnumFlags(static_cast<U>(~mask_)); }
    constexpr EnumFlags& operator|=(EnumFlags o) noexcept { mask_ |= o.mask_; return *this; }
    constexpr EnumFlags& operator&=(EnumFlags o) noexcept { mask_ &= o.mask_; return *this; }
    constexpr EnumFlags& operator^=(EnumFlags o) noexcept { mask_ ^= o.mask_; return *this; }
    constexpr bool       operator==(EnumFlags o) const noexcept { return mask_ == o.mask_; }
};

} // namespace fn
