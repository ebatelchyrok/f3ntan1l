#pragma once

#include "dota/entities.hpp"
#include "dota/query.hpp"
#include "fn/option.hpp"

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

    // Unit: Duration (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Duration TimeSinceSeen() const noexcept { return Duration{fow_duration}; }
    // Unit: Distance (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Distance MaxPossibleRadius() const noexcept { return Distance{max_reach_radius}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr CHero Hero() const noexcept { return CHero(hero); }
    constexpr explicit operator bool() const noexcept { return is_valid; }
    constexpr bool operator==(const LastSeenInfo&) const noexcept = default;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: Duration (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Duration EstimatedCooldown(CAbility abil) noexcept {
    if (!abil || !detail::g_Api || !detail::g_Api->Awareness_GetEstimatedCooldown) {
        return Duration{0.0f};
    }
    const float cd = detail::g_Api->Awareness_GetEstimatedCooldown(abil.Id());
    return Duration{cd > 0.0f ? cd : 0.0f};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsConfirmedRealHero(CEntity hero) noexcept {
    if (!hero || !detail::g_Api || !detail::g_Api->Awareness_IsConfirmedRealHero) return false;
    return detail::g_Api->Awareness_IsConfirmedRealHero(hero.Id());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsSuspectedIllusion(CEntity hero) noexcept {
    if (!hero) return false;
    if (detail::g_Api && detail::g_Api->NPC_IsIllusion && detail::g_Api->NPC_IsIllusion(hero.Id())) {
        return true;
    }
    return !IsConfirmedRealHero(hero);
}

// ---- High sugar (SAM-76): fog-aware iteration with validity+age gate ----
//
// Low-level equivalent — ручной LastSeen-цикл, как в
// plugins/sam68_tinker_farm.cpp:118-127, plugins/safe_auto_farmer.cpp:176-205
// или plugins/sam68_ward_tri.cpp:42-56:
//
//   for (CHero e : World::Heroes().EnemiesOf(me).Alive()) {
//     auto seen = awareness::LastSeen(e);
//     if (!seen || !seen->is_valid) continue;
//     if (seen->TimeSinceSeen() > 15.0_s) continue;
//     ... seen->pos, seen->MaxPossibleRadius() ...
//   }
//
// Sugar убирает 4 строки гейта на цикл и чинит их классы ошибок: пропущенная
// проверка is_valid (протухший стор читается как живой), пропущенный возраст
// (минутной давности позиция — как текущая). Политики остаются у автора:
// is_in_fow-фильтр, радиусы и веса — внутри fn, видны LastSeenInfo целиком.
// Опрос — чтение; подписок, кэшей и скрытого состояния нет. Компонуется с
// query-цепочками: стрим собирается обычным Where/EnemiesOf/Alive снаружи.
template <typename T, size_t Cap, typename Fn>
  requires(std::is_convertible_v<const T &, CEntity> &&
           std::is_invocable_v<Fn, const T &, const LastSeenInfo &>)
inline void ForSeen(const UnitStream<T, Cap> &units, Duration max_age,
                    Fn &&fn) noexcept(std::is_nothrow_invocable_v<
                                       Fn, const T &, const LastSeenInfo &>) {
    for (const T &u : units) {
        auto seen = LastSeen(u);
        if (!seen || !seen->is_valid) continue;
        if (seen->TimeSinceSeen() > max_age) continue;
        fn(u, *seen);
    }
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Get() const noexcept {
        EnsureBound();
        return ptr_ ? *ptr_ : fallback_;
    }

    T*       operator->() noexcept { return &Get(); }
    const T* operator->() const noexcept { return &Get(); }
    T&       operator*() noexcept { return Get(); }
    const T& operator*() const noexcept { return Get(); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Hash64 KeyHash() const noexcept { return key_hash_; }
};

} // namespace dota
