#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'nevermore' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class NevermoreDarkLord : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreDarkLord;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance PresenceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PresenceRadius, lvl); }
    float PresenceArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PresenceArmorReduction, lvl); }
    float PresenceMagicResistanceReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PresenceMagicResistanceReduction, lvl); }
    float BonusArmorPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmorPerStack, lvl); }
    Duration KillBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillBuffDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PresenceRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillBuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreDarkLord) == sizeof(CAbilityBase) && __is_trivially_copyable(NevermoreDarkLord), "NevermoreDarkLord must stay a CAbilityBase-sized trivially copyable wrapper");
class NevermoreFrenzy : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreFrenzy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    float CastSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSpeedPct, lvl); }
    float CastSpeedPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSpeedPctTooltip, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxCollectionCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCollectionCount, lvl); }
    Duration SoulCollectionPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SoulCollectionPerInterval, lvl); }
    Distance SoulCollectionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulCollectionRadius, lvl); }
    Duration SoulCollectionInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SoulCollectionInterval, lvl); }
    float SoulCollectionPerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulCollectionPerHero, lvl); }
    float SoulCollectionPerCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulCollectionPerCreep, lvl); }
    float HealPerSoul(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSoul, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSoul, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulCollectionRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreFrenzy) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NevermoreFrenzy), "NevermoreFrenzy must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NevermoreNecromastery : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreNecromastery;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float NecromasteryDamagePerSoul(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NecromasteryDamagePerSoul, lvl); }
    float NecromasteryMaxSouls(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NecromasteryMaxSouls, lvl); }
    float SoulsPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulsPerKill, lvl); }
    float SoulsPerHeroKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulsPerHeroKill, lvl); }
    float NecromasterySoulRelease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NecromasterySoulRelease, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float ShardSoulsPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSoulsPerKill, lvl); }
    float ShardCritPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardCritPct, lvl); }
    Duration ShardFearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardFearDuration, lvl); }
    float SoulReleaseTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulReleaseTooltip, lvl); }
    float MaxSoulIncreaseOnHeroKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSoulIncreaseOnHeroKill, lvl); }
    float CurrentMaxSoulsTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentMaxSoulsTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NecromasteryDamagePerSoul, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardFearDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreNecromastery) == sizeof(CAbilityBase) && __is_trivially_copyable(NevermoreNecromastery), "NevermoreNecromastery must stay a CAbilityBase-sized trivially copyable wrapper");
class NevermoreRequiem : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreRequiem;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t CachedSouls() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCachedSouls); } // m_nCachedSouls
    int32_t KilleaterNLines() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nKilleater_nLines); } // m_nKilleater_nLines
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance RequiemLineWidthEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RequiemLineWidthEnd, lvl); }
    Distance RequiemLineWidthStart(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RequiemLineWidthStart, lvl); }
    Distance RequiemRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RequiemRadius, lvl); }
    float RequiemLineSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemLineSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float RequiemReductionMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemReductionMs, lvl); }
    Duration RequiemFearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequiemFearDuration, lvl); }
    Duration RequiemSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequiemSlowDuration, lvl); }
    Duration RequiemDurationPerSoul(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequiemDurationPerSoul, lvl); }
    float RequiemSoulConversion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemSoulConversion, lvl); }
    float SoulDeathRelease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulDeathRelease, lvl); }
    float RequiemHealPctScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemHealPctScepter, lvl); }
    float RequiemDamagePctScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemDamagePctScepter, lvl); }
    float MaxSoulRelease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSoulRelease, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemDamagePctScepter, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiemHealPctScepter, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RequiemRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequiemFearDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreRequiem) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NevermoreRequiem), "NevermoreRequiem must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NevermoreShadowraze1 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreShadowraze1;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance ShadowrazeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRange, lvl); }
    Distance ShadowrazeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRadius, lvl); }
    Damage ShadowrazeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShadowrazeDamage, lvl); }
    Duration ShadowrazeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShadowrazeCooldown, lvl); }
    float StackBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackBonusDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ProcsAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcsAttack, lvl); }
    float MovementSpeedDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedDebuff, lvl); }
    float TurnRatePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRatePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration CooldownReductionOnHeroHit(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionOnHeroHit, lvl); }
    float DamagePerSoul(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSoul, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShadowrazeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreShadowraze1) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NevermoreShadowraze1), "NevermoreShadowraze1 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NevermoreShadowraze2 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreShadowraze2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage ShadowrazeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShadowrazeDamage, lvl); }
    Distance ShadowrazeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRadius, lvl); }
    Distance ShadowrazeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRange, lvl); }
    Duration ShadowrazeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShadowrazeCooldown, lvl); }
    float StackBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackBonusDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ProcsAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcsAttack, lvl); }
    float MovementSpeedDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedDebuff, lvl); }
    float TurnRatePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRatePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration CooldownReductionOnHeroHit(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionOnHeroHit, lvl); }
    float DamagePerSoul(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSoul, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShadowrazeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreShadowraze2) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NevermoreShadowraze2), "NevermoreShadowraze2 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NevermoreShadowraze3 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreShadowraze3;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage ShadowrazeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShadowrazeDamage, lvl); }
    Distance ShadowrazeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRadius, lvl); }
    Distance ShadowrazeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRange, lvl); }
    Duration ShadowrazeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShadowrazeCooldown, lvl); }
    float StackBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackBonusDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ProcsAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcsAttack, lvl); }
    float MovementSpeedDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedDebuff, lvl); }
    float TurnRatePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRatePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration CooldownReductionOnHeroHit(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionOnHeroHit, lvl); }
    float DamagePerSoul(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSoul, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShadowrazeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShadowrazeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NevermoreShadowraze3) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NevermoreShadowraze3), "NevermoreShadowraze3 must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
