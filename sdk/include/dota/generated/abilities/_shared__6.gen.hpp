#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group '_shared__6' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DotaBaseAbility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DotaBaseAbility;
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
static_assert(sizeof(DotaBaseAbility) == sizeof(CAbilityBase) && __is_trivially_copyable(DotaBaseAbility), "DotaBaseAbility must stay a CAbilityBase-sized trivially copyable wrapper");
class DotaEmptyAbility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DotaEmptyAbility;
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
static_assert(sizeof(DotaEmptyAbility) == sizeof(CAbilityBase) && __is_trivially_copyable(DotaEmptyAbility), "DotaEmptyAbility must stay a CAbilityBase-sized trivially copyable wrapper");
class EarthshakerSpiritCairn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EarthshakerSpiritCairn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance FissureRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FissureRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FissureRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthshakerSpiritCairn) == sizeof(CAbilityBase) && __is_trivially_copyable(EarthshakerSpiritCairn), "EarthshakerSpiritCairn must stay a CAbilityBase-sized trivially copyable wrapper");
class EimermoleMinersaura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EimermoleMinersAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float RestorationReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorationReduction, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EimermoleMinersaura) == sizeof(CAbilityBase) && __is_trivially_copyable(EimermoleMinersaura), "EimermoleMinersaura must stay a CAbilityBase-sized trivially copyable wrapper");
class EimermoleMinersslam : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EimermoleMinersSlam;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float PulseCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PulseCount, lvl); }
    Duration PulseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseInterval, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EimermoleMinersslam) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EimermoleMinersslam), "EimermoleMinersslam must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ElderTitanFundamentalFury_2 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanFundamentalFury_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(ElderTitanFundamentalFury_2) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanFundamentalFury_2), "ElderTitanFundamentalFury_2 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ElderTitanFundamentalFurySpirit_2 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanFundamentalFurySpirit_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(ElderTitanFundamentalFurySpirit_2) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanFundamentalFurySpirit_2), "ElderTitanFundamentalFurySpirit_2 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ElderTitanFundamentalfury : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanFundamentalFury;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float MovePctCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctCreeps, lvl); }
    float MovePctHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctHeroes, lvl); }
    float ArmorCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorCreeps, lvl); }
    float ArmorHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorHeroes, lvl); }
    float MovePctCap(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctCap, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ElderTitanFundamentalfury) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanFundamentalfury), "ElderTitanFundamentalfury must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ElderTitanFundamentalfurySpirit : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanFundamentalFurySpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float MovePctCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctCreeps, lvl); }
    float MovePctHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctHeroes, lvl); }
    float ArmorCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorCreeps, lvl); }
    float ArmorHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorHeroes, lvl); }
    float MovePctCap(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctCap, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ElderTitanFundamentalfurySpirit) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanFundamentalfurySpirit), "ElderTitanFundamentalfurySpirit must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ElderTitanTipTheScales : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanTipTheScales;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBonus, lvl); }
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
static_assert(sizeof(ElderTitanTipTheScales) == sizeof(CAbilityBase) && __is_trivially_copyable(ElderTitanTipTheScales), "ElderTitanTipTheScales must stay a CAbilityBase-sized trivially copyable wrapper");
class EmberSpiritImmolation_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritImmolation_2;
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
static_assert(sizeof(EmberSpiritImmolation_2) == sizeof(CAbilityBase) && __is_trivially_copyable(EmberSpiritImmolation_2), "EmberSpiritImmolation_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class EmberspiritImmolation : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritImmolation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EmberspiritImmolation) == sizeof(CAbilityBase) && __is_trivially_copyable(EmberspiritImmolation), "EmberspiritImmolation must stay a CAbilityBase-sized trivially copyable wrapper");
class EnchantressRabblerouser : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressRabbleRouser;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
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
static_assert(sizeof(EnchantressRabblerouser) == sizeof(CAbilityBase) && __is_trivially_copyable(EnchantressRabblerouser), "EnchantressRabblerouser must stay a CAbilityBase-sized trivially copyable wrapper");
class EnigmaInnateEventhorizon : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaInnateEventHorizon;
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
static_assert(sizeof(EnigmaInnateEventhorizon) == sizeof(CAbilityBase) && __is_trivially_copyable(EnigmaInnateEventhorizon), "EnigmaInnateEventhorizon must stay a CAbilityBase-sized trivially copyable wrapper");
class FacelessvoidInnateDistortionfield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidInnateDistortionField;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    uintptr_t CachedDependencyAbility() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strCachedDependencyAbility); } // m_strCachedDependencyAbility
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
static_assert(sizeof(FacelessvoidInnateDistortionfield) == sizeof(CAbilityBase) && __is_trivially_copyable(FacelessvoidInnateDistortionfield), "FacelessvoidInnateDistortionfield must stay a CAbilityBase-sized trivially copyable wrapper");
class FacelessVoidInnateTimeWalkBacktrackDuration : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidInnateTimeWalkBacktrackDuration;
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
static_assert(sizeof(FacelessVoidInnateTimeWalkBacktrackDuration) == sizeof(CAbilityBase) && __is_trivially_copyable(FacelessVoidInnateTimeWalkBacktrackDuration), "FacelessVoidInnateTimeWalkBacktrackDuration must stay a CAbilityBase-sized trivially copyable wrapper");
class FillerAbility_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FillerAbility_2;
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
static_assert(sizeof(FillerAbility_2) == sizeof(CAbilityBase) && __is_trivially_copyable(FillerAbility_2), "FillerAbility_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class Fillerability : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FillerAbility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Health HpHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpHeal, lvl); }
    Health MpHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::MpHeal, lvl); }
    float HpHealGrowth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpHealGrowth, lvl); }
    float MpHealGrowth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MpHealGrowth, lvl); }
    float HpHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpHealPct, lvl); }
    float MpHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MpHealPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration InitialCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialCooldown, lvl); }
    float BaseXp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseXp, lvl); }
    float BonusXp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXp, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Fillerability) == sizeof(CAbilityBase) && __is_trivially_copyable(Fillerability), "Fillerability must stay a CAbilityBase-sized trivially copyable wrapper");
