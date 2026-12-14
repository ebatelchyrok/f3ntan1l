#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ice_shaman' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class IceShamanIncendiaryBomb : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::IceShamanIncendiaryBomb;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    float BuildingDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingDamagePct, lvl); }
    float HealthThresholdPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThresholdPct, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThresholdPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(IceShamanIncendiaryBomb) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(IceShamanIncendiaryBomb), "IceShamanIncendiaryBomb must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
