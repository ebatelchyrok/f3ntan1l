#pragma once

// fn::FixedString<N>: compile-time string usable as a class-type NTTP (P0732).
// Structural, constexpr, no allocation, no CRT. Used for names in templates
// (raw::Field<"...">, EventOf<"...">, config keys).

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "fn/hash.hpp"

namespace fn {

template <size_t N>
struct FixedString {
    char value[N + 1]{};

    // What: build a compile-time string from a literal.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // What: empty string (all NUL).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    constexpr FixedString() noexcept = default;
    // What: build from a string literal.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    constexpr FixedString(const char (&s)[N + 1]) noexcept {
        for (size_t i = 0; i < N; ++i) value[i] = s[i];
        value[N] = '\0';
    }

    // What: length without the terminator.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    static constexpr size_t size() noexcept { return N; }
    // What: true for zero length.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    static constexpr bool empty() noexcept { return N == 0; }
    // What: character pointer.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr const char* data() const noexcept { return value; }
    // What: NUL-terminated character pointer.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr const char* c_str() const noexcept { return value; }
    // What: string_view over the characters.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr std::string_view View() const noexcept { return {value, N}; }
    constexpr operator std::string_view() const noexcept { return View(); }
    constexpr char operator[](size_t i) const noexcept { return value[i]; }

    // What: 32-bit FNV-1a of the string.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations beyond the container policy, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations beyond the container policy, no locks.
    // Source: —
    // Since: —
    constexpr uint32_t Fnv32() const noexcept { return Fnv1a32(View()); }
    // What: 64-bit FNV-1a of the string.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    // Unit: —
    // Thread level: Any
    // Phase: any thread, any tick phase.
    // Price: Cheap — no allocations, no locks.
    // Source: —
    // Since: —
    constexpr uint64_t Fnv64() const noexcept { return Fnv1a64(View()); }

    template <size_t M>
    constexpr bool operator==(const FixedString<M>& o) const noexcept {
        if constexpr (M != N) return false;
        else {
            for (size_t i = 0; i < N; ++i)
                if (value[i] != o.value[i]) return false;
            return true;
        }
    }
};

// What: deduction guide: N is the literal length without the terminator.
// Low-level: pure header code, no host verbs.
// Cost: no allocations, no locks.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks.
// Source: —
// Since: —
template <size_t N>
FixedString(const char (&)[N]) -> FixedString<N - 1>;

template <size_t N, size_t M>
constexpr FixedString<N + M> operator+(const FixedString<N>& a, const FixedString<M>& b) noexcept {
    FixedString<N + M> r;
    for (size_t i = 0; i < N; ++i) r.value[i] = a.value[i];
    for (size_t i = 0; i < M; ++i) r.value[N + i] = b.value[i];
    r.value[N + M] = '\0';
    return r;
}

} // namespace fn