class FillerTooltip : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FillerTooltip;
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
static_assert(sizeof(FillerTooltip) == sizeof(CAbilityBase) && __is_trivially_copyable(FillerTooltip), "FillerTooltip must stay a CAbilityBase-sized trivially copyable wrapper");
class FireworkMine : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FireworkMine;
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
static_assert(sizeof(FireworkMine) == sizeof(CAbilityBase) && __is_trivially_copyable(FireworkMine), "FireworkMine must stay a CAbilityBase-sized trivially copyable wrapper");
class FrogmenRiverbornAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FrogmenRiverbornAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Damage BonusOutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusOutgoingDamage, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusOutgoingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FrogmenRiverbornAura) == sizeof(CAbilityBase) && __is_trivially_copyable(FrogmenRiverbornAura), "FrogmenRiverbornAura must stay a CAbilityBase-sized trivially copyable wrapper");
class FrogmenWaterbubbleBase : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FrogmenWaterBubbleBase;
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
static_assert(sizeof(FrogmenWaterbubbleBase) == sizeof(CAbilityBase) && __is_trivially_copyable(FrogmenWaterbubbleBase), "FrogmenWaterbubbleBase must stay a CAbilityBase-sized trivially copyable wrapper");
class FurionNaturesProfit : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FurionNaturesProfit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float InitialSpawnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialSpawnTime, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BagsPerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BagsPerTick, lvl); }
    Duration TreeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeDuration, lvl); }
    Distance MinThrowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinThrowRange, lvl); }
    Distance MaxThrowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxThrowRange, lvl); }
    float HeroLevelGoldMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroLevelGoldMultiplier, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionNaturesProfit) == sizeof(CAbilityBase) && __is_trivially_copyable(FurionNaturesProfit), "FurionNaturesProfit must stay a CAbilityBase-sized trivially copyable wrapper");
class FurionSummonFey : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionSummonFey;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    Duration AttackInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackInterval, lvl); }
    Distance AttackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRadius, lvl); }
    Distance RoamingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RoamingRadius, lvl); }
    float RoamingSecondsPerRotation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RoamingSecondsPerRotation, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetCount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
};
static_assert(sizeof(FurionSummonFey) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(FurionSummonFey), "FurionSummonFey must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GenericHidden : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GenericHidden;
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
static_assert(sizeof(GenericHidden) == sizeof(CAbilityBase) && __is_trivially_copyable(GenericHidden), "GenericHidden must stay a CAbilityBase-sized trivially copyable wrapper");
class GrimstrokeScepter : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeScepter;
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
static_assert(sizeof(GrimstrokeScepter) == sizeof(CAbilityBase) && __is_trivially_copyable(GrimstrokeScepter), "GrimstrokeScepter must stay a CAbilityBase-sized trivially copyable wrapper");
class GyrocopterSideGunnerSpawnAbility_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterSideGunnerSpawnAbility_2;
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
static_assert(sizeof(GyrocopterSideGunnerSpawnAbility_2) == sizeof(CAbilityBase) && __is_trivially_copyable(GyrocopterSideGunnerSpawnAbility_2), "GyrocopterSideGunnerSpawnAbility_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class GyrocopterAfterburner : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterAfterburner;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration BonusMovespeedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusMovespeedDuration, lvl); }
    float BonusMovementSpeedPerHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedPerHit, lvl); }
    float BonusMovementSpeedPerHitCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedPerHitCreep, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusMovespeedDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GyrocopterAfterburner) == sizeof(CAbilityBase) && __is_trivially_copyable(GyrocopterAfterburner), "GyrocopterAfterburner must stay a CAbilityBase-sized trivially copyable wrapper");
