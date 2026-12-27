#pragma once

// fn/fault.hpp — fn::FaultCode + fn::Fault (SAM-184: F-07/R-15/R-16).
//
// Fault is the non-fatal error value for `fn::Result<T, fn::Fault>` chains:
// a stable code from one index (never reused once assigned), a short reason
// pointing at static storage (a literal at the failure site, never a
// heap/domain string), the creation source_location ("where"), one chained
// cause code (`Because`) and a fixed async trace (`Try()` push sites,
// oldest innermost first, capped — R-16 without per-frame cost in plugins).
// Frames past the cap are not stored but counted in `dropped`, and the
// author report marks the truncation.
//
// Header-only, no exceptions/RTTI/TLS/statics, no allocation, trivially
// copyable. `msg`/`file` must outlive the Fault (string literals do;
// StrBuf/local buffers do not — copy them out before returning).

#include "fn/error_traits.hpp"

#include <cstdint>
#include <source_location>
#include <string_view>
#include <type_traits>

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
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (compile-time).
// Source: —
// Since: —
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

// What: presentation code of a FaultCode in the unified error index (R-15).
// Low-level: none (constexpr switch, no host calls).
// Cost: zero (compile-time).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (compile-time).
// Source: —
// Since: —
constexpr std::string_view FaultECode(FaultCode c) noexcept {
    switch (c) {
    case FaultCode::Generic: return "E2001";
    case FaultCode::Assert: return "E2002";
    case FaultCode::EmptyOption: return "E2003";
    case FaultCode::OutOfMemory: return "E2004";
    case FaultCode::Cancelled: return "E2005";
    case FaultCode::Timeout: return "E2006";
    case FaultCode::InvalidArg: return "E2007";
    case FaultCode::NotFound: return "E2008";
    case FaultCode::Overflow: return "E2009";
    case FaultCode::HostDenied: return "E2010";
    }
    return "E2???";
}

namespace detail {
// What: append a uint32 as decimal (report formatting without CRT).
// Low-level: none (local digit buffer, one Append call).
// Cost: O(digits), no allocation.
// Thread: any.
template <typename Sink>
void AppendUint32(Sink& out, uint32_t v) {
    char digits[10]{};
    int n = 0;
    uint32_t x = v;
    do {
        digits[n++] = static_cast<char>('0' + (x % 10));
        x /= 10;
    } while (x > 0 && n < 10);
    char buf[10]{};
    for (int i = 0; i < n; ++i) buf[i] = digits[n - 1 - i];
    out.Append(std::string_view(buf, static_cast<size_t>(n)));
}

// What: append "file:line" or "<unknown>" for a fault site (no CRT).
// Low-level: AppendUint32, no host calls.
// Cost: O(digits), no allocation.
// Thread: any.
template <typename Sink>
void AppendSite(Sink& out, const char* file, uint32_t line) {
    if (file != nullptr && file[0] != '\0' && line != 0) {
        out.Append(std::string_view(file));
        out.Append(":");
        AppendUint32(out, line);
    } else {
        out.Append("<unknown>");
    }
}
} // namespace detail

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
    uint8_t dropped = 0;    // frames lost past kMaxTrace (saturating)
    uint8_t _pad[2] = {};
    FaultFrame trace[kMaxTrace] = {};

    constexpr bool operator==(const Fault&) const = default;

    // What: build a Fault at the call site (file/line captured, no macro).
    // Low-level: none (pure value).
    // Cost: zero (one small struct).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero (one small struct).
    // Source: —
    // Since: —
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
    // Low-level: none (fixed array, counts frames past kMaxTrace in dropped).
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    constexpr void TracePush(const char* f, uint32_t l) noexcept {
        if (depth < kMaxTrace) {
            trace[depth] = FaultFrame{f != nullptr ? f : "", l};
            ++depth;
        } else if (dropped < 255) {
            ++dropped;
        }
    }

    // What: same fault annotated with one more trace frame (no mutation).
    // Low-level: none (small copy).
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    constexpr Fault At(std::source_location loc = std::source_location::current()) const noexcept {
        Fault out = *this;
        out.TracePush(loc.file_name(), loc.line());
        return out;
    }

    // What: chain a root cause; merges the inner async trace ahead of ours.
    // Low-level: none (fixed arrays, truncated to kMaxTrace).
    // Outer msg wins; an empty outer msg adopts the inner one so the inner
    // reason is not lost (only its code survives in `cause` otherwise).
    // Frames that do not fit the cap are not stored: both sides' dropped
    // counters plus the newly lost frames land in out.dropped (saturating).
    // Cost: O(kMaxTrace).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(kMaxTrace).
    // Source: —
    // Since: —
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
        const uint8_t want =
            static_cast<uint8_t>(inner.depth + depth + (inner_file[0] != '\0' ? 1 : 0));
        const uint32_t keep =
            static_cast<uint32_t>(out.dropped) + inner.dropped + (want - n);
        out.dropped = keep > 255 ? 255 : static_cast<uint8_t>(keep);
        return out;
    }
};

