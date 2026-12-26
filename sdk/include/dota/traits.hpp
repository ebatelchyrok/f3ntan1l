#pragma once

#include "dota/entities.hpp"
#include "dota/generated/domain_ids.gen.hpp"

namespace dota::traits {

struct INuke {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Hash32 kAbilityDamageKey = Hash("abilitydamage");

    CAbility         ability{};
    float            raw_damage_override = -1.0f;
    Enum::DamageType damage_type         = Enum::DamageType::Magical;
    float            projectile_speed    = 0.0f;
    float            cast_delay          = 0.0f;

    float RawDamage(CNPC /*target*/ = {}) const noexcept {
        if (raw_damage_override >= 0.0f) return raw_damage_override;
        if (!ability || !detail::g_Api || !detail::g_Api->Data_EvalAbilitySpecial) return 0.0f;
        // SAM-84: спешлы сущностей — только из игрового потока.
        ::dota::jobs::ll::assert_main_thread("entity special read off the game thread");
        float dmg = detail::g_Api->Data_EvalAbilitySpecial(
            ability.Id(), static_cast<Hash32>(SpecialKey::Damage), -1);
        if (dmg <= 0.0f) {
            dmg = detail::g_Api->Data_EvalAbilitySpecial(ability.Id(), kAbilityDamageKey, -1);
        }
        return dmg;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float EffectiveDamage(CNPC target) const noexcept {
        if (!ability || !target) return 0.0f;
        if (detail::g_Api && detail::g_Api->Traits_CalcEffectiveDamage) {
            return detail::g_Api->Traits_CalcEffectiveDamage(ability.Id(), target.Id());
        }
        return RawDamage(target);
    }

    // Unit: Damage (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Damage EffectiveDamageTyped(CNPC target) const noexcept {
        return Damage{EffectiveDamage(target)};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float TimeToImpact(Vector target_pos) const noexcept {
        if (!ability) return 0.0f;
        float delay = cast_delay > 0.0f ? cast_delay : ability.CastPoint();
        if (projectile_speed > 1.0f) {
            CNPC owner = ability.GetOwnerNPC();
            if (owner) {
                delay += owner.Pos().ValueOr(Vector{}).Dist2D(target_pos) /
                         projectile_speed;
            }
        }
        return delay;
    }
};

struct IDisable {
    CAbility ability{};
    bool     breaks_channel            = false;
    bool     pierces_debuff_immunity   = false;
    bool     is_instant_hex_or_silence = false;
    float    base_duration             = 0.0f;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float EffectiveDuration(CNPC target) const noexcept {
        if (!ability || !target) return 0.0f;
        if (detail::g_Api && detail::g_Api->Traits_CalcEffectiveDuration) {
            return detail::g_Api->Traits_CalcEffectiveDuration(ability.Id(), target.Id());
        }
        float resist = target.GetStatusResistance();
        return base_duration * (1.0f - (resist > 0.0f && resist < 0.99f ? resist : 0.0f));
    }

    // Unit: Duration (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Duration EffectiveDurationTyped(CNPC target) const noexcept {
        return Duration{EffectiveDuration(target)};
    }
};

struct IShieldOrSave {
    CAbility ability{};
    bool     dispels_basic          = false;
    bool     dispels_strong         = false;
    bool     grants_invulnerability = false;
    float    absorb_capacity        = 0.0f;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float AbsorbCapacity() const noexcept { return absorb_capacity; }
    // Unit: Health (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Health AbsorbCapacityTyped() const noexcept { return Health{static_cast<int32_t>(absorb_capacity)}; }
};

struct IDisplacement {
    CAbility ability{};
    float    max_reach          = 0.0f;
    bool     dodges_projectiles = false;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float    MaxReach() const noexcept { return max_reach; }
    // Unit: Distance (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Distance MaxReachTyped() const noexcept { return Distance{max_reach}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool     DodgesProjectiles() const noexcept { return dodges_projectiles; }
};

struct IHeal {
    CAbility ability{};
    float    base_heal = 0.0f;
    bool     is_aoe    = false;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float EffectiveHeal(CNPC target) const noexcept {
        if (!ability || !target) return 0.0f;
        return base_heal;
    }

