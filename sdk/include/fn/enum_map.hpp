#pragma once

// fn::EnumMap<E, T, N> and fn::EnumSet<E, N>: arrays/bitsets indexed by an
// enum, no static_cast at the call site. N is the number of enumerators
// (values must be 0..N-1); defaults to E::kCount when the enum declares it.

#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "fn/crt.hpp"
#include "fn/option.hpp"

namespace fn {

namespace detail {
template <typename E> constexpr size_t EnumCountOf() noexcept {
    if constexpr (requires { E::kCount; }) return static_cast<size_t>(E::kCount);
    else return 0;
}
} // namespace detail

template <typename E, typename T, size_t N = detail::EnumCountOf<E>()>
class EnumMap {
    static_assert(std::is_enum_v<E>, "fn::EnumMap requires an enum key");
    static_assert(N > 0, "fn::EnumMap: give N explicitly or add E::kCount");
    T v_[N]{};

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr size_t Ix(E e) noexcept {
        const auto i = static_cast<size_t>(static_cast<std::underlying_type_t<E>>(e));
        FN_ASSERT(i < N, "fn::EnumMap index out of range");
        return i;
    }

public:
    constexpr EnumMap() noexcept = default;
    constexpr T& operator[](E e) noexcept { return v_[Ix(e)]; }
    constexpr const T& operator[](E e) const noexcept { return v_[Ix(e)]; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr size_t size() noexcept { return N; }

    // What: enumerator count, fn spelling of size().
    // Low-level: constant, no host verbs.
    // Cost: free.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: free.
    // Source: —
    // Since: —
    static constexpr size_t Len() noexcept { return N; }

    // What: checked element access, empty Option on bad enumerators.
    // Low-level: bounds compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Option<T*> At(E e) noexcept {
        const auto i = static_cast<size_t>(static_cast<std::underlying_type_t<E>>(e));
        if (i >= N) return {};
        return Option<T*>{&v_[i]};
    }

    // What: checked const element access, empty Option on bad enumerators.
    // Low-level: bounds compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the map is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Option<const T*> At(E e) const noexcept {
        const auto i = static_cast<size_t>(static_cast<std::underlying_type_t<E>>(e));
        if (i >= N) return {};
        return Option<const T*>{&v_[i]};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr T* begin() noexcept { return v_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr T* end() noexcept { return v_ + N; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr const T* begin() const noexcept { return v_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr const T* end() const noexcept { return v_ + N; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr void Fill(const T& x) noexcept { for (auto& e : v_) e = x; }
};

template <typename E, size_t N = detail::EnumCountOf<E>()>
class EnumSet {
    static_assert(std::is_enum_v<E>, "fn::EnumSet requires an enum key");
    static_assert(N > 0 && N <= 64, "fn::EnumSet: N must be 1..64");
    uint64_t bits_ = 0;

    // What: bit mask of one enumerator.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    static constexpr uint64_t Bit(E e) noexcept {
        const auto i = static_cast<size_t>(static_cast<std::underlying_type_t<E>>(e));
        FN_ASSERT(i < N, "fn::EnumSet index out of range");
        return uint64_t{1} << i;
    }

public:
    constexpr EnumSet() noexcept = default;
    // What: add an element.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr void Insert(E e) noexcept { bits_ |= Bit(e); }
    // What: remove an element.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr void Erase(E e) noexcept { bits_ &= ~Bit(e); }
    // What: membership test.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr bool Contains(E e) const noexcept { return (bits_ & Bit(e)) != 0; }
    // What: number of set elements.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations, no locks.
    // Source: —
    // Since: —
    constexpr size_t Count() const noexcept {
        size_t c = 0;
        for (uint64_t b = bits_; b; b &= b - 1) ++c;
        return c;
    }
    // What: true when nothing is stored.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr bool Empty() const noexcept { return bits_ == 0; }
    // What: remove all elements.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr void Clear() noexcept { bits_ = 0; }
    // What: underlying bit mask.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations, no locks.
    // Source: —
    // Since: —
    constexpr uint64_t Raw() const noexcept { return bits_; }
    constexpr bool operator==(const EnumSet&) const noexcept = default;
};

} // namespace fn
