#pragma once

// Сгенерировано: just gen (IR 626e0ed66e41a841, Dota build 11300839). Не править.
// Typed schema views over SchemaSystem_001: every view resolves its
// field offsets once via Schema_ResolveOffsetByHash (Hash32 -> offset,
// host-side SchemaSystem_001 cache) and caches them per view object.
// No hardcoded offsets: hashes are recomputed from names (dota::Hash,
// FNV-1a), never stored. Roster:
// tools/codegen-cue/canonical_schema_views.cue (view + class + module
// + fields); C++ types: classTables.schemaTypes (GameIR kv tables).
// Reads go through Schema_ResolveRawPtr + cached offset; a dead handle,
// an unknown field, or an absent backend yields the fallback.

#include <cstdint>
#include <cstring>

#include "dota/detail/abi_autogen.hpp"
#include "dota/types.hpp"

namespace dota::views {

// -2 = offset not resolved yet; -1 = host does not know (module, class, field).
inline constexpr int32_t kOffsetUnresolved = -2;
inline constexpr int32_t kOffsetUnknown = -1;

namespace detail {
// Reads `n` bytes at (raw + off) into `out`. False on a dead handle, an
// unknown offset, or an absent backend — the caller keeps its fallback.
inline bool ReadRawAt(Handle h, int32_t off, void *out, size_t n) noexcept {
    if (!h.IsValid() || off < 0 || out == nullptr || n == 0) return false;
    const auto *api = dota::detail::g_Api;
    if (api == nullptr || api->Schema_ResolveRawPtr == nullptr) return false;
    const void *raw = api->Schema_ResolveRawPtr(h);
    if (raw == nullptr) return false;
    std::memcpy(out, static_cast<const uint8_t *>(raw) + off, n);
    return true;
}
} // namespace detail

struct BaseAbilityView {
    static constexpr Hash32 kModHash = Hash("client");
    static constexpr Hash32 kClassHash = Hash("C_DOTABaseAbility");

    explicit BaseAbilityView(Handle h) noexcept : h_(h) {}

    Handle h_{};
    mutable int32_t off_m_fCooldown_ = kOffsetUnresolved;
    mutable int32_t off_m_iLevel_ = kOffsetUnresolved;
    mutable int32_t off_m_iManaCost_ = kOffsetUnresolved;

    float Cooldown(float fallback = float{}) const noexcept { // C_DOTABaseAbility::m_fCooldown
        int32_t off = off_m_fCooldown_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_fCooldown_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_fCooldown"))
                : kOffsetUnknown;
        }
        float out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }

    int32_t Level(int32_t fallback = int32_t{}) const noexcept { // C_DOTABaseAbility::m_iLevel
        int32_t off = off_m_iLevel_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_iLevel_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_iLevel"))
                : kOffsetUnknown;
        }
        int32_t out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }

    int32_t ManaCost(int32_t fallback = int32_t{}) const noexcept { // C_DOTABaseAbility::m_iManaCost
        int32_t off = off_m_iManaCost_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_iManaCost_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_iManaCost"))
                : kOffsetUnknown;
        }
        int32_t out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }
};

struct BaseNpcView {
    static constexpr Hash32 kModHash = Hash("client");
    static constexpr Hash32 kClassHash = Hash("C_DOTA_BaseNPC");

    explicit BaseNpcView(Handle h) noexcept : h_(h) {}

    Handle h_{};
    mutable int32_t off_m_flMana_ = kOffsetUnresolved;
    mutable int32_t off_m_flManaRegen_ = kOffsetUnresolved;
    mutable int32_t off_m_flMaxMana_ = kOffsetUnresolved;

    float Mana(float fallback = float{}) const noexcept { // C_DOTA_BaseNPC::m_flMana
        int32_t off = off_m_flMana_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_flMana_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_flMana"))
                : kOffsetUnknown;
        }
        float out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }

    float ManaRegen(float fallback = float{}) const noexcept { // C_DOTA_BaseNPC::m_flManaRegen
        int32_t off = off_m_flManaRegen_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_flManaRegen_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_flManaRegen"))
                : kOffsetUnknown;
        }
        float out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }

    float MaxMana(float fallback = float{}) const noexcept { // C_DOTA_BaseNPC::m_flMaxMana
        int32_t off = off_m_flMaxMana_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_flMaxMana_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_flMaxMana"))
                : kOffsetUnknown;
        }
        float out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }
};

struct BuffView {
    static constexpr Hash32 kModHash = Hash("client");
    static constexpr Hash32 kClassHash = Hash("CDOTA_Buff");

    explicit BuffView(Handle h) noexcept : h_(h) {}

    Handle h_{};
    mutable int32_t off_m_flDuration_ = kOffsetUnresolved;
    mutable int32_t off_m_hCaster_ = kOffsetUnresolved;
    mutable int32_t off_m_iStackCount_ = kOffsetUnresolved;

    float Duration(float fallback = float{}) const noexcept { // CDOTA_Buff::m_flDuration
        int32_t off = off_m_flDuration_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_flDuration_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_flDuration"))
                : kOffsetUnknown;
        }
        float out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }

    Handle Caster(Handle fallback = Handle{}) const noexcept { // CDOTA_Buff::m_hCaster
        int32_t off = off_m_hCaster_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_hCaster_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_hCaster"))
                : kOffsetUnknown;
        }
        CHandle wire{};
        if (!detail::ReadRawAt(h_, off, &wire, sizeof(wire))) return fallback;
        const Handle got = wire.to_handle();
        return got.IsValid() ? got : fallback;
    }

    int32_t StackCount(int32_t fallback = int32_t{}) const noexcept { // CDOTA_Buff::m_iStackCount
        int32_t off = off_m_iStackCount_;
        if (off == kOffsetUnresolved) {
            const auto *api = dota::detail::g_Api;
            off = off_m_iStackCount_ = (api != nullptr && api->Schema_ResolveOffsetByHash != nullptr)
                ? api->Schema_ResolveOffsetByHash(kModHash, kClassHash, Hash("m_iStackCount"))
                : kOffsetUnknown;
        }
        int32_t out = fallback;
        detail::ReadRawAt(h_, off, &out, sizeof(out));
        return out;
    }
};

} // namespace dota::views
