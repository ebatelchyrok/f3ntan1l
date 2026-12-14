#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'venomancer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class VenomancerAreaPoison : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerAreaPoison;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(VenomancerAreaPoison) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(VenomancerAreaPoison), "VenomancerAreaPoison must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class VenomancerLatentPoison : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerLatentPoison;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage DurationDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DurationDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage ExplosionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExplosionDamage, lvl); }
    Duration ExplosionStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplosionStunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExplosionDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VenomancerLatentPoison) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(VenomancerLatentPoison), "VenomancerLatentPoison must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class VenomancerNoxiousPlague : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerNoxiousPlague;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance DebuffRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffRadius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float DamageTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTickRate, lvl); }
    float DebuffTimeTransfer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffTimeTransfer, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float SpreadCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpreadCount, lvl); }
    float MresReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MresReduce, lvl); }
    float ImpactDamageReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageReduce, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VenomancerNoxiousPlague) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(VenomancerNoxiousPlague), "VenomancerNoxiousPlague must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class VenomancerPlagueWard : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerPlagueWard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool CanTarget(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanTarget, lvl); }
    float GoldBountyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldBountyPct, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    float PoisonStingPotency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PoisonStingPotency, lvl); }
    float WardModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardModelScale, lvl); }
    Damage WardBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WardBaseDamage, lvl); }
    Damage WardDamageSpread(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WardDamageSpread, lvl); }
    float WardMaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardMaxHealth, lvl); }
    float WardGoldBountyMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardGoldBountyMin, lvl); }
    float WardGoldBountyMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardGoldBountyMax, lvl); }
    float MagicImmune(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicImmune, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardBaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardMaxHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VenomancerPlagueWard) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(VenomancerPlagueWard), "VenomancerPlagueWard must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class VenomancerPoisonNova : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerPoisonNova;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Damage DamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBase, lvl); }
    float HpDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDamage, lvl); }
    float MagicResistReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistReduce, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VenomancerPoisonNova) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VenomancerPoisonNova), "VenomancerPoisonNova must stay a CNoTargetAbility-sized trivially copyable wrapper");
class VenomancerPoisonSting : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerPoisonSting;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float HpRegenReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenReduction, lvl); }
    Damage DebuffDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DebuffDmg, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenReduction, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VenomancerPoisonSting) == sizeof(CAbilityBase) && __is_trivially_copyable(VenomancerPoisonSting), "VenomancerPoisonSting must stay a CAbilityBase-sized trivially copyable wrapper");
class VenomancerSepsis : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerSepsis;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusDmgPerDebuffPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDmgPerDebuffPct, lvl); }
    float ApplyFromWardAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyFromWardAttacks, lvl); }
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
static_assert(sizeof(VenomancerSepsis) == sizeof(CAbilityBase) && __is_trivially_copyable(VenomancerSepsis), "VenomancerSepsis must stay a CAbilityBase-sized trivially copyable wrapper");
class VenomancerVenomousGale : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::VenomancerVenomousGale;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage StrikeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StrikeDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage TickDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TickDamage, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float CreateWards(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreateWards, lvl); }
    float ShardTravelTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardTravelTooltip, lvl); }
    float NumCreatedWardsTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumCreatedWardsTooltip, lvl); }
    float WardHpDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardHpDmgPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Damage ExplosionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExplosionDamage, lvl); }
    Duration ExplosionStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplosionStunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VenomancerVenomousGale) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(VenomancerVenomousGale), "VenomancerVenomousGale must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
