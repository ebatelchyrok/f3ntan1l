#pragma once

// fn::FixedString<N>: compile-time string usable as a class-type NTTP (P0732).
// Structural, constexpr, no allocation, no CRT. Used for names in templates
// (unsafe::Field<"...">, EventOf<"...">, config keys).

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "fn/hash.hpp"

namespace fn {

template <size_t N>
struct FixedString {
    char value[N + 1]{};

    constexpr FixedString() noexcept = default;
    constexpr FixedString(const char (&s)[N + 1]) noexcept {
        for (size_t i = 0; i < N; ++i) value[i] = s[i];
        value[N] = '\0';
    }

    static constexpr size_t size() noexcept { return N; }
    static constexpr bool empty() noexcept { return N == 0; }
    constexpr const char* data() const noexcept { return value; }
    constexpr const char* c_str() const noexcept { return value; }
    constexpr std::string_view View() const noexcept { return {value, N}; }
    constexpr operator std::string_view() const noexcept { return View(); }
    constexpr char operator[](size_t i) const noexcept { return value[i]; }

    constexpr uint32_t Fnv32() const noexcept { return Fnv1a32(View()); }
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
