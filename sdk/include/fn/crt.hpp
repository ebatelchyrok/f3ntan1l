#pragma once

#include <atomic>
#include <cstdint>
#include <cstddef>
#include <optional>
#include <string_view>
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

    // Noexcept: the crash-report path (PanicAbort/Crash/FN_ASSERT) runs in
    // noexcept context, so a throwing Panic would std::terminate instead of
    // reporting. The host verb never throws; it logs and never returns.
    void    (*Panic)(const char* msg, const char* file, int32_t line) noexcept = nullptr;

    // Host log sink. Levels match Log_Write/dota::Log (0=Debug..3=Error);
    // without kCapDebug the host drops the message, like dota::Log.
    void    (*Log)(uint8_t level, const char* msg, size_t len) noexcept = nullptr;
};

namespace detail {
    // Atomic: suite 42 rebinds the table while host pool workers may read it.
    // std::atomic has no operator-> (C2819), so this slot keeps the existing
    // `g_Crt && g_Crt->Verb` call sites compiling with acquire/release loads.
    struct CrtSlot {
        std::atomic<const CrtApi*> p{nullptr};

        const CrtApi* load() const noexcept {
            return p.load(std::memory_order_acquire);
        }
        void store(const CrtApi* v) noexcept {
            p.store(v, std::memory_order_release);
        }
        CrtSlot& operator=(const CrtApi* v) noexcept {
            store(v);
            return *this;
        }
        operator const CrtApi*() const noexcept { return load(); }
        const CrtApi* operator->() const noexcept { return load(); }
    };
    inline CrtSlot g_Crt{};

    // Report step of the crash path, factored out so tests can observe the
    // (msg, file, line) forwarding without executing the abort that follows.
    inline void PanicReport(const char* msg, const char* file, int32_t line) noexcept {
        if (g_Crt && g_Crt->Panic) {
            g_Crt->Panic(msg, file, line);
        }
    }

    [[noreturn]] inline void PanicAbort(const char* msg, const char* file, int32_t line) noexcept {
        PanicReport(msg, file, line);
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

// Unconditional abort with a host report; FN_ASSERT for the conditional form.
// Both route through CrtApi::Panic, never through exceptions.
[[noreturn]] inline void Crash(const char* msg, const char* file, int32_t line) noexcept {
    detail::PanicAbort(msg, file, line);
}

enum class LogLevel : uint8_t { Debug = 0, Info = 1, Warn = 2, Error = 3 };

// Format with StrBuf, ship with Log: StrBuf converts to string_view.
// Silent no-op until InitCrt binds the Log verb; never aborts (use
// FN_ASSERT/Crash for diagnostics that must stop the plugin).
inline void Log(LogLevel level, std::string_view msg) noexcept {
    if (detail::g_Crt && detail::g_Crt->Log) {
        detail::g_Crt->Log(static_cast<uint8_t>(level), msg.data(), msg.size());
    }
}

#ifndef NX_ASSERT
#define NX_ASSERT(cond, msg) FN_ASSERT(cond, msg)
#endif

} // namespace fn