class GyrocopterMountingPlatform : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterMountingPlatform;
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
static_assert(sizeof(GyrocopterMountingPlatform) == sizeof(CAbilityBase) && __is_trivially_copyable(GyrocopterMountingPlatform), "GyrocopterMountingPlatform must stay a CAbilityBase-sized trivially copyable wrapper");
class GyrocopterSideGunner : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterSideGunner;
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
static_assert(sizeof(GyrocopterSideGunner) == sizeof(CAbilityBase) && __is_trivially_copyable(GyrocopterSideGunner), "GyrocopterSideGunner must stay a CAbilityBase-sized trivially copyable wrapper");
class GyrocopterSideGunnerSpawnability : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterSideGunnerSpawnAbility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DoubleTarget(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoubleTarget, lvl); }
    float SidegunnerFireRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SidegunnerFireRate, lvl); }
    float AttackEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackEffectiveness, lvl); }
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
static_assert(sizeof(GyrocopterSideGunnerSpawnability) == sizeof(CAbilityBase) && __is_trivially_copyable(GyrocopterSideGunnerSpawnability), "GyrocopterSideGunnerSpawnability must stay a CAbilityBase-sized trivially copyable wrapper");
class HealingCampfire : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::HealingCampfire;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Health HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAmount, lvl); }
    Distance HealingAuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealingAuraRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealingAuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HealingCampfire) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(HealingCampfire), "HealingCampfire must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class HoldoutScourgeward : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoldoutScourgeWard;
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
static_assert(sizeof(HoldoutScourgeward) == sizeof(CAbilityBase) && __is_trivially_copyable(HoldoutScourgeward), "HoldoutScourgeward must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkTomokanTracker_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkTomokanTracker_2;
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
static_assert(sizeof(HoodwinkTomokanTracker_2) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkTomokanTracker_2), "HoodwinkTomokanTracker_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkCaltrops : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkCaltrops;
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
static_assert(sizeof(HoodwinkCaltrops) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkCaltrops), "HoodwinkCaltrops must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkForager : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkForager;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float GoldAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldAmount, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance TreeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeRadius, lvl); }
    Duration TreeCreationInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeCreationInterval, lvl); }
    float MaxTrees(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTrees, lvl); }
    Distance OldDestroyRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OldDestroyRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkForager) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkForager), "HoodwinkForager must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkHeavyquiver : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkHeavyQuiver;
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
static_assert(sizeof(HoodwinkHeavyquiver) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkHeavyquiver), "HoodwinkHeavyquiver must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkHuntersquiver : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkHuntersQuiver;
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
static_assert(sizeof(HoodwinkHuntersquiver) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkHuntersquiver), "HoodwinkHuntersquiver must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkTomokantracker : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkTomokanTracker;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance SearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration TrailHistoryDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrailHistoryDuration, lvl); }
    Duration TrailDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrailDuration, lvl); }
    Duration TrailInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrailInterval, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrailHistoryDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkTomokantracker) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkTomokantracker), "HoodwinkTomokantracker must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerInnateMastermind : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerInnateMastermind;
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
static_assert(sizeof(InvokerInnateMastermind) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerInnateMastermind), "InvokerInnateMastermind must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerInvokableelement : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerInvokableElement;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    bool GainedScepterLevels() const noexcept { return ReadField<bool>(schema::FieldId::m_bGainedScepterLevels); } // m_bGainedScepterLevels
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
static_assert(sizeof(InvokerInvokableelement) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerInvokableelement), "InvokerInvokableelement must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerInvokedbase : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerInvokedBase;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t QuasLevel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nQuasLevel); } // m_nQuasLevel
    int32_t WexLevel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWexLevel); } // m_nWexLevel
    int32_t ExortLevel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nExortLevel); } // m_nExortLevel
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
static_assert(sizeof(InvokerInvokedbase) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerInvokedbase), "InvokerInvokedbase must stay a CAbilityBase-sized trivially copyable wrapper");
class JakiroIcePathDetonate_2 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroIcePathDetonate_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(JakiroIcePathDetonate_2) == sizeof(CNoTargetAbility) && __is_trivially_copyable(JakiroIcePathDetonate_2), "JakiroIcePathDetonate_2 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class JakiroIcepathDetonate : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroIcePathDetonate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(JakiroIcepathDetonate) == sizeof(CNoTargetAbility) && __is_trivially_copyable(JakiroIcepathDetonate), "JakiroIcepathDetonate must stay a CNoTargetAbility-sized trivially copyable wrapper");
class JuggernautTrinity : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautTrinity;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    WorldPos EndPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndPos); } // m_vEndPos
    WorldPos Direction() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDirection); } // m_vDirection
    int32_t CurrentJump() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurrentJump); } // m_nCurrentJump
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    float MaxJumps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxJumps, lvl); }
    float JumpSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpSpeed, lvl); }
    Distance JumpAttackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpAttackRadius, lvl); }
    float Amplitude(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Amplitude, lvl); }
    float AttackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackCount, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float BladeformStacksGranted(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeformStacksGranted, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpAttackRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautTrinity) == sizeof(CNoTargetAbility) && __is_trivially_copyable(JuggernautTrinity), "JuggernautTrinity must stay a CNoTargetAbility-sized trivially copyable wrapper");
