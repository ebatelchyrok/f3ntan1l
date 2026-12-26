#pragma once

// fn::Utf8: UTF-8 helpers for player names and chat (SAM-180, plan v3 F-04).
// Header-only, no allocation, no locale: validation, code-point iteration,
// lossy counting and boundary-safe truncation for rendering and logs.
// Invalid sequences decode as U+FFFD and advance one byte (never trap).

#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fn {
namespace Utf8 {

inline constexpr char32_t kReplacement = 0xFFFDu;
inline constexpr char32_t kMaxCodePoint = 0x10FFFFu;

struct Decoded {
    char32_t point = kReplacement;
    uint8_t len = 1;
    constexpr bool operator==(const Decoded&) const noexcept = default;
};

// What: length of the UTF-8 sequence starting with lead byte b (0 on invalid).
// Low-level: table-free range check, no host verbs.
// Cost: O(1), no locks, constexpr.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no locks, constexpr.
// Source: —
// Since: —
constexpr uint8_t SeqLen(uint8_t b) noexcept {
    if (b < 0x80u) return 1;
    if (b >= 0xC2u && b <= 0xDFu) return 2;
    if (b >= 0xE0u && b <= 0xEFu) return 3;
    if (b >= 0xF0u && b <= 0xF4u) return 4;
    return 0;
}

// What: decode one code point at byte i, empty Option past the end.
// Low-level: range checks plus overlong/surrogate rejection, no host verbs.
// Cost: O(1), no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no locks.
// Source: —
// Since: —
inline Option<Decoded> DecodeAt(std::string_view s, size_t i) noexcept {
    if (i >= s.size()) return {};
    const uint8_t b0 = static_cast<uint8_t>(s[i]);
    const uint8_t want = SeqLen(b0);
    if (want == 0) return Option<Decoded>{Decoded{kReplacement, 1}};
    if (want == 1) return Option<Decoded>{Decoded{static_cast<char32_t>(b0), 1}};
    if (i + want > s.size()) return Option<Decoded>{Decoded{kReplacement, 1}};
    char32_t cp = static_cast<char32_t>(b0 & (want == 2 ? 0x1Fu : want == 3 ? 0x0Fu : 0x07u));
    for (uint8_t k = 1; k < want; ++k) {
        const uint8_t b = static_cast<uint8_t>(s[i + k]);
        if ((b & 0xC0u) != 0x80u) return Option<Decoded>{Decoded{kReplacement, 1}};
        cp = (cp << 6) | static_cast<char32_t>(b & 0x3Fu);
    }
    if (cp > kMaxCodePoint) return Option<Decoded>{Decoded{kReplacement, 1}};
    if (cp >= 0xD800u && cp <= 0xDFFFu) return Option<Decoded>{Decoded{kReplacement, 1}};
    if ((want == 2 && cp < 0x80u) || (want == 3 && cp < 0x800u) || (want == 4 && cp < 0x10000u))
        return Option<Decoded>{Decoded{kReplacement, 1}};
    return Option<Decoded>{Decoded{cp, want}};
}

// What: true when the whole view is well-formed UTF-8 (empty counts as valid).
// Low-level: DecodeAt sweep, no host verbs.
// Cost: O(n), no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n), no locks.
// Source: —
// Since: —
inline bool IsValid(std::string_view s) noexcept {
    size_t i = 0;
    while (i < s.size()) {
        auto d = DecodeAt(s, i);
        if (!d.HasValue()) return false;
        if (d.Value().point == kReplacement) {
            // A literal U+FFFD encodes as 3 bytes; a replacement result on a
            // well-formed encoding must re-decode to the same 3 bytes.
            if (d.Value().len != 3) return false;
            if (s.size() - i < 3 || static_cast<uint8_t>(s[i]) != 0xEFu ||
                static_cast<uint8_t>(s[i + 1]) != 0xBFu ||
                static_cast<uint8_t>(s[i + 2]) != 0xBDu)
                return false;
        }
        i += d.Value().len;
    }
    return true;
}

// What: code-point count, invalid bytes count as one replacement each.
// Low-level: DecodeAt sweep with one-byte lossy advance, no host verbs.
// Cost: O(n), no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n), no locks.
// Source: —
// Since: —
inline size_t Count(std::string_view s) noexcept {
    size_t n = 0;
    size_t i = 0;
    while (i < s.size()) {
        auto d = DecodeAt(s, i);
        if (!d.HasValue()) break;
        i += d.Value().len;
        ++n;
    }
    return n;
}

// What: longest prefix within max_bytes that ends on a code-point boundary.
// Low-level: backward scan over continuation bytes, no host verbs.
// Cost: O(sequence length), no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(sequence length), no locks.
// Source: —
// Since: —
inline std::string_view Truncate(std::string_view s, size_t max_bytes) noexcept {
    if (s.size() <= max_bytes) return s;
    if (max_bytes == 0) return {};
    // Walk back over continuation bytes to the lead byte of the cut sequence
    // (an ASCII cut lands on a lead byte immediately).
    size_t lead = max_bytes;
    while (lead > 0 && (static_cast<uint8_t>(s[lead]) & 0xC0u) == 0x80u) --lead;
    const uint8_t need = SeqLen(static_cast<uint8_t>(s[lead]));
    if (need == 0 || lead + need > max_bytes) return s.substr(0, lead);
    return s.substr(0, max_bytes);
}

// What: encode a code point into buf, returns bytes written (0 when invalid).
// Low-level: range checks plus surrogate rejection, no host verbs.
// Cost: O(1), no locks.
// Thread: any thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no locks.
// Source: —
// Since: —
inline size_t Encode(char32_t cp, char* buf, size_t cap) noexcept {
    if (cp > kMaxCodePoint || (cp >= 0xD800u && cp <= 0xDFFFu)) return 0;
    if (cp < 0x80u) {
        if (cap < 1) return 0;
        buf[0] = static_cast<char>(cp);
        return 1;
    }
    if (cp < 0x800u) {
        if (cap < 2) return 0;
        buf[0] = static_cast<char>(0xC0u | (cp >> 6));
        buf[1] = static_cast<char>(0x80u | (cp & 0x3Fu));
        return 2;
    }
    if (cp < 0x10000u) {
        if (cap < 3) return 0;
        buf[0] = static_cast<char>(0xE0u | (cp >> 12));
        buf[1] = static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu));
        buf[2] = static_cast<char>(0x80u | (cp & 0x3Fu));
        return 3;
    }
    if (cap < 4) return 0;
    buf[0] = static_cast<char>(0xF0u | (cp >> 18));
    buf[1] = static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu));
    buf[2] = static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu));
    buf[3] = static_cast<char>(0x80u | (cp & 0x3Fu));
    return 4;
}

} // namespace Utf8
} // namespace fn
