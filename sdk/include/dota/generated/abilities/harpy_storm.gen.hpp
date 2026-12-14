#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'harpy_storm' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class HarpyStormChainLightning : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::HarpyStormChainLightning;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage InitialDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::InitialDamage, lvl); }
    Distance JumpRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpRange, lvl); }
    Duration JumpDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDelay, lvl); }
    float DamagePercentLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercentLoss, lvl); }
    float MaxTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTargets, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaxTargets, lvl); }
};
static_assert(sizeof(HarpyStormChainLightning) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(HarpyStormChainLightning), "HarpyStormChainLightning must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