class JuggernautVaultedStrike : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautVaultedStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float JumpSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpSpeed, lvl); }
    Distance JumpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpDistance, lvl); }
    float StartHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StartHeight, lvl); }
    Distance StartOffsetDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartOffsetDistance, lvl); }
    Distance SlashStartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlashStartRadius, lvl); }
    Distance SlashEndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlashEndRadius, lvl); }
    float SlashProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlashProjectileSpeed, lvl); }
    Distance EndDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndDistance, lvl); }
    float MaxSlashes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlashes, lvl); }
    Duration SlashesDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlashesDuration, lvl); }
    Distance JumpAttackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpAttackRadius, lvl); }
    float BladeformStacksGranted(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeformStacksGranted, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlashStartRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlashesDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautVaultedStrike) == sizeof(CNoTargetAbility) && __is_trivially_copyable(JuggernautVaultedStrike), "JuggernautVaultedStrike must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezBaseability : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KezBaseAbility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    bool InvisCast() const noexcept { return ReadField<bool>(schema::FieldId::m_bInvisCast); } // m_bInvisCast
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
static_assert(sizeof(KezBaseability) == sizeof(CAbilityBase) && __is_trivially_copyable(KezBaseability), "KezBaseability must stay a CAbilityBase-sized trivially copyable wrapper");
class KezFalconRushAd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezFalconRushAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(KezFalconRushAd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezFalconRushAd), "KezFalconRushAd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezRavensVeilAd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezRavensVeilAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(KezRavensVeilAd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezRavensVeilAd), "KezRavensVeilAd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezShodoSaiAd : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezShodoSaiAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(KezShodoSaiAd) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KezShodoSaiAd), "KezShodoSaiAd must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KezTalonTossAd : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezTalonTossAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(KezTalonTossAd) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KezTalonTossAd), "KezTalonTossAd must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LampUse : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LampUse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float LastCaptureTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastCaptureTime); } // m_flLastCaptureTime
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    int32_t ChannelFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nChannelFXIndex); } // m_nChannelFXIndex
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
static_assert(sizeof(LampUse) == sizeof(CAbilityBase) && __is_trivially_copyable(LampUse), "LampUse must stay a CAbilityBase-sized trivially copyable wrapper");
class LargoAmphibianrhapsodyDoubletime : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LargoAmphibianRhapsodyDoubleTime;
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
static_assert(sizeof(LargoAmphibianrhapsodyDoubletime) == sizeof(CAbilityBase) && __is_trivially_copyable(LargoAmphibianrhapsodyDoubletime), "LargoAmphibianrhapsodyDoubletime must stay a CAbilityBase-sized trivially copyable wrapper");
class LargoAmphibianrhapsodyFightsong : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LargoAmphibianRhapsodyFightSong;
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
static_assert(sizeof(LargoAmphibianrhapsodyFightsong) == sizeof(CAbilityBase) && __is_trivially_copyable(LargoAmphibianrhapsodyFightsong), "LargoAmphibianrhapsodyFightsong must stay a CAbilityBase-sized trivially copyable wrapper");
class LargoAmphibianrhapsodyGoodvibrations : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LargoAmphibianRhapsodyGoodVibrations;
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
static_assert(sizeof(LargoAmphibianrhapsodyGoodvibrations) == sizeof(CAbilityBase) && __is_trivially_copyable(LargoAmphibianrhapsodyGoodvibrations), "LargoAmphibianrhapsodyGoodvibrations must stay a CAbilityBase-sized trivially copyable wrapper");
class LargoAmphibianrhapsodySong : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LargoAmphibianRhapsodySong;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    bool InRhythmTiming() const noexcept { return ReadField<bool>(schema::FieldId::m_bInRhythmTiming); } // m_bInRhythmTiming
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
static_assert(sizeof(LargoAmphibianrhapsodySong) == sizeof(CAbilityBase) && __is_trivially_copyable(LargoAmphibianrhapsodySong), "LargoAmphibianrhapsodySong must stay a CAbilityBase-sized trivially copyable wrapper");
class Launchpad : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::Launchpad;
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
static_assert(sizeof(Launchpad) == sizeof(CAbilityBase) && __is_trivially_copyable(Launchpad), "Launchpad must stay a CAbilityBase-sized trivially copyable wrapper");
class LegionCommanderIntimidate_2 : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderIntimidate_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(LegionCommanderIntimidate_2) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LegionCommanderIntimidate_2), "LegionCommanderIntimidate_2 must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class LegioncommanderIntimidate : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderIntimidate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t LastHealthCost() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLastHealthCost); } // m_nLastHealthCost
    float HpCostPerc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPerc, lvl); }
    float Angle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Angle, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float Reduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Reduction, lvl); }
    float Stuns(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Stuns, lvl); }
    float GrantsRestoreAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GrantsRestoreAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LegioncommanderIntimidate) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LegioncommanderIntimidate), "LegioncommanderIntimidate must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class LesserNightcrawlerPounce : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LesserNightCrawlerPounce;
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
static_assert(sizeof(LesserNightcrawlerPounce) == sizeof(CAbilityBase) && __is_trivially_copyable(LesserNightcrawlerPounce), "LesserNightcrawlerPounce must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerUnfetteredfury : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerUnfetteredFury;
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
static_assert(sizeof(LifeStealerUnfetteredfury) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerUnfetteredfury), "LifeStealerUnfetteredfury must stay a CAbilityBase-sized trivially copyable wrapper");
class LinaCombustion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LinaCombustion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Damage DamageIllusions(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageIllusions, lvl); }
    Distance DamageAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageAoe, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(LinaCombustion) == sizeof(CAbilityBase) && __is_trivially_copyable(LinaCombustion), "LinaCombustion must stay a CAbilityBase-sized trivially copyable wrapper");
