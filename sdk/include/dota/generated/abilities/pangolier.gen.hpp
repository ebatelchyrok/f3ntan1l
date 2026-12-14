#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'pangolier' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PangolierFortuneFavorsTheBold : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PangolierFortuneFavorsTheBold;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float ChanceReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChanceReduce, lvl); }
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
static_assert(sizeof(PangolierFortuneFavorsTheBold) == sizeof(CAbilityBase) && __is_trivially_copyable(PangolierFortuneFavorsTheBold), "PangolierFortuneFavorsTheBold must stay a CAbilityBase-sized trivially copyable wrapper");
class PangolierGyroshell : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PangolierGyroshell;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t FxIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFxIndex); } // m_nFxIndex
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float ForwardMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardMoveSpeed, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float CastTimeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastTimeTooltip, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float MoveSpeedRampUpTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedRampUpTime, lvl); }
    float TurnRateBoosted(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateBoosted, lvl); }
    Duration BounceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Distance KnockbackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float JumpRecoverTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpRecoverTime, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PangolierGyroshell) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PangolierGyroshell), "PangolierGyroshell must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PangolierGyroshellStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PangolierGyroshellStop;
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
static_assert(sizeof(PangolierGyroshellStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PangolierGyroshellStop), "PangolierGyroshellStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PangolierHeartpiercer : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PangolierHeartpiercer;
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
static_assert(sizeof(PangolierHeartpiercer) == sizeof(CAbilityBase) && __is_trivially_copyable(PangolierHeartpiercer), "PangolierHeartpiercer must stay a CAbilityBase-sized trivially copyable wrapper");
class PangolierLuckyShot : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PangolierLuckyShot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChancePct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PangolierLuckyShot) == sizeof(CAbilityBase) && __is_trivially_copyable(PangolierLuckyShot), "PangolierLuckyShot must stay a CAbilityBase-sized trivially copyable wrapper");
class PangolierRollup : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PangolierRollup;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t FxIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFxIndex); } // m_nFxIndex
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float ForwardMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardMoveSpeed, lvl); }
    float CastTimeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastTimeTooltip, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float TurnRateBoosted(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateBoosted, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    Duration BounceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Distance KnockbackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float JumpRecoverTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpRecoverTime, lvl); }
    Duration RollupBounceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RollupBounceDuration, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PangolierRollup) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PangolierRollup), "PangolierRollup must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PangolierRollupStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PangolierRollupStop;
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
static_assert(sizeof(PangolierRollupStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PangolierRollupStop), "PangolierRollupStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PangolierShieldCrash : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PangolierShieldCrash;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BaseShield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseShield, lvl); }
    float HeroShield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroShield, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    bool CanDoubleJump(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanDoubleJump, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MinDamageIncreasePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinDamageIncreasePct, lvl); }
    float MaxDamageIncreasePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamageIncreasePct, lvl); }
    float MinBarrierIncreasePctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinBarrierIncreasePctTooltip, lvl); }
    float MaxBarrierIncreasePctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBarrierIncreasePctTooltip, lvl); }
    Duration JumpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDuration, lvl); }
    Duration JumpDurationGyroshell(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDurationGyroshell, lvl); }
    float JumpHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpHeight, lvl); }
    float JumpHeightGyroshell(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpHeightGyroshell, lvl); }
    Distance JumpHorizontalDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpHorizontalDistance, lvl); }
    float ScepterDamageOutgoingTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterDamageOutgoingTooltip, lvl); }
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
static_assert(sizeof(PangolierShieldCrash) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PangolierShieldCrash), "PangolierShieldCrash must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PangolierSwashbuckle : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PangolierSwashbuckle;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos DashPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDashPosition); } // m_vDashPosition
    WorldPos FacePosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFacePosition); } // m_vFacePosition
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    WorldPos SlashDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vSlashDir); } // m_vSlashDir
    int32_t DashProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDashProjectileID); } // m_nDashProjectileID
    WorldPos DashProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDashProjectileLocation); } // m_vDashProjectileLocation
    Distance DashRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DashRange, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    float DashSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DashSpeed, lvl); }
    float Strikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Strikes, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float Potency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Potency, lvl); }
    Duration AttackInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackInterval, lvl); }
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    float ProcsOnhitEffects(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcsOnhitEffects, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SlowPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPercent, lvl); }
    Damage DamagePenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamagePenalty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPercent, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PangolierSwashbuckle) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(PangolierSwashbuckle), "PangolierSwashbuckle must stay a CVectorTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
