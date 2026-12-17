#pragma once

// fn/fault.hpp — fn::FaultCode + fn::Fault (SAM-184: F-07/R-15/R-16).
//
// Fault is the non-fatal error value for `fn::Result<T, fn::Fault>` chains:
// a stable code from one index (never reused once assigned), a short reason
// pointing at static storage (a literal at the failure site, never a
// heap/domain string), the creation source_location ("where"), one chained
// cause code (`Because`) and a fixed async trace (`Try()` push sites,
// oldest innermost first, capped — R-16 without per-frame cost in plugins).
//
// Header-only, no exceptions/RTTI/TLS/statics, no allocation, trivially
// copyable. `msg`/`file` must outlive the Fault (string literals do;
// StrBuf/local buffers do not — copy them out before returning).

#include "fn/error_traits.hpp"

#include <cstdint>
#include <source_location>
#include <string_view>

namespace fn {

// Stable program-fault codes (R-15 error index). Values are ABI: a removed
// code is never reused; new codes append at the end.
enum class FaultCode : uint32_t {
    Generic = 1,
    Assert = 2,        // FN_ASSERT / Expect tripped
    EmptyOption = 3,   // co_await on an empty Option (ErrorTraits default)
    OutOfMemory = 4,   // coroutine frame OOM (ErrorTraits default)
    Cancelled = 5,     // StopToken / owner gone (R-14)
    Timeout = 6,       // Within/Timeout expired
    InvalidArg = 7,    // bad argument, out of range without refined type
    NotFound = 8,      // entity/config/key gone
    Overflow = 9,      // capacity/quota hit (arena, channel, Fixed*)
    HostDenied = 10,   // host refused the verb (caps, tier, sv_cheats)
};

// What: short name of a FaultCode for logs/overlay.
// Low-level: none (constexpr switch, no host calls).
// Cost: zero (compile-time).
// Thread: any.
constexpr std::string_view FaultName(FaultCode c) noexcept {
    switch (c) {
    case FaultCode::Generic: return "generic";
    case FaultCode::Assert: return "assert";
    case FaultCode::EmptyOption: return "empty-option";
    case FaultCode::OutOfMemory: return "oom";
    case FaultCode::Cancelled: return "cancelled";
    case FaultCode::Timeout: return "timeout";
    case FaultCode::InvalidArg: return "invalid-arg";
    case FaultCode::NotFound: return "not-found";
    case FaultCode::Overflow: return "overflow";
    case FaultCode::HostDenied: return "host-denied";
    }
    return "unknown";
}

struct FaultFrame {
    const char* file = "";
    uint32_t line = 0;

    constexpr bool operator==(const FaultFrame&) const = default;
};

struct Fault {
    static constexpr uint8_t kMaxTrace = 6;

    FaultCode code = FaultCode::Generic;
    const char* msg = "";   // static storage only (literal at failure site)
    const char* file = "";  // creation site (Make default arg)
    uint32_t line = 0;
    FaultCode cause = static_cast<FaultCode>(0);  // inner Because code, 0 = none
    uint8_t depth = 0;      // used trace frames
    uint8_t _pad[3] = {};
    FaultFrame trace[kMaxTrace] = {};

    constexpr bool operator==(const Fault&) const = default;

    // What: build a Fault at the call site (file/line captured, no macro).
    // Low-level: none (pure value).
    // Cost: zero (one small struct).
    // Thread: any.
    static constexpr Fault Make(FaultCode c, const char* m,
        std::source_location loc = std::source_location::current()) noexcept {
        Fault f{};
        f.code = c;
        f.msg = (m != nullptr) ? m : "";
        f.file = loc.file_name();
        f.line = loc.line();
        return f;
    }

    // What: push one async-trace frame (co_await Try() sites, R-16).
    // Low-level: none (fixed array, drops frames past kMaxTrace).
    // Cost: O(1).
    // Thread: any.
    constexpr void TracePush(const char* f, uint32_t l) noexcept {
        if (depth < kMaxTrace) {
            trace[depth] = FaultFrame{f != nullptr ? f : "", l};
            ++depth;
        }
    }

    // What: same fault annotated with one more trace frame (no mutation).
    // Low-level: none (small copy).
    // Cost: O(1).
    // Thread: any.
    constexpr Fault At(std::source_location loc = std::source_location::current()) const noexcept {
        Fault out = *this;
        out.TracePush(loc.file_name(), loc.line());
        return out;
    }

    // What: chain a root cause; merges the inner async trace ahead of ours.
    // Low-level: none (fixed arrays, truncated to kMaxTrace).
    // Outer msg wins; an empty outer msg adopts the inner one so the inner
    // reason is not lost (only its code survives in `cause` otherwise).
    // Cost: O(kMaxTrace).
    // Thread: any.
    constexpr Fault Because(const Fault& inner) const noexcept {
        Fault out = *this;
        out.cause = inner.code;
        const char* inner_msg = inner.msg != nullptr ? inner.msg : "";
        if ((out.msg == nullptr || out.msg[0] == '\0') && inner_msg[0] != '\0')
            out.msg = inner_msg;
        const char* inner_file = inner.file != nullptr ? inner.file : "";
        FaultFrame merged[kMaxTrace] = {};
        uint8_t n = 0;
        for (uint8_t i = 0; i < inner.depth && n < kMaxTrace; ++i) merged[n++] = inner.trace[i];
        if (inner_file[0] != '\0' && n < kMaxTrace) merged[n++] = FaultFrame{inner_file, inner.line};
        for (uint8_t i = 0; i < depth && n < kMaxTrace; ++i) merged[n++] = trace[i];
        for (uint8_t i = 0; i < n; ++i) out.trace[i] = merged[i];
        out.depth = n;
        return out;
    }
};

// ErrorTraits so `co_await` on an empty Option / OOM inside a
// `Result<T, Fault>` coroutine yields a located Fault instead of E{}.
template <>
struct ErrorTraits<Fault> {
    // What: default error for awaiting an empty Option in a Fault coroutine.
    // Low-level: none (pure value, no trace yet — prefer opt.Try()).
    // Cost: zero.
    // Thread: any.
    static constexpr Fault EmptyOption() noexcept {
        Fault f{};
        f.code = FaultCode::EmptyOption;
        f.msg = "empty option";
        return f;
    }
    // What: default error for a Fault-coroutine frame allocation failure.
    // Low-level: none (pure value).
    // Cost: zero.
    // Thread: any.
    static constexpr Fault OutOfMemory() noexcept {
        Fault f{};
        f.code = FaultCode::OutOfMemory;
        f.msg = "coroutine oom";
        return f;
    }
};

static_assert(ErrorTraits<Fault>::EmptyOption().code == FaultCode::EmptyOption, "fn::Fault traits");
static_assert(FaultName(FaultCode::Timeout) == "timeout", "fn::FaultName smoke");
static_assert(Fault::Make(FaultCode::NotFound, "gone").code == FaultCode::NotFound, "fn::Fault::Make smoke");

} // namespace fn
