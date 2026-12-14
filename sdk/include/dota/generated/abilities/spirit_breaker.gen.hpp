#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'spirit_breaker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SpiritBreakerBulldoze : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerBulldoze;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamageBarrier(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBarrier, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBarrier, lvl); }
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
static_assert(sizeof(SpiritBreakerBulldoze) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SpiritBreakerBulldoze), "SpiritBreakerBulldoze must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SpiritBreakerChargeOfDarkness : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerChargeOfDarkness;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    WorldPos ChargeStartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vChargeStartPos); } // m_vChargeStartPos
    bool Finished() const noexcept { return ReadField<bool>(schema::FieldId::m_bFinished); } // m_bFinished
    bool Interrupted() const noexcept { return ReadField<bool>(schema::FieldId::m_bInterrupted); } // m_bInterrupted
    bool PlayedChargeAnimation() const noexcept { return ReadField<bool>(schema::FieldId::m_bPlayedChargeAnimation); } // m_bPlayedChargeAnimation
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    WorldPos TargetLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetLocation); } // m_vTargetLocation
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    int32_t CurProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iCurProjectileIndex); } // m_iCurProjectileIndex
    int32_t BashIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nBashIndex); } // m_nBashIndex
    Distance BashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BashRadius, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float OutOfWorldTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutOfWorldTime, lvl); }
    float GuaranteedBashTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GuaranteedBashTime, lvl); }
    float RevealCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RevealCharge, lvl); }
    float WindupTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WindupTime, lvl); }
    float MinMovespeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinMovespeedBonusPct, lvl); }
    float LingerTimeMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LingerTimeMin, lvl); }
    float LingerTimeMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LingerTimeMax, lvl); }
    float ChargeForMaxLinger(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargeForMaxLinger, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BashRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpiritBreakerChargeOfDarkness) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SpiritBreakerChargeOfDarkness), "SpiritBreakerChargeOfDarkness must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SpiritBreakerEmpoweringHaste : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerEmpoweringHaste;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BonusMovespeedPctSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeedPctSelf, lvl); }
    float BonusMovespeedPctAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeedPctAllies, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float BonusMovespeedPctExtra(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeedPctExtra, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpiritBreakerEmpoweringHaste) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SpiritBreakerEmpoweringHaste), "SpiritBreakerEmpoweringHaste must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SpiritBreakerGreaterBash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerGreaterBash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChancePct, lvl); }
    float BonusChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChancePct, lvl); }
    Duration BonusChanceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusChanceDuration, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration CascadingBashCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CascadingBashCooldown, lvl); }
    float CascadingBashesDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CascadingBashesDamageMultiplier, lvl); }
    float CascadingBashesCreepPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CascadingBashesCreepPenalty, lvl); }
    Duration CascadingBashesNetherStrikeAdditionalCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CascadingBashesNetherStrikeAdditionalCooldown, lvl); }
    float CascadingBashesHeroHitbox(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CascadingBashesHeroHitbox, lvl); }
    float CascadingBashesCreepHitbox(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CascadingBashesCreepHitbox, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    float KnockbackHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackHeight, lvl); }
    float BonusKnockbackMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusKnockbackMultiplier, lvl); }
    float BonusMovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeedPct_2, lvl); }
    Duration MovespeedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovespeedDuration, lvl); }
    float CreepMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMultiplier, lvl); }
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
static_assert(sizeof(SpiritBreakerGreaterBash) == sizeof(CAbilityBase) && __is_trivially_copyable(SpiritBreakerGreaterBash), "SpiritBreakerGreaterBash must stay a CAbilityBase-sized trivially copyable wrapper");
class SpiritBreakerHerdMentality : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerHerdMentality;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float XpGainRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpGainRate, lvl); }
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
static_assert(sizeof(SpiritBreakerHerdMentality) == sizeof(CAbilityBase) && __is_trivially_copyable(SpiritBreakerHerdMentality), "SpiritBreakerHerdMentality must stay a CAbilityBase-sized trivially copyable wrapper");
class SpiritBreakerKnockbackAmp : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerKnockbackAmp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float KnockbackAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackAmp, lvl); }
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
static_assert(sizeof(SpiritBreakerKnockbackAmp) == sizeof(CAbilityBase) && __is_trivially_copyable(SpiritBreakerKnockbackAmp), "SpiritBreakerKnockbackAmp must stay a CAbilityBase-sized trivially copyable wrapper");
class SpiritBreakerNetherStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerNetherStrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    Damage ShardBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShardBonusDamage, lvl); }
    Duration ShardBreakDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardBreakDuration, lvl); }
    Duration ShardSpellImmuneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardSpellImmuneDuration, lvl); }
    float KnockbackAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackAmp, lvl); }
    Duration KnockbackAmpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackAmpDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardBreakDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpiritBreakerNetherStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SpiritBreakerNetherStrike), "SpiritBreakerNetherStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SpiritBreakerPlanarPocket : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpiritBreakerPlanarPocket;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(SpiritBreakerPlanarPocket) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SpiritBreakerPlanarPocket), "SpiritBreakerPlanarPocket must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
