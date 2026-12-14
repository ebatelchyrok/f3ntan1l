#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'satyr_trickster' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SatyrTricksterPurge : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SatyrTricksterPurge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float TargetTime() const noexcept { return ReadField<float>(schema::FieldId::m_flTargetTime); } // m_flTargetTime
    float PurgeRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeRate, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BaseSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseSlow, lvl); }
    Damage SummonDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SummonDamage, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SatyrTricksterPurge) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SatyrTricksterPurge), "SatyrTricksterPurge must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
