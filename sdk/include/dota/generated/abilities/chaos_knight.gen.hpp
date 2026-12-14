#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'chaos_knight' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ChaosKnightChaosBolt : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightChaosBolt;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ChaosBoltSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChaosBoltSpeed, lvl); }
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    float StunMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunMin, lvl); }
    float StunMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunMax, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    Distance FakeBoltDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FakeBoltDistance, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    float IllusionDamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageReductionPct, lvl); }
    float BounceRangePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceRangePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMin, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChaosKnightChaosBolt) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChaosKnightChaosBolt), "ChaosKnightChaosBolt must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChaosKnightChaosStrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightChaosStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Chance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Chance, lvl); }
    float CritMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMin, lvl); }
    float CritMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMax, lvl); }
    float Lifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    float CreepMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMultiplier, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChaosKnightChaosStrike) == sizeof(CAbilityBase) && __is_trivially_copyable(ChaosKnightChaosStrike), "ChaosKnightChaosStrike must stay a CAbilityBase-sized trivially copyable wrapper");
class ChaosKnightInnateSpellRefund : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightInnateSpellRefund;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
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
static_assert(sizeof(ChaosKnightInnateSpellRefund) == sizeof(CAbilityBase) && __is_trivially_copyable(ChaosKnightInnateSpellRefund), "ChaosKnightInnateSpellRefund must stay a CAbilityBase-sized trivially copyable wrapper");
class ChaosKnightPhantasm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightPhantasm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float ImagesCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesCount, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float OutgoingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamageTooltip, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    float IncomingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamageTooltip, lvl); }
    Duration InvulnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulnDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    float BonusIllusionChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIllusionChance, lvl); }
    float BonusIllusionCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIllusionCount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChaosKnightPhantasm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ChaosKnightPhantasm), "ChaosKnightPhantasm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ChaosKnightPhantasmagoria : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightPhantasmagoria;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float DamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChaosKnightPhantasmagoria) == sizeof(CAbilityBase) && __is_trivially_copyable(ChaosKnightPhantasmagoria), "ChaosKnightPhantasmagoria must stay a CAbilityBase-sized trivially copyable wrapper");
class ChaosKnightRealityRift : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightRealityRift;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Percentage() const noexcept { return ReadField<float>(schema::FieldId::m_flPercentage); } // m_flPercentage
    Handle RiftIllusion() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRiftIllusion); } // m_hRiftIllusion
    float PiercesImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesImmunity, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance PullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistance, lvl); }
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AdditionalDebuffDurationPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AdditionalDebuffDurationPercent, lvl); }
    Duration AdditionalDebuffDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AdditionalDebuffDurationTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChaosKnightRealityRift) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChaosKnightRealityRift), "ChaosKnightRealityRift must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChaosKnightReinsOfChaos : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ChaosKnightReinsOfChaos;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusIllusionChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIllusionChance, lvl); }
    float BonusIllusionCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIllusionCount, lvl); }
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
static_assert(sizeof(ChaosKnightReinsOfChaos) == sizeof(CAbilityBase) && __is_trivially_copyable(ChaosKnightReinsOfChaos), "ChaosKnightReinsOfChaos must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