class LionInnateTohellandback : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LionInnateToHellAndBack;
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
static_assert(sizeof(LionInnateTohellandback) == sizeof(CAbilityBase) && __is_trivially_copyable(LionInnateTohellandback), "LionInnateTohellandback must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidEntangle_2 : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidEntangle_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(LoneDruidEntangle_2) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LoneDruidEntangle_2), "LoneDruidEntangle_2 must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class LoneDruidBearNecessities : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidBearNecessities;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ItemSlots(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ItemSlots, lvl); }
    float BonusStatPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStatPercent, lvl); }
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
static_assert(sizeof(LoneDruidBearNecessities) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidBearNecessities), "LoneDruidBearNecessities must stay a CAbilityBase-sized trivially copyable wrapper");
class LonedruidEntangle : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidEntangle;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance ActiveRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActiveRadius, lvl); }
    Duration CounterDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    float LoneDruidCountersAppliedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LoneDruidCountersAppliedTooltip, lvl); }
    float HitsRequired(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsRequired, lvl); }
    float HitsIncrementedOnActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsIncrementedOnActive, lvl); }
    Duration LoneDruidBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LoneDruidBuffDuration, lvl); }
    float NostackProtection(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NostackProtection, lvl); }
    float RootHeroesOnCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RootHeroesOnCast, lvl); }
    Duration EntangleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EntangleDuration, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActiveRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LonedruidEntangle) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LonedruidEntangle), "LonedruidEntangle must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class LoneDruidGiftBearer : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidGiftBearer;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Reroll(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Reroll, lvl); }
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
static_assert(sizeof(LoneDruidGiftBearer) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidGiftBearer), "LoneDruidGiftBearer must stay a CAbilityBase-sized trivially copyable wrapper");
class LonedruidInnateGiftbearer : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidInnateGiftBearer;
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
static_assert(sizeof(LonedruidInnateGiftbearer) == sizeof(CAbilityBase) && __is_trivially_copyable(LonedruidInnateGiftbearer), "LonedruidInnateGiftbearer must stay a CAbilityBase-sized trivially copyable wrapper");
class LonedruidSpiritbearSummondruid : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearSummonDruid;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float SummonHealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonHealthPct, lvl); }
    float SummonManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonManaPct, lvl); }
    float SummonLockout(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonLockout, lvl); }
    Distance BonusAttackLeashRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackLeashRange, lvl); }
    float AttackLeashRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackLeashRangeTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonHealthPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LonedruidSpiritbearSummondruid) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LonedruidSpiritbearSummondruid), "LonedruidSpiritbearSummondruid must stay a CNoTargetAbility-sized trivially copyable wrapper");
