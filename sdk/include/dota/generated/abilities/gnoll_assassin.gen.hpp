#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'gnoll_assassin' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class GnollAssassinEnvenomedWeapon : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GnollAssassinEnvenomedWeapon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration NonHeroDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NonHeroDuration, lvl); }
    Duration HeroDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroDuration, lvl); }
    float RegenReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenReduction, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenReduction, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NonHeroDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GnollAssassinEnvenomedWeapon) == sizeof(CAbilityBase) && __is_trivially_copyable(GnollAssassinEnvenomedWeapon), "GnollAssassinEnvenomedWeapon must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
