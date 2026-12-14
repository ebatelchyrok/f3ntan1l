#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'flagbearer_creep' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class FlagbearerCreepAuraEffect : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FlagbearerCreepAuraEffect;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGold, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusXp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXp, lvl); }
    Duration BonusMagicResistancePerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusMagicResistancePerInterval, lvl); }
    float MaximumIntervals(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaximumIntervals, lvl); }
    float TotalMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalMagicResistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FlagbearerCreepAuraEffect) == sizeof(CAbilityBase) && __is_trivially_copyable(FlagbearerCreepAuraEffect), "FlagbearerCreepAuraEffect must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
