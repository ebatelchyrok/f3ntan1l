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
    // Tagged heap alloc (class travels to the host ledger for Mem_ClassStats
    // and the unload leak report). Null on old hosts: callers fall back to
    // QuotaAlloc above. Appended, never reordered (same rule as the ABI tail).
    void*   (*QuotaAllocTagged)(size_t size, size_t align, uint8_t mem_class,
                               uint32_t file_hash, uint32_t line) = nullptr;
};

namespace detail {
    // Atomic: suite 42 rebinds the table while host pool workers may read it.
    // Single acquire-load per call (std::atomic has no operator->); static
    // storage on the writer side must outlive any in-flight read.
    inline std::atomic<const CrtApi*> g_Crt{nullptr};

    inline const CrtApi* LoadCrt() noexcept {
        return g_Crt.load(std::memory_order_acquire);
    }

    // Report step of the crash path, factored out so tests can observe the
    // (msg, file, line) forwarding without executing the abort that follows.
    // SAM-184: in release FN_ASSERT must still tell the author where and why
    // even when the host bound Log/FormatStr but no Panic verb: fall back to
    // one Error log line (manual copy, no CRT). With Panic bound the verb
    // carries (msg, file, line) as before.
    inline void PanicReport(const char* msg, const char* file, int32_t line) noexcept {
        const CrtApi* crt = LoadCrt();
        if (crt && crt->Panic) {
            crt->Panic(msg, file, line);
            return;
        }
        if (crt && crt->Log) {
            char buf[256];
            size_t n = 0;
            if (crt->FormatStr) {
                const int32_t w = crt->FormatStr(buf, sizeof(buf), "FN_ASSERT %s:%d: %s",
                    file ? file : "", line, msg ? msg : "");
                if (w > 0) n = static_cast<size_t>(w) < sizeof(buf) ? static_cast<size_t>(w) : sizeof(buf);
            }
            if (n == 0) {
                // Manual "file:line msg" assembly: no CRT calls, no FormatStr.
                const char* f = file != nullptr ? file : "";
                while (*f != '\0' && n + 1 < sizeof(buf)) buf[n++] = *f++;
                if (n + 1 < sizeof(buf)) buf[n++] = ':';
                int64_t mag = static_cast<int64_t>(line);
                if (mag < 0) {
                    if (n + 1 < sizeof(buf)) buf[n++] = '-';
                    mag = -mag;
                }
                char rev[20]{};
                size_t rn = 0;
                const uint64_t u = static_cast<uint64_t>(mag);
                uint64_t q = u;
                do {
                    rev[rn++] = static_cast<char>('0' + (q % 10u));
                    q /= 10u;
                } while (q != 0u && rn < sizeof(rev));
                while (rn != 0u && n + 1 < sizeof(buf)) buf[n++] = rev[--rn];
                if (n + 1 < sizeof(buf)) buf[n++] = ' ';
                const char* m = msg != nullptr ? msg : "";
                while (*m != '\0' && n + 1 < sizeof(buf)) buf[n++] = *m++;
            }
            if (n > 0) crt->Log(3u /* Error: LogLevel declared below */, buf, n);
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void InitCrt(const CrtApi* crt) noexcept {
    detail::g_Crt.store(crt, std::memory_order_release);
}

// Public low-level CrtApi access (owner amendment 2026-12-06).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline const CrtApi* CrtApiTable() noexcept { return detail::LoadCrt(); }

#define FN_ASSERT(cond, msg) \
    do { \
        if (!(cond)) [[unlikely]] { \
            ::fn::detail::PanicAbort(msg, __FILE__, __LINE__); \
        } \
    } while (0)

// Portable noinline spelling (SAM-188): __declspec is MSVC-only and breaks
// the clang/gcc standalone header check; the GNU spelling covers clang/gcc.
// Object-like attribute macro, like DOTA_EXPORT_ATTR in dota/types.hpp.
#if defined(_MSC_VER)
#define FN_NOINLINE __declspec(noinline)
#else
#define FN_NOINLINE __attribute__((noinline))
#endif

// Unconditional abort with a host report; FN_ASSERT for the conditional form.
// Both route through CrtApi::Panic, never through exceptions.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[noreturn]] inline void Crash(const char* msg, const char* file, int32_t line) noexcept {
    detail::PanicAbort(msg, file, line);
}

enum class LogLevel : uint8_t { Debug = 0, Info = 1, Warn = 2, Error = 3 };

// Format with StrBuf, ship with Log: StrBuf converts to string_view.
// Silent no-op until InitCrt binds the Log verb; never aborts (use
// FN_ASSERT/Crash for diagnostics that must stop the plugin).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Log(LogLevel level, std::string_view msg) noexcept {
    const CrtApi* crt = detail::LoadCrt();
    if (crt && crt->Log) {
        crt->Log(static_cast<uint8_t>(level), msg.data(), msg.size());
    }
}

#ifndef NX_ASSERT
#define NX_ASSERT(cond, msg) FN_ASSERT(cond, msg)
#endif

} // namespace fn
