#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'warlock' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class WarlockBlackGrimoire : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WarlockBlackGrimoire;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float TooltipXp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipXp, lvl); }
    float TooltipSeconds(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipSeconds, lvl); }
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
static_assert(sizeof(WarlockBlackGrimoire) == sizeof(CAbilityBase) && __is_trivially_copyable(WarlockBlackGrimoire), "WarlockBlackGrimoire must stay a CAbilityBase-sized trivially copyable wrapper");
class WarlockEldritchSummoning : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WarlockEldritchSummoning;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration MinorImpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinorImpDuration, lvl); }
    float ImpHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpHealth, lvl); }
    float ImpExplode(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpExplode, lvl); }
    float ImpSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpSpeed, lvl); }
    float GolemCanSummon(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemCanSummon, lvl); }
    float TooltipImpExplodeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipImpExplodeRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TooltipImpExplodeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinorImpDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WarlockEldritchSummoning) == sizeof(CAbilityBase) && __is_trivially_copyable(WarlockEldritchSummoning), "WarlockEldritchSummoning must stay a CAbilityBase-sized trivially copyable wrapper");
class WarlockFatalBonds : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WarlockFatalBonds;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance SearchAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchAoe, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    float DamageSharePercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageSharePercentage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageSharePercentage, lvl); }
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
static_assert(sizeof(WarlockFatalBonds) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WarlockFatalBonds), "WarlockFatalBonds must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WarlockGolemFlamingFists : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WarlockGolemFlamingFists;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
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
static_assert(sizeof(WarlockGolemFlamingFists) == sizeof(CAbilityBase) && __is_trivially_copyable(WarlockGolemFlamingFists), "WarlockGolemFlamingFists must stay a CAbilityBase-sized trivially copyable wrapper");
class WarlockGolemPermanentImmolation : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WarlockGolemPermanentImmolation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Damage AuraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AuraDamage, lvl); }
    float HealthBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBonusPct, lvl); }
    float ShareDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShareDamage, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float Manahealthboost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Manahealthboost, lvl); }
    float ManaboostScaleMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaboostScaleMult, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBonusPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WarlockGolemPermanentImmolation) == sizeof(CAbilityBase) && __is_trivially_copyable(WarlockGolemPermanentImmolation), "WarlockGolemPermanentImmolation must stay a CAbilityBase-sized trivially copyable wrapper");
class WarlockImpExplode : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WarlockImpExplode;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration ExplosionDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplosionDelay, lvl); }
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    float ExplosionNonheroReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExplosionNonheroReduce, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WarlockImpExplode) == sizeof(CAbilityBase) && __is_trivially_copyable(WarlockImpExplode), "WarlockImpExplode must stay a CAbilityBase-sized trivially copyable wrapper");
class WarlockImpExplodeMajor : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WarlockImpExplodeMajor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration ExplosionDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplosionDelay, lvl); }
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Damage ExplosionDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExplosionDmg, lvl); }
    float ExplosionNonheroReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExplosionNonheroReduce, lvl); }
    Health BonusHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHp, lvl); }
    Damage BonusDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDmg, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WarlockImpExplodeMajor) == sizeof(CAbilityBase) && __is_trivially_copyable(WarlockImpExplodeMajor), "WarlockImpExplodeMajor must stay a CAbilityBase-sized trivially copyable wrapper");
class WarlockRainOfChaos : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::WarlockRainOfChaos;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool HasScepter() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasScepter); } // m_bHasScepter
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    Duration GolemDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GolemDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float GolemHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemHp, lvl); }
    Damage GolemDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::GolemDmg, lvl); }
    float GolemArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemArmor, lvl); }
    float GolemMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemMovementSpeed, lvl); }
    float GolemHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemHealthRegen, lvl); }
    float GolemGoldBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemGoldBounty, lvl); }
    Duration StunDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDelay, lvl); }
    float NumberOfGolemsScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumberOfGolemsScepter, lvl); }
    float GolemHpScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemHpScepter, lvl); }
    Damage GolemDmgScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::GolemDmgScepter, lvl); }
    float GolemGoldBountyScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemGoldBountyScepter, lvl); }
    float BonusMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicResistance, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusDamageResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageResist, lvl); }
    float TooltipGolemArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipGolemArmor, lvl); }
    float BonusSlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResistance, lvl); }
    float TooltipManahealthboost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipManahealthboost, lvl); }
    float GolemOnDeath(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemOnDeath, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageResist, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GolemHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GolemDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WarlockRainOfChaos) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(WarlockRainOfChaos), "WarlockRainOfChaos must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class WarlockShadowWord : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WarlockShadowWord;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Distance SpellAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpellAoe, lvl); }
    float ShardMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMovementSpeedPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(WarlockShadowWord) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WarlockShadowWord), "WarlockShadowWord must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WarlockUpheaval : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::WarlockUpheaval;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos Position() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vPosition); } // m_vPosition
    float ElapsedTime() const noexcept { return ReadField<float>(schema::FieldId::m_flElapsedTime); } // m_flElapsedTime
    float CurrentSlow() const noexcept { return ReadField<float>(schema::FieldId::m_flCurrentSlow); } // m_flCurrentSlow
    bool TargetCast() const noexcept { return ReadField<bool>(schema::FieldId::m_bTargetCast); } // m_bTargetCast
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t CastFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCastFXIndex); } // m_nCastFXIndex
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    float SlowPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPerSecond, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlow, lvl); }
    float AspdPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdPerSecond, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    Duration DamageTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageTickInterval, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ImpsInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpsInterval, lvl); }
    Duration MinorImpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinorImpDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPerSecond, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WarlockUpheaval) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(WarlockUpheaval), "WarlockUpheaval must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
