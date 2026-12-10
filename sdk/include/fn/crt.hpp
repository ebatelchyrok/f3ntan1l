#pragma once

#include <atomic>
#include <cstdint>
#include <cstddef>
#include <optional>
#include <type_traits>

namespace fn {

// ==================== 1. HOST MICRO-CRT TABLE ====================
struct CrtApi {
    void*   (*QuotaAlloc)(size_t size, size_t align) = nullptr;
    void    (*QuotaFree)(void* ptr, size_t size, size_t align) noexcept = nullptr;
    void*   (*ScratchAlloc)(size_t size, size_t align) = nullptr;

    double  (*NanoTime)() = nullptr;
    float   (*GameTime)() = nullptr;
    int32_t (*FormatStr)(char* dst, size_t cap, const char* fmt, ...) = nullptr;
    int32_t (*VFormat)(char* dst, size_t cap, const char* fmt, void* va_args) = nullptr;

    float   (*Sin)(float x) = nullptr;
    float   (*Cos)(float x) = nullptr;
    float   (*Sqrt)(float x) = nullptr;
    float   (*Atan2)(float y, float x) = nullptr;

    void    (*Panic)(const char* msg, const char* file, int32_t line) = nullptr;
};

namespace detail {
    // Atomic: suite 42 rebinds the table while host pool workers may read it.
    inline std::atomic<const CrtApi*> g_Crt{nullptr};

    [[noreturn]] inline void PanicAbort(const char* msg, const char* file, int32_t line) noexcept {
        if (g_Crt && g_Crt->Panic) {
            g_Crt->Panic(msg, file, line);
        }
        for (;;) {}
    }

    template <typename T>
    struct IsStdOptional : std::false_type {};
    template <typename T>
    struct IsStdOptional<std::optional<T>> : std::true_type {};

    template <typename Ret>
    struct AndThenTraits {
        static constexpr bool kNothrow =
            std::is_nothrow_default_constructible_v<Ret> && std::is_nothrow_move_constructible_v<Ret>;
    };
    template <typename U>
    struct AndThenTraits<std::optional<U>> {
        static constexpr bool kNothrow = std::is_nothrow_move_constructible_v<U>;
    };
    template <>
    struct AndThenTraits<void> {
        static constexpr bool kNothrow = true;
    };
} // namespace detail

inline void InitCrt(const CrtApi* crt) noexcept {
    detail::g_Crt = crt;
}

// Public low-level CrtApi access (owner amendment 2026-12-06).
inline const CrtApi* CrtApiTable() noexcept { return detail::g_Crt; }

#define FN_ASSERT(cond, msg) \
    do { \
        if (!(cond)) [[unlikely]] { \
            ::fn::detail::PanicAbort(msg, __FILE__, __LINE__); \
        } \
    } while (0)

#ifndef NX_ASSERT
#define NX_ASSERT(cond, msg) FN_ASSERT(cond, msg)
#endif

} // namespace fn
