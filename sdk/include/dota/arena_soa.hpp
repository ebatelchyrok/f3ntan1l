#pragma once

#include "dota/query.hpp"
#include "dota/spaces.hpp"
#include "fn/vec.hpp"

#include <new>
#include <ranges>
#include <span>

namespace dota {

// WAVE3-REMOVE (plan_v3 B2-1): static per-frame surface stays for this wave;
// level contexts (dota::ctx::*) replace it in wave 3 — do not extend it,
// do not remove it here.
// Linear per-frame arena allocator: O(1) pointer bump, zero free() calls
class FrameArena {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
public:
    // NOTE (SAM-198 fix 4): [[deprecated]] after the template-head — MSVC
    // 19.44 rejects the attribute before `template <...>` (C2059).
    template <typename T>
    [[deprecated("Legacy static surface (SAM-198): use dota::ScratchScope; "
                 "removal in V3-24, see docs/api_migration.md")]]
    static std::span<T> AllocSpan(size_t count) noexcept {
        if (count == 0) return {};
        if (!detail::g_Api || !detail::g_Api->Arena_Alloc) return {};
        void* raw = detail::g_Api->Arena_Alloc(sizeof(T) * count, alignof(T));
        if (!raw) return {};
        T* ptr = static_cast<T*>(raw);
        for (size_t i = 0; i < count; ++i) {
            ::new (static_cast<void*>(ptr + i)) T{};
        }
        return {ptr, count};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    [[deprecated("Legacy static surface (SAM-198): use dota::ScratchScope; "
                 "removal in V3-24, see docs/api_migration.md")]]
    static void Reset() noexcept {
        if (detail::g_Api && detail::g_Api->Arena_Reset) {
            detail::g_Api->Arena_Reset();
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    [[deprecated("Legacy static surface (SAM-198): use dota::ScratchScope; "
                 "removal in V3-24, see docs/api_migration.md")]]
    static size_t UsedBytes() noexcept {
        return detail::g_Api && detail::g_Api->Arena_GetUsedBytes
                   ? detail::g_Api->Arena_GetUsedBytes()
                   : 0;
    }
};

// RAII watermark guard over FrameArena: automatically restores scratch offset on scope exit
class ScratchScope {
    size_t mark_   = 0;
    bool   active_ = false;

public:
    ScratchScope() noexcept
        : mark_((detail::g_Api != nullptr && detail::g_Api->Arena_SaveWatermark != nullptr)
                    ? detail::g_Api->Arena_SaveWatermark()
                    : 0),
          active_(detail::g_Api != nullptr && detail::g_Api->Arena_SaveWatermark != nullptr &&
                  detail::g_Api->Arena_RestoreWatermark != nullptr) {}

    ~ScratchScope() noexcept {
        if (active_ && detail::g_Api != nullptr && detail::g_Api->Arena_RestoreWatermark != nullptr) {
            detail::g_Api->Arena_RestoreWatermark(mark_);
        }
    }

    ScratchScope(const ScratchScope&) = delete;
    ScratchScope& operator=(const ScratchScope&) = delete;
    ScratchScope(ScratchScope&&) = delete;
    ScratchScope& operator=(ScratchScope&&) = delete;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    template <typename T>
    T* Alloc(size_t count = 1) noexcept {
        return AllocSpan<T>(count).data();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    template <typename T>
    std::span<T> AllocSpan(size_t count) noexcept {
        // Same bump as FrameArena::AllocSpan, inlined so the recommended
        // path does not call the deprecated static surface.
        if (count == 0) return {};
        if (!detail::g_Api || !detail::g_Api->Arena_Alloc) return {};
        void* raw = detail::g_Api->Arena_Alloc(sizeof(T) * count, alignof(T));
        if (!raw) return {};
        T* ptr = static_cast<T*>(raw);
        for (size_t i = 0; i < count; ++i) {
            ::new (static_cast<void*>(ptr + i)) T{};
        }
        return {ptr, count};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    size_t Mark() const noexcept { return mark_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    bool   IsActive() const noexcept { return active_; }
};

// WAVE3-REMOVE (plan_v3 B2-1): static world surface stays for this wave;
// level contexts (dota::ctx::*) replace it in wave 3 — do not extend it,
// do not remove it here.
namespace World {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy static entry (SAM-198): use dota::q::Heroes()/g.Heroes(); "
             "removal in V3-24, see docs/api_migration.md")]]
inline SoAEntityView SoA() noexcept {
    return detail::g_Api && detail::g_Api->World_GetSoAView
               ? detail::g_Api->World_GetSoAView()
               : SoAEntityView{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
[[deprecated("Legacy static entry (SAM-198): use g.Heroes()/dota::q; removal "
             "in V3-24, see docs/api_migration.md")]]
inline fn::TempVec<CHero, 16> EnemyHeroes() noexcept {
    fn::TempVec<CHero, 16> out;
    CHero me = ::dota::Heroes::GetLocal();
    auto my_team = me ? me.Team() : Enum::TeamNum::None;
    const auto all = ::dota::Heroes::All();
    if (all.Empty()) return out;

    for (CHero h : all) {
        auto t = h.Team();
        if (t != Enum::TeamNum::None && t != my_team) {
            out.Push(h);
        }
    }
    return out;
}

} // namespace World

namespace query {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline constexpr auto Alive = std::views::filter([](const auto& u) { return u.IsAlive(); });
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline constexpr auto Visible = std::views::filter([](const auto& u) { return !u.IsDormant(); });
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline constexpr auto RealHeroes = std::views::filter([](const auto& h) {
    return !h.IsIllusion() && !h.IsClone();
});

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline auto Within(WorldPos center, float radius) {
    const float r2 = radius * radius;
    return std::views::filter([center, r2](const auto& u) {
        const Vector uv = u.Pos().ValueOr(Vector{});
        const WorldPos p{uv.x, uv.y, uv.z};
        float dx = p.x - center.x, dy = p.y - center.y;
        return (dx * dx + dy * dy) <= r2;
    });
}

} // namespace query

} // namespace dota
