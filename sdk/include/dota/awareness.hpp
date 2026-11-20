#pragma once

#include "dota/entities.hpp"
#include "fn/core_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <string_view>
#include <type_traits>

namespace dota::awareness {

struct LastSeenInfo {
    Handle   hero{};
    WorldPos pos{};
    Vec3     velocity{};
    float    game_time        = 0.0f;
    float    fow_duration     = 0.0f;
    float    max_reach_radius = 0.0f;
    float    last_hp          = 0.0f;
    float    last_mana        = 0.0f;
    bool     is_in_fow        = false;
    bool     is_valid         = false;

    constexpr Duration TimeSinceSeen() const noexcept { return Duration{fow_duration}; }
    constexpr Distance MaxPossibleRadius() const noexcept { return Distance{max_reach_radius}; }
    constexpr CHero Hero() const noexcept { return CHero(hero); }
    constexpr explicit operator bool() const noexcept { return is_valid; }
    constexpr bool operator==(const LastSeenInfo&) const noexcept = default;
};

inline fn::Option<LastSeenInfo> LastSeen(CEntity hero) noexcept {
    if (!hero || !detail::g_Api || !detail::g_Api->Awareness_GetLastSeen) return {};
    LastSeenInfoAbi abi{};
    if (!detail::g_Api->Awareness_GetLastSeen(hero.Id(), &abi) || !abi.is_valid) return {};
    return LastSeenInfo{
        abi.hero,
        WorldPos{abi.last_pos.x, abi.last_pos.y, abi.last_pos.z},
        abi.last_velocity,
        abi.last_seen_game_time,
        abi.fow_duration,
        abi.max_reach_radius,
        abi.last_hp,
        abi.last_mana,
        abi.is_in_fow,
        abi.is_valid,
    };
}

inline Duration EstimatedCooldown(CAbility abil) noexcept {
    if (!abil || !detail::g_Api || !detail::g_Api->Awareness_GetEstimatedCooldown) {
        return Duration{0.0f};
    }
    const float cd = detail::g_Api->Awareness_GetEstimatedCooldown(abil.Id());
    return Duration{cd > 0.0f ? cd : 0.0f};
}

inline bool IsConfirmedRealHero(CEntity hero) noexcept {
    if (!hero || !detail::g_Api || !detail::g_Api->Awareness_IsConfirmedRealHero) return false;
    return detail::g_Api->Awareness_IsConfirmedRealHero(hero.Id());
}

inline bool IsSuspectedIllusion(CEntity hero) noexcept {
    if (!hero) return false;
    if (detail::g_Api && detail::g_Api->NPC_IsIllusion && detail::g_Api->NPC_IsIllusion(hero.Id())) {
        return true;
    }
    return !IsConfirmedRealHero(hero);
}

} // namespace dota::awareness

namespace dota {

/** Reload-persistent POD state keyed by Hash64 across COFF .obj / DLL hot-reloads. */
template <typename T>
class HotState {
    static_assert(std::is_trivially_copyable_v<T>,
                  "dota::HotState<T> requires trivially copyable POD state");

    static constexpr uint32_t kTypeTag =
        static_cast<uint32_t>((sizeof(T) * 2654435761ULL) ^ alignof(T));

    Hash64       key_hash_  = 0;
    T            default_val_;
    mutable T    fallback_;
    mutable T*   ptr_       = nullptr;
    mutable bool restored_  = false;
    mutable bool bound_     = false;
    mutable bool destroyed_ = false;

    void EnsureBound() const noexcept {
        if (destroyed_ || bound_) return;
        if (!detail::g_Api || !detail::g_Api->HotState_GetOrCreate) return;

        bound_ = true;
        bool existed = false;
        void* raw = detail::g_Api->HotState_GetOrCreate(
            key_hash_, sizeof(T), alignof(T), kTypeTag, &existed);
        if (raw) {
            ptr_      = static_cast<T*>(raw);
            restored_ = existed;
            if (!existed) {
                ::new (raw) T(default_val_);
            }
        } else {
            ptr_      = nullptr;
            restored_ = false;
            fallback_ = default_val_;
        }
    }

public:
    HotState(Hash64 key_hash, const T& default_val = T{}) noexcept
        : key_hash_(key_hash), default_val_(default_val), fallback_(default_val) {
        EnsureBound();
    }

    HotState(std::string_view key, const T& default_val = T{}) noexcept
        : HotState(Hash64Str(key), default_val) {}

    T& Get() noexcept {
        EnsureBound();
        return ptr_ ? *ptr_ : fallback_;
    }

    const T& Get() const noexcept {
        EnsureBound();
        return ptr_ ? *ptr_ : fallback_;
    }

    T*       operator->() noexcept { return &Get(); }
    const T* operator->() const noexcept { return &Get(); }
    T&       operator*() noexcept { return Get(); }
    const T& operator*() const noexcept { return Get(); }

    bool RestoredFromHotReload() const noexcept {
        EnsureBound();
        return restored_;
    }

    void Reset(const T& val = T{}) noexcept {
        destroyed_   = false;
        default_val_ = val;
        EnsureBound();
        if (ptr_) {
            *ptr_ = val;
        } else {
            fallback_ = val;
        }
        restored_ = false;
    }

    void DestroyPersistent() noexcept {
        if (detail::g_Api && detail::g_Api->HotState_Remove) {
            detail::g_Api->HotState_Remove(key_hash_);
        }
        ptr_       = nullptr;
        restored_  = false;
        bound_     = false;
        destroyed_ = true;
        fallback_  = default_val_;
    }

    constexpr Hash64 KeyHash() const noexcept { return key_hash_; }
};

} // namespace dota
