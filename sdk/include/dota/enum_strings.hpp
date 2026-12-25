#pragma once

// SAM-177 (plan_v3 D-20/D-21): uniform string surface for every schema/KV/
// domain enum. Tables live in dota/generated/enum_strings.gen.hpp (emitted by
// tools/gen_enum_strings.py); this header holds the game-agnostic operations.
// Unknown values from a newer patch are preserved, never dropped:
// EnumFromUnderlying keeps the raw value, EnumToString prints Type(value).

#include "dota/generated/enum_strings.gen.hpp"
#include "fn/enum_info.hpp"
#include "fn/option.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <string_view>
#include <type_traits>

namespace dota {

// What: known enumerator spelling, or empty when the value is unknown
// (a newer patch value the committed tables do not list yet).
// Low-level: linear scan of fn::EnumInfo<E>::kRaw; pure header code.
// Cost: no allocation, no verbs, no locks; O(kCount) comparisons.
// Thread: any thread, any tick phase.
template <typename E>
requires(::fn::detail::EnumWithInfo<E>)
::fn::Option<std::string_view> EnumNameOf(E v) noexcept {
    using U = std::underlying_type_t<E>;
    const U raw = static_cast<U>(v);
    for (size_t i = 0; i < ::fn::EnumInfo<E>::kCount; ++i) {
        if (::fn::EnumInfo<E>::kRaw[i] == raw)
            return ::fn::Option<std::string_view>{::fn::EnumInfo<E>::kNames[i]};
    }
    return {};
}

// What: printable enum spelling; unknown values print as Type(value)
// (for example UnitOrder(87)) instead of a bare number or a crash.
// Low-level: EnumNameOf plus a StrBuf fallback; pure header code.
// Cost: no allocation, no verbs, no locks; truncates past 127 chars.
// Thread: any thread, any tick phase.
template <typename E>
requires(::fn::detail::EnumWithInfo<E>)
::fn::StrBuf<128> EnumToString(E v) noexcept {
    ::fn::StrBuf<128> out;
    if (auto name = EnumNameOf(v); name.HasValue()) {
        out.Append(*name);
        return out;
    }
    out.Append(::fn::EnumInfo<E>::kName);
    out.Append("(");
    if constexpr (std::is_signed_v<std::underlying_type_t<E>>)
        out.AppendInt(static_cast<int64_t>(v));
    else
        out.AppendUInt(static_cast<uint64_t>(v));
    out.Append(")");
    return out;
}

// What: enumerator spelling back to the enum; empty when the spelling is
// unknown (a newer patch name) so call sites fail closed.
// Low-level: linear scan of fn::EnumInfo<E>::kNames; pure header code.
// Cost: no allocation, no verbs, no locks; O(kCount) comparisons.
// Thread: any thread, any tick phase.
template <typename E>
requires(::fn::detail::EnumWithInfo<E>)
::fn::Option<E> EnumFromString(std::string_view s) noexcept {
    for (size_t i = 0; i < ::fn::EnumInfo<E>::kCount; ++i) {
        if (::fn::EnumInfo<E>::kNames[i] == s)
            return ::fn::Option<E>{static_cast<E>(::fn::EnumInfo<E>::kRaw[i])};
    }
    return {};
}

// What: raw underlying value back to the enum, always succeeding so values
// from a newer patch survive the round trip instead of being dropped.
// Low-level: plain static_cast; pure header code.
// Cost: no allocation, no verbs, no locks; constant time.
// Thread: any thread, any tick phase.
template <typename E, typename U>
requires(::fn::detail::EnumWithInfo<E> && std::is_integral_v<U>)
constexpr E EnumFromUnderlying(U v) noexcept {
    return static_cast<E>(v);
}

// What: compile-time hashed particle-name id (no dump table in the tree,
// so membership is not dump-checked yet; see ParseParticleId).
// Low-level: FNV-1a over the string; pure header code.
// Cost: no allocation, no verbs, no locks; constexpr.
// Thread: any thread, any tick phase.
struct ParticleId {
    uint32_t value = 0;

    constexpr ParticleId() noexcept = default;
    constexpr explicit ParticleId(uint32_t v) noexcept : value(v) {}

    static constexpr ParticleId Of(std::string_view s) noexcept {
        return ParticleId{::fn::Fnv1a32(s)};
    }

    constexpr bool operator==(const ParticleId &) const noexcept = default;
};

// What: compile-time hashed sound-name id (same dump caveat as ParticleId).
// Low-level: FNV-1a over the string; pure header code.
// Cost: no allocation, no verbs, no locks; constexpr.
// Thread: any thread, any tick phase.
struct SoundId {
    uint32_t value = 0;

    constexpr SoundId() noexcept = default;
    constexpr explicit SoundId(uint32_t v) noexcept : value(v) {}

    static constexpr SoundId Of(std::string_view s) noexcept {
        return SoundId{::fn::Fnv1a32(s)};
    }

    constexpr bool operator==(const SoundId &) const noexcept = default;
};

// What: particle script name to its id (hash only; no dump table committed).
// Low-level: FNV-1a over the string; pure header code.
// Cost: no allocation, no verbs, no locks; constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Costly — no allocation, no verbs, no locks; constexpr.
// Source: —
// Since: —
constexpr ParticleId ParseParticleId(std::string_view s) noexcept {
    return ParticleId::Of(s);
}

// What: sound script name to its id (hash only; no dump table committed).
// Low-level: FNV-1a over the string; pure header code.
// Cost: no allocation, no verbs, no locks; constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Costly — no allocation, no verbs, no locks; constexpr.
// Source: —
// Since: —
constexpr SoundId ParseSoundId(std::string_view s) noexcept {
    return SoundId::Of(s);
}

} // namespace dota
