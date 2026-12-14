#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'muerta' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MuertaDeadShot : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaDeadShot;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos TargetPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPos); } // m_vTargetPos
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    Handle TreeTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTreeTarget); } // m_hTreeTarget
    WorldPos RicochetDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vRicochetDir); } // m_vRicochetDir
    float ScepterPierces(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterPierces, lvl); }
    Distance RicochetRadiusStart(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RicochetRadiusStart, lvl); }
    float RicochetRadiusExpansionPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RicochetRadiusExpansionPerSecond, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance RicochetRadiusEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RicochetRadiusEnd, lvl); }
    float RicochetDistanceMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RicochetDistanceMultiplier, lvl); }
    Duration RicochetFearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RicochetFearDuration, lvl); }
    float ImpactSlowPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactSlowPercent, lvl); }
    Duration ImpactSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpactSlowDuration, lvl); }
    Duration GunslingerBuffedChanceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GunslingerBuffedChanceDuration, lvl); }
    float GunslingerBuffedChanceMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GunslingerBuffedChanceMultiplier, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RicochetFearDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactSlowPercent, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MuertaDeadShot) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(MuertaDeadShot), "MuertaDeadShot must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class MuertaGraveTracker : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MuertaGraveTracker;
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
static_assert(sizeof(MuertaGraveTracker) == sizeof(CAbilityBase) && __is_trivially_copyable(MuertaGraveTracker), "MuertaGraveTracker must stay a CAbilityBase-sized trivially copyable wrapper");
class MuertaGraveVisitation : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaGraveVisitation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration TooltipChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TooltipChannelTime, lvl); }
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
static_assert(sizeof(MuertaGraveVisitation) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MuertaGraveVisitation), "MuertaGraveVisitation must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MuertaGunslinger : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaGunslinger;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    float DoubleShotChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoubleShotChance, lvl); }
    Distance TargetSearchBonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TargetSearchBonusRange, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration DeadShotCooldownReductionOnProc(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DeadShotCooldownReductionOnProc, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::TargetSearchBonusRange, lvl); }
};
static_assert(sizeof(MuertaGunslinger) == sizeof(CToggleAbility) && __is_trivially_copyable(MuertaGunslinger), "MuertaGunslinger must stay a CToggleAbility-sized trivially copyable wrapper");
class MuertaOfrenda : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaOfrenda;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Ofrenda() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOfrenda); } // m_hOfrenda
    Distance EffectRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Duration PierceTheVeilDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PierceTheVeilDurationPct, lvl); }
    float AttackspeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PierceTheVeilDurationPct, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MuertaOfrenda) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MuertaOfrenda), "MuertaOfrenda must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MuertaOfrendaDestroy : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaOfrendaDestroy;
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
static_assert(sizeof(MuertaOfrendaDestroy) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MuertaOfrendaDestroy), "MuertaOfrendaDestroy must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MuertaPartingShot : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaPartingShot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle AbilitySoulEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hAbilitySoulEntity); } // m_hAbilitySoulEntity
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Damage EtherealDamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EtherealDamageBonus, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SoulReturnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SoulReturnTime, lvl); }
    float SoulReturnMinSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulReturnMinSpeed, lvl); }
    float DamageReductionPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EtherealDamageBonus, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MuertaPartingShot) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MuertaPartingShot), "MuertaPartingShot must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MuertaPierceTheVeil : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaPierceTheVeil;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration TransformDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TransformDuration, lvl); }
    float BaseDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamagePercent, lvl); }
    float Modelscale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Modelscale_2, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamagePercent, lvl); }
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
static_assert(sizeof(MuertaPierceTheVeil) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MuertaPierceTheVeil), "MuertaPierceTheVeil must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MuertaSpectralSlug : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaSpectralSlug;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    WorldPos StartPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPosition); } // m_vStartPosition
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    float BonusSpellDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MuertaSpectralSlug) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MuertaSpectralSlug), "MuertaSpectralSlug must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MuertaSupernatural : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MuertaSupernatural;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StackCollectionRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackCollectionRange, lvl); }
    float SpellAmpPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpPerStack, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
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
static_assert(sizeof(MuertaSupernatural) == sizeof(CAbilityBase) && __is_trivially_copyable(MuertaSupernatural), "MuertaSupernatural must stay a CAbilityBase-sized trivially copyable wrapper");
class MuertaTheCalling : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MuertaTheCalling;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Distance DeadZoneDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DeadZoneDistance, lvl); }
    float NumRevenants(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumRevenants, lvl); }
    float SpeedInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedInitial, lvl); }
    float SpeedMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedMax, lvl); }
    float Acceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Acceleration, lvl); }
    float RotationInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotationInitial, lvl); }
    float DebugDraw(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebugDraw, lvl); }
    float AuraMovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraMovespeedSlow, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    float RotationDirection(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotationDirection, lvl); }
    Distance KillCheckRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KillCheckRadius, lvl); }
    Distance KillRadiusExpansion(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KillRadiusExpansion, lvl); }
    float KillRadiusExpansionSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillRadiusExpansionSpeed, lvl); }
    float HpRegenPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraMovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MuertaTheCalling) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MuertaTheCalling), "MuertaTheCalling must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
