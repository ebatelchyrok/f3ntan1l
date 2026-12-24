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

    [[deprecated("Legacy static surface (SAM-198): use dota::ScratchScope; "
                 "removal in V3-24, see docs/api_migration.md")]]
    static void Reset() noexcept {
        if (detail::g_Api && detail::g_Api->Arena_Reset) {
            detail::g_Api->Arena_Reset();
        }
    }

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

    template <typename T>
    T* Alloc(size_t count = 1) noexcept {
        return AllocSpan<T>(count).data();
    }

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

    size_t Mark() const noexcept { return mark_; }
    bool   IsActive() const noexcept { return active_; }
};

// SAM-216 (волна 3): World::SoA/EnemyHeroes удалены — сырой вид заменён
// SnapshotAcquire().cols (тот же верб World_GetSoAView), выборки юнитов —
// dota::q::Heroes()/g.Heroes() (см. docs/api_migration.md).

namespace query {

// What: range adaptor keeping only alive units (u.IsAlive()).
// Low-level: std::views::filter over unit ranges; no verbs.
// Cost: O(1) to compose, O(1) per element; no allocation.
// Thread: any (evaluated where the range is iterated).
inline constexpr auto Alive = std::views::filter([](const auto& u) { return u.IsAlive(); });
// What: range adaptor keeping only non-dormant units (!u.IsDormant()).
// Low-level: std::views::filter over unit ranges; no verbs.
// Cost: O(1) to compose, O(1) per element; no allocation.
// Thread: any (evaluated where the range is iterated).
inline constexpr auto Visible = std::views::filter([](const auto& u) { return !u.IsDormant(); });
// What: range adaptor keeping only real heroes (not an illusion, not a clone).
// Low-level: std::views::filter over hero ranges; no verbs.
// Cost: O(1) to compose, O(1) per element; no allocation.
// Thread: any (evaluated where the range is iterated).
inline constexpr auto RealHeroes = std::views::filter([](const auto& h) {
    return !h.IsIllusion() && !h.IsClone();
});

// What: range adaptor factory keeping units within a 2D radius of center.
// Low-level: std::views::filter over unit ranges; position via u.Pos().ValueOr.
// Cost: O(1) to compose, O(1) per element (one 2D distance compare); no allocation.
// Thread: any (evaluated where the range is iterated).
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