    // Unit: Health (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Health EffectiveHealTyped(CNPC target) const noexcept {
        return Health{static_cast<int32_t>(EffectiveHeal(target))};
    }
};

struct IManaRestore {
    CAbility ability{};
    float    base_mana = 0.0f;
    bool     is_aoe    = false;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    float Amount() const noexcept { return base_mana; }
    // Unit: Mana (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Mana  AmountTyped() const noexcept { return Mana{base_mana}; }
};

namespace detail_traits {

template <typename TraitT>
bool TryConvertDescriptor(CAbility ab, const TraitDescriptor& d, TraitT& out) noexcept {
    if constexpr (std::is_same_v<TraitT, INuke>) {
        if (!d.is_nuke) return false;
        out = INuke{ab, d.raw_damage, d.damage_type, d.projectile_speed, d.cast_delay};
        return true;
    } else if constexpr (std::is_same_v<TraitT, IDisable>) {
        if (!d.is_disable) return false;
        out = IDisable{ab, d.breaks_channel, d.pierces_debuff_immunity, d.is_instant_hex_or_silence, d.disable_duration};
        return true;
    } else if constexpr (std::is_same_v<TraitT, IShieldOrSave>) {
        if (!d.is_shield_or_save) return false;
        out = IShieldOrSave{ab, d.dispels_basic, d.dispels_strong, d.grants_invulnerability, d.absorb_capacity};
        return true;
    } else if constexpr (std::is_same_v<TraitT, IDisplacement>) {
        if (!d.is_displacement) return false;
        out = IDisplacement{ab, d.max_reach, d.dodges_projectiles};
        return true;
    } else if constexpr (std::is_same_v<TraitT, IHeal>) {
        if (!d.is_heal) return false;
        out = IHeal{ab, d.heal_amount, false};
        return true;
    } else if constexpr (std::is_same_v<TraitT, IManaRestore>) {
        if (!d.is_mana_restore) return false;
        out = IManaRestore{ab, d.mana_restore_amount, false};
        return true;
    } else {
        return false;
    }
}

} // namespace detail_traits

} // namespace dota::traits

namespace dota {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename TraitT>
// COFF-safe core: writes into caller-provided storage, returns count.
// No shared static buffer: safe under fn::par and re-entrant calls.
inline size_t CNPC::QueryCapabilitiesInto(std::span<TraitT> out, bool only_castable) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Traits_ClassifyAbility || !h_.IsValid() || out.empty()) return 0;

    Handle ab_handles[64]{};
    size_t count = 0;

    if (detail::g_Api->NPC_GetAbilities) {
        count += detail::g_Api->NPC_GetAbilities(h_, ab_handles, 32);
    }
    if (detail::g_Api->NPC_GetItems && count < 64) {
        count += detail::g_Api->NPC_GetItems(h_, ab_handles + count, 64 - count);
    }
    if (count > 64) count = 64;

    float mana = Mana().ValueOr(0.0f);
    size_t out_n = 0;
    for (size_t i = 0; i < count && out_n < out.size(); ++i) {
        CAbility ab(ab_handles[i]);
        if (!ab) continue;
        if (only_castable && !ab.IsCastable(mana)) continue;

        TraitDescriptor desc{};
        if (!detail::g_Api->Traits_ClassifyAbility(ab.Id(), &desc)) continue;

        TraitT item{};
        if (traits::detail_traits::TryConvertDescriptor(ab, desc, item)) {
            out[out_n++] = item;
        }
    }
    return out_n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename TraitT>
// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<TraitT, 32> CNPC::QueryCapabilitiesVec(bool only_castable) const noexcept {
    fn::Vec<TraitT, 32> s;
    TraitT buf[32]{};
    const size_t n = QueryCapabilitiesInto(std::span<TraitT>(buf, 32), only_castable);
    for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
    return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename TraitT>
[[deprecated("Use QueryCapabilitiesInto(out, ...) or QueryCapabilitiesVec(...): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const TraitT> CNPC::QueryCapabilities(bool only_castable) const noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<TraitT, 32> s_out{};
    const size_t n = QueryCapabilitiesInto(std::span<TraitT>(s_out.data(), s_out.size()), only_castable);
    return {s_out.data(), n};
}

} // namespace dota