class Lotuspool : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LotusPool;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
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
static_assert(sizeof(Lotuspool) == sizeof(CAbilityBase) && __is_trivially_copyable(Lotuspool), "Lotuspool must stay a CAbilityBase-sized trivially copyable wrapper");
class Lua : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::Lua;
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
static_assert(sizeof(Lua) == sizeof(CAbilityBase) && __is_trivially_copyable(Lua), "Lua must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanSummonWolvesBash_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesBash_2;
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
static_assert(sizeof(LycanSummonWolvesBash_2) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanSummonWolvesBash_2), "LycanSummonWolvesBash_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanPackHunter : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanPackHunter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration MarkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MarkDuration, lvl); }
    Distance MarkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MarkRange, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float Lifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MarkDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanPackHunter) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanPackHunter), "LycanPackHunter must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanSummonwolvesBash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesBash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BashChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashChance, lvl); }
    Damage BashDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BashDamage, lvl); }
    Duration BashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanSummonwolvesBash) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanSummonwolvesBash), "LycanSummonwolvesBash must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanSummonwolvesGeistform : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesGeistForm;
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
static_assert(sizeof(LycanSummonwolvesGeistform) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanSummonwolvesGeistform), "LycanSummonwolvesGeistform must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanSummonwolvesPermanentinvisibility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesPermanentInvisibility;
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
static_assert(sizeof(LycanSummonwolvesPermanentinvisibility) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanSummonwolvesPermanentinvisibility), "LycanSummonwolvesPermanentinvisibility must stay a CAbilityBase-sized trivially copyable wrapper");
class MarsImmovable : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MarsImmovable;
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
static_assert(sizeof(MarsImmovable) == sizeof(CAbilityBase) && __is_trivially_copyable(MarsImmovable), "MarsImmovable must stay a CAbilityBase-sized trivially copyable wrapper");
class MedusaFixedmovespeed : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MedusaFixedMovespeed;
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
static_assert(sizeof(MedusaFixedmovespeed) == sizeof(CAbilityBase) && __is_trivially_copyable(MedusaFixedmovespeed), "MedusaFixedmovespeed must stay a CAbilityBase-sized trivially copyable wrapper");
class MedusaUndulation : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MedusaUndulation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float FixedMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FixedMovespeed, lvl); }
    float StoneGazeMsTooltipOnly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StoneGazeMsTooltipOnly, lvl); }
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
static_assert(sizeof(MedusaUndulation) == sizeof(CAbilityBase) && __is_trivially_copyable(MedusaUndulation), "MedusaUndulation must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoFling : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoFling;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(MeepoFling) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MeepoFling), "MeepoFling must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MeepoFlingRelease_2 : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoFlingRelease_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(MeepoFlingRelease_2) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MeepoFlingRelease_2), "MeepoFlingRelease_2 must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MeepoFairshare : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoFairShare;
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
static_assert(sizeof(MeepoFairshare) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoFairshare), "MeepoFairshare must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoFlingrelease : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoFlingRelease;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Damage FlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FlingDamage, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration FlingSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlingSlowDuration, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Duration HoldDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HoldDuration, lvl); }
    float FlingMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlingMovespeed, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlingSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeepoFlingrelease) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(MeepoFlingrelease), "MeepoFlingrelease must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
