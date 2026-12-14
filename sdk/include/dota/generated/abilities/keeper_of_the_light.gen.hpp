#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'keeper_of_the_light' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class KeeperOfTheLightBlindingLight : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightBlindingLight;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float MissRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissRate, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightBlindingLight) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KeeperOfTheLightBlindingLight), "KeeperOfTheLightBlindingLight must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KeeperOfTheLightBrightSpeed : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightBrightSpeed;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float IntelligencePerSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntelligencePerSpeed, lvl); }
    float MovementPerVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementPerVision, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float CurrentSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightBrightSpeed) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightBrightSpeed), "KeeperOfTheLightBrightSpeed must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightChakraMagic : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightChakraMagic;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = true;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    float ManaLeakPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaLeakPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float SelfBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfBonus, lvl); }
    float StrongDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongDispel, lvl); }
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
static_assert(sizeof(KeeperOfTheLightChakraMagic) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KeeperOfTheLightChakraMagic), "KeeperOfTheLightChakraMagic must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class KeeperOfTheLightEmpty1 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightEmpty1;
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
static_assert(sizeof(KeeperOfTheLightEmpty1) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightEmpty1), "KeeperOfTheLightEmpty1 must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightEmpty2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightEmpty2;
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
static_assert(sizeof(KeeperOfTheLightEmpty2) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightEmpty2), "KeeperOfTheLightEmpty2 must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightIlluminate : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightIlluminate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartTime); } // m_fStartTime
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
    WorldPos Pos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vPos); } // m_vPos
    bool Started() const noexcept { return ReadField<bool>(schema::FieldId::m_bStarted); } // m_bStarted
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage TotalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TotalDamage, lvl); }
    Duration MaxChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxChannelTime, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance ChannelVisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChannelVisionRadius, lvl); }
    Duration ChannelVisionInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelVisionInterval, lvl); }
    Duration ChannelVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelVisionDuration, lvl); }
    float ChannelVisionStep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChannelVisionStep, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightIlluminate) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KeeperOfTheLightIlluminate), "KeeperOfTheLightIlluminate must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KeeperOfTheLightIlluminateEnd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightIlluminateEnd;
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
static_assert(sizeof(KeeperOfTheLightIlluminateEnd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KeeperOfTheLightIlluminateEnd), "KeeperOfTheLightIlluminateEnd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KeeperOfTheLightManaLeak : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightManaLeak;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ManaLeakPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaLeakPct, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightManaLeak) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KeeperOfTheLightManaLeak), "KeeperOfTheLightManaLeak must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class KeeperOfTheLightManaMagnifier : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightManaMagnifier;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float BonusManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaPct, lvl); }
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
static_assert(sizeof(KeeperOfTheLightManaMagnifier) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightManaMagnifier), "KeeperOfTheLightManaMagnifier must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightRadiantBind : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightRadiantBind;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightRadiantBind) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KeeperOfTheLightRadiantBind), "KeeperOfTheLightRadiantBind must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class KeeperOfTheLightRecall : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightRecall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    Duration TeleportDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TeleportDelay, lvl); }
    Duration MovespeedBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovespeedBonusDuration, lvl); }
    float AllyMovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyMovespeedPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovespeedBonusDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightRecall) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(KeeperOfTheLightRecall), "KeeperOfTheLightRecall must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class KeeperOfTheLightSpecialReserve : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightSpecialReserve;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MinimumMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinimumMana, lvl); }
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
static_assert(sizeof(KeeperOfTheLightSpecialReserve) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightSpecialReserve), "KeeperOfTheLightSpecialReserve must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightSpiritForm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightSpiritForm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Health IlluminateHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::IlluminateHeal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IlluminateHeal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightSpiritForm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KeeperOfTheLightSpiritForm), "KeeperOfTheLightSpiritForm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KeeperOfTheLightSpiritFormIlluminate : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightSpiritFormIlluminate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(KeeperOfTheLightSpiritFormIlluminate) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightSpiritFormIlluminate), "KeeperOfTheLightSpiritFormIlluminate must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightSpiritFormIlluminateEnd : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightSpiritFormIlluminateEnd;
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
static_assert(sizeof(KeeperOfTheLightSpiritFormIlluminateEnd) == sizeof(CAbilityBase) && __is_trivially_copyable(KeeperOfTheLightSpiritFormIlluminateEnd), "KeeperOfTheLightSpiritFormIlluminateEnd must stay a CAbilityBase-sized trivially copyable wrapper");
class KeeperOfTheLightWillOWisp : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KeeperOfTheLightWillOWisp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float OnCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OnCount, lvl); }
    float HitCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitCount, lvl); }
    Damage WispDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WispDamage, lvl); }
    Duration OffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OffDuration, lvl); }
    Duration OnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OnDuration, lvl); }
    Duration OffDurationInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OffDurationInitial, lvl); }
    float FixedMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FixedMovementSpeed, lvl); }
    Duration WispDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WispDurationTooltip, lvl); }
    float Bounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Bounty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WispDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KeeperOfTheLightWillOWisp) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KeeperOfTheLightWillOWisp), "KeeperOfTheLightWillOWisp must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
