#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'meepo' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MeepoDividedWeStand : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoDividedWeStand;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t WhichDividedWeStand() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWhichDividedWeStand); } // m_nWhichDividedWeStand
    int32_t NumDividedWeStand() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNumDividedWeStand); } // m_nNumDividedWeStand
    Handle NtPrimeDividedWeStand() const noexcept { return ReadField<Handle>(schema::FieldId::m_entPrimeDividedWeStand); } // m_entPrimeDividedWeStand
    Handle NtNextDividedWeStand() const noexcept { return ReadField<Handle>(schema::FieldId::m_entNextDividedWeStand); } // m_entNextDividedWeStand
    bool InventoryUpdating() const noexcept { return ReadField<bool>(schema::FieldId::m_bInventoryUpdating); } // m_bInventoryUpdating
    int32_t PendingUpgrades() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPendingUpgrades); } // m_iPendingUpgrades
    Handle HeldEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHeldEntity); } // m_hHeldEntity
    float TooltipClones(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipClones, lvl); }
    float RequiredLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiredLevel, lvl); }
    float LevelsBetweenUpgrades(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelsBetweenUpgrades, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float DpsPenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DpsPenaltyPct, lvl); }
    float AttributePenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttributePenaltyPct, lvl); }
    float XpPenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpPenaltyPct, lvl); }
    float XpPenaltyTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpPenaltyTime, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float RadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RadiusTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusTooltip, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeepoDividedWeStand) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoDividedWeStand), "MeepoDividedWeStand must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoEarthbind : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoEarthbind;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MegameepoNetOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegameepoNetOffset, lvl); }
    float TrueStrike(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrueStrike, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(MeepoEarthbind) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MeepoEarthbind), "MeepoEarthbind must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MeepoGeostrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoGeostrike;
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
static_assert(sizeof(MeepoGeostrike) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoGeostrike), "MeepoGeostrike must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoMegameepo : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoMegameepo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool HasSwappedAbilities() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasSwappedAbilities); } // m_bHasSwappedAbilities
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    Duration DamageDistributionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDistributionDuration, lvl); }
    Duration EndKnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndKnockbackDuration, lvl); }
    Distance EndKnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndKnockbackDistance, lvl); }
    float EndKnockbackHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EndKnockbackHeight, lvl); }
    float StatsPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatsPct, lvl); }
    float PoofDamageFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PoofDamageFactor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PoofDamageFactor, lvl); }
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
static_assert(sizeof(MeepoMegameepo) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MeepoMegameepo), "MeepoMegameepo must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MeepoMegameepoFling : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoMegameepoFling;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage FlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FlingDamage, lvl); }
    Distance FlingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FlingRadius, lvl); }
    float FlingMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlingMovespeed, lvl); }
    Duration FlingSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlingSlowDuration, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FlingRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlingSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeepoMegameepoFling) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MeepoMegameepoFling), "MeepoMegameepoFling must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MeepoPackRat : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoPackRat;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PackRat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PackRat, lvl); }
    Duration CooldownPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownPct, lvl); }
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
static_assert(sizeof(MeepoPackRat) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoPackRat), "MeepoPackRat must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoPetrify : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoPetrify;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Health HpRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpRestore, lvl); }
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
static_assert(sizeof(MeepoPetrify) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MeepoPetrify), "MeepoPetrify must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MeepoPoof : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MeepoPoof;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration CastDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CastDuration, lvl); }
    Damage PoofDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PoofDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PoofDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CastDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeepoPoof) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(MeepoPoof), "MeepoPoof must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class MeepoRansack : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoRansack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealthStealHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthStealHeroes, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthStealHeroes, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeepoRansack) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoRansack), "MeepoRansack must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoStickyFingers : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoStickyFingers;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusChoice(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChoice, lvl); }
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
static_assert(sizeof(MeepoStickyFingers) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoStickyFingers), "MeepoStickyFingers must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
