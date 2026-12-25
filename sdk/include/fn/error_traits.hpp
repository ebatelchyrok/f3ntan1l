#pragma once

// fn::ErrorTraits<E> (P0-12): which E means "empty Option awaited" / "coroutine OOM" inside
// Result<T, E> coroutines. No primary definition: an E without a specialization is a compile
// error (no silent E{}). Specialize next to the error type, in namespace fn.

#include <string_view>

namespace fn {

template <typename E>
struct ErrorTraits;

template <typename E>
concept HasErrorTraits = requires {
    { ErrorTraits<E>::EmptyOption() } noexcept;
    { ErrorTraits<E>::OutOfMemory() } noexcept;
};

template <>
struct ErrorTraits<std::string_view> {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr std::string_view EmptyOption() noexcept { return "empty option"; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr std::string_view OutOfMemory() noexcept { return "coroutine oom"; }
};

template <>
struct ErrorTraits<const char*> {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr const char* EmptyOption() noexcept { return "empty option"; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr const char* OutOfMemory() noexcept { return "coroutine oom"; }
};

} // namespace fn