// What: one-line user report: short text naming the cause + restart hint (R-16).
// Low-level: none (pure formatting into the caller sink).
// Cost: O(message), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(message), no allocation.
// Source: —
// Since: —
template <typename Sink>
void AppendFaultUserLine(Sink& out, const Fault& f) {
    out.Append(FaultECode(f.code));
    out.Append(" ");
    out.Append(FaultName(f.code));
    const std::string_view msg = f.msg != nullptr ? std::string_view(f.msg) : std::string_view{};
    if (!msg.empty()) {
        out.Append(": ");
        out.Append(msg);
    }
    out.Append(" (");
    detail::AppendSite(out, f.file, f.line);
    out.Append(") — перезапустите плагин");
}

// What: full author report: code, message, creation site, cause, async trace (R-16).
// Low-level: none (pure formatting into the caller sink).
// Cost: O(message + depth), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(message + depth), no allocation.
// Source: —
// Since: —
template <typename Sink>
void AppendFaultAuthorReport(Sink& out, const Fault& f) {
    out.Append(FaultECode(f.code));
    out.Append(" ");
    out.Append(FaultName(f.code));
    const std::string_view msg = f.msg != nullptr ? std::string_view(f.msg) : std::string_view{};
    if (!msg.empty()) {
        out.Append(": ");
        out.Append(msg);
    }
    out.Append("\ncreated at: ");
    detail::AppendSite(out, f.file, f.line);
    if (f.cause != static_cast<FaultCode>(0)) {
        out.Append("\ncause: ");
        out.Append(FaultECode(f.cause));
        out.Append(" ");
        out.Append(FaultName(f.cause));
    }
    out.Append("\nasync stack (innermost first):");
    if (f.depth == 0) {
        out.Append(" none");
    } else {
        for (uint8_t i = 0; i < f.depth; ++i) {
            out.Append("\n  #");
            detail::AppendUint32(out, static_cast<uint32_t>(i));
            out.Append(" ");
            detail::AppendSite(out, f.trace[i].file, f.trace[i].line);
        }
    }
    if (f.dropped != 0) {
        out.Append("\nasync stack truncated: ");
        detail::AppendUint32(out, f.dropped);
        out.Append(" frame(s) dropped");
    }
}

// ErrorTraits so `co_await` on an empty Option / OOM inside a
// `Result<T, Fault>` coroutine yields a located Fault instead of E{}.
template <>
struct ErrorTraits<Fault> {
    // What: default error for awaiting an empty Option in a Fault coroutine.
    // Low-level: none (pure value, no trace yet — prefer opt.Try()).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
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
static_assert(std::is_trivially_copyable_v<Fault>, "fn::Fault must stay trivially copyable (R-16)");
static_assert(FaultECode(FaultCode::Timeout) == "E2006", "fn::FaultECode smoke");
static_assert(FaultECode(FaultCode::HostDenied) == "E2010", "fn::FaultECode range end");

} // namespace fn
