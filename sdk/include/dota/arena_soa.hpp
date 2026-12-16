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
    template <typename T>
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

    static void Reset() noexcept {
        if (detail::g_Api && detail::g_Api->Arena_Reset) {
            detail::g_Api->Arena_Reset();
        }
    }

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
        return FrameArena::AllocSpan<T>(count);
    }

    size_t Mark() const noexcept { return mark_; }
    bool   IsActive() const noexcept { return active_; }
};

// WAVE3-REMOVE (plan_v3 B2-1): static world surface stays for this wave;
// level contexts (dota::ctx::*) replace it in wave 3 — do not extend it,
// do not remove it here.
namespace World {

inline SoAEntityView SoA() noexcept {
    return detail::g_Api && detail::g_Api->World_GetSoAView
               ? detail::g_Api->World_GetSoAView()
               : SoAEntityView{};
}

inline nx::TempVec<CHero, 16> EnemyHeroes() noexcept {
    nx::TempVec<CHero, 16> out;
    CHero me = LocalHero();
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

inline constexpr auto Alive = std::views::filter([](const auto& u) { return u.IsAlive(); });
inline constexpr auto Visible = std::views::filter([](const auto& u) { return !u.IsDormant(); });
inline constexpr auto RealHeroes = std::views::filter([](const auto& h) {
    return !h.IsIllusion() && !h.IsClone();
});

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
