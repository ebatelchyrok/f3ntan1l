#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'beastmaster_hawk' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BeastmasterHawkDive : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BeastmasterHawkDive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle SummonRaptorAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSummonRaptorAbility); } // m_hSummonRaptorAbility
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BeastmasterHawkDive) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BeastmasterHawkDive), "BeastmasterHawkDive must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BeastmasterHawkInvisibility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BeastmasterHawkInvisibility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BeastmasterHawkInvisibility) == sizeof(CAbilityBase) && __is_trivially_copyable(BeastmasterHawkInvisibility), "BeastmasterHawkInvisibility must stay a CAbilityBase-sized trivially copyable wrapper");
class BeastmasterHawkPerch : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BeastmasterHawkPerch;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float PerchFlightHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchFlightHeight, lvl); }
    float PerchTreeHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchTreeHeight, lvl); }
    float FlightSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlightSpeed, lvl); }
    float PerchingTreeHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchingTreeHeight, lvl); }
    float PerchedSpotHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchedSpotHeight, lvl); }
    float TopLevelHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TopLevelHeight, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BeastmasterHawkPerch) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BeastmasterHawkPerch), "BeastmasterHawkPerch must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
