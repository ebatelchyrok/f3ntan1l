#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group '_shared__7' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MeepoGeomancy : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoGeomancy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance TreeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeRadius, lvl); }
    float TreeRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreeRegen, lvl); }
    float DirtMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DirtMoveSpeed, lvl); }
    float WaterMoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterMoveSlow, lvl); }
    Duration WaterSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaterSlowDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreeRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaterSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterMoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeepoGeomancy) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoGeomancy), "MeepoGeomancy must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoInnatePackrat : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoInnatePackRat;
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
static_assert(sizeof(MeepoInnatePackrat) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoInnatePackrat), "MeepoInnatePackrat must stay a CAbilityBase-sized trivially copyable wrapper");
class MeepoInnateToughchoices : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MeepoInnateToughChoices;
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
static_assert(sizeof(MeepoInnateToughchoices) == sizeof(CAbilityBase) && __is_trivially_copyable(MeepoInnateToughchoices), "MeepoInnateToughchoices must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossInherentBuffs_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossInherentBuffs_2;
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
static_assert(sizeof(MinibossInherentBuffs_2) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossInherentBuffs_2), "MinibossInherentBuffs_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossMinionFollowingMovement_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossMinionFollowingMovement_2;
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
static_assert(sizeof(MinibossMinionFollowingMovement_2) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossMinionFollowingMovement_2), "MinibossMinionFollowingMovement_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossAlleviation : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossAlleviation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration AuraDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AuraDuration, lvl); }
    float HpRestorationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRestorationPct, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AuraDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossAlleviation) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossAlleviation), "MinibossAlleviation must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossFortification : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossFortification;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageReductionPerTower(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPerTower, lvl); }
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
static_assert(sizeof(MinibossFortification) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossFortification), "MinibossFortification must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossInherentbuffs : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossInherentBuffs;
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
static_assert(sizeof(MinibossInherentbuffs) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossInherentbuffs), "MinibossInherentbuffs must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossMinionDeflectingShield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossMinionDeflectingShield;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float MaxBarrierPctMaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBarrierPctMaxHealth, lvl); }
    float RegenerationToMaxSeconds(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenerationToMaxSeconds, lvl); }
    float DecayToZeroSeconds(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DecayToZeroSeconds, lvl); }
    Duration DamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageCooldown, lvl); }
    float DamageReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBarrierPctMaxHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossMinionDeflectingShield) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossMinionDeflectingShield), "MinibossMinionDeflectingShield must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossMinionFollowingmovement : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossMinionFollowingMovement;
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
static_assert(sizeof(MinibossMinionFollowingmovement) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossMinionFollowingmovement), "MinibossMinionFollowingmovement must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossMinionUnyieldingShield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossMinionUnyieldingShield;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb, lvl); }
    Duration AbsorbBonusPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbsorbBonusPerInterval, lvl); }
    float RegenPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenPerSecond, lvl); }
    float RegenBonusPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenBonusPerInterval, lvl); }
    float SmallerShield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SmallerShield, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenPerSecond, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossMinionUnyieldingShield) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossMinionUnyieldingShield), "MinibossMinionUnyieldingShield must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossRadiance : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossRadiance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Damage AuraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AuraDamage, lvl); }
    float AuraDamagePerUpgrade(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDamagePerUpgrade, lvl); }
    Duration AuraInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AuraInterval, lvl); }
    Duration AttackTimerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackTimerDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackTimerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossRadiance) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossRadiance), "MinibossRadiance must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossReflect : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossReflect;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PassiveReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveReflectionPct, lvl); }
    Duration PassiveReflectionBonusPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassiveReflectionBonusPerInterval, lvl); }
    float PassiveReflectionBonusPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveReflectionBonusPerKill, lvl); }
    float PassiveReflectionMaxFromKills(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveReflectionMaxFromKills, lvl); }
    float PassiveReflectionBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveReflectionBase, lvl); }
    Duration PassiveReflectionBasePerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassiveReflectionBasePerInterval, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration WaveInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaveInterval, lvl); }
    Duration PreviewDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PreviewDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PreviewDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossReflect) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossReflect), "MinibossReflect must stay a CAbilityBase-sized trivially copyable wrapper");
class MinibossUnyieldingShield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MinibossUnyieldingShield;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb, lvl); }
    Duration AbsorbBonusPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbsorbBonusPerInterval, lvl); }
    float RegenPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenPerSecond, lvl); }
    float RegenBonusPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenBonusPerInterval, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenPerSecond, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossUnyieldingShield) == sizeof(CAbilityBase) && __is_trivially_copyable(MinibossUnyieldingShield), "MinibossUnyieldingShield must stay a CAbilityBase-sized trivially copyable wrapper");
class MiranaCelestialQuiver_2 : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaCelestialQuiver_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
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
static_assert(sizeof(MiranaCelestialQuiver_2) == sizeof(CAutoCastAbility) && __is_trivially_copyable(MiranaCelestialQuiver_2), "MiranaCelestialQuiver_2 must stay a CAutoCastAbility-sized trivially copyable wrapper");
class MiranaCelestialquiver : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaCelestialQuiver;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusPotency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPotency, lvl); }
    float QuiverRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuiverRestore, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(MiranaCelestialquiver) == sizeof(CAutoCastAbility) && __is_trivially_copyable(MiranaCelestialquiver), "MiranaCelestialquiver must stay a CAutoCastAbility-sized trivially copyable wrapper");
class MiranaMoonlightshadow : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MiranaMoonlightShadow;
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
static_assert(sizeof(MiranaMoonlightshadow) == sizeof(CAbilityBase) && __is_trivially_copyable(MiranaMoonlightshadow), "MiranaMoonlightshadow must stay a CAbilityBase-sized trivially copyable wrapper");
class MiranaNightveil : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MiranaNightveil;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    float ChargesPerLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargesPerLevel, lvl); }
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
static_assert(sizeof(MiranaNightveil) == sizeof(CAbilityBase) && __is_trivially_copyable(MiranaNightveil), "MiranaNightveil must stay a CAbilityBase-sized trivially copyable wrapper");
class MonkeyKingTransfiguration_2 : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingTransfiguration_2;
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
static_assert(sizeof(MonkeyKingTransfiguration_2) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MonkeyKingTransfiguration_2), "MonkeyKingTransfiguration_2 must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MonkeykingFurarmy : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingFurArmy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    bool CreateMonkeys() const noexcept { return ReadField<bool>(schema::FieldId::m_bCreateMonkeys); } // m_bCreateMonkeys
    float NextCreationTime() const noexcept { return ReadField<float>(schema::FieldId::m_flNextCreationTime); } // m_flNextCreationTime
    float ScepterTime() const noexcept { return ReadField<float>(schema::FieldId::m_flScepterTime); } // m_flScepterTime
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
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
static_assert(sizeof(MonkeykingFurarmy) == sizeof(CAbilityBase) && __is_trivially_copyable(MonkeykingFurarmy), "MonkeykingFurarmy must stay a CAbilityBase-sized trivially copyable wrapper");
class MonkeykingQuadrupletap : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingQuadrupleTap;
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
static_assert(sizeof(MonkeykingQuadrupletap) == sizeof(CAbilityBase) && __is_trivially_copyable(MonkeykingQuadrupletap), "MonkeykingQuadrupletap must stay a CAbilityBase-sized trivially copyable wrapper");
class MonkeykingSpring : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingSpring;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos Pos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vPos); } // m_vPos
    float StartChannelTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartChannelTime); } // m_fStartChannelTime
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    int32_t RefCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRefCount); } // m_nRefCount
    int32_t FxIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFxIndex); } // m_nFxIndex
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
static_assert(sizeof(MonkeykingSpring) == sizeof(CAbilityBase) && __is_trivially_copyable(MonkeykingSpring), "MonkeykingSpring must stay a CAbilityBase-sized trivially copyable wrapper");
class MonkeykingSpringEarly : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingSpringEarly;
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
static_assert(sizeof(MonkeykingSpringEarly) == sizeof(CAbilityBase) && __is_trivially_copyable(MonkeykingSpringEarly), "MonkeykingSpringEarly must stay a CAbilityBase-sized trivially copyable wrapper");
class MonkeykingTransfiguration : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingTransfiguration;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration TransfigurationDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TransfigurationDuration, lvl); }
    Duration InitialCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TransfigurationDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeykingTransfiguration) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MonkeykingTransfiguration), "MonkeykingTransfiguration must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MonkeykingTransform : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingTransform;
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
static_assert(sizeof(MonkeykingTransform) == sizeof(CAbilityBase) && __is_trivially_copyable(MonkeykingTransform), "MonkeykingTransform must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingEbbAndFlow_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingEbbAndFlow_2;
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
static_assert(sizeof(MorphlingEbbAndFlow_2) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingEbbAndFlow_2), "MorphlingEbbAndFlow_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingEbbandflow : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingEbbAndFlow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration SwellUpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SwellUpDuration, lvl); }
    Duration SwellDownDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SwellDownDuration, lvl); }
    Duration SwellDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SwellDuration, lvl); }
    Duration MaxSwellDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxSwellDuration, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float StatsPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatsPct, lvl); }
    float AttackRangePerAgi(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRangePerAgi, lvl); }
    float MoveSpeedPerAgi(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedPerAgi, lvl); }
    float CastRangePerStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastRangePerStr, lvl); }
    float SlowResistPerStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistPerStr, lvl); }
    float ModelScaleMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScaleMin, lvl); }
    float ModelScaleMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScaleMax, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SwellUpDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistPerStr, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MorphlingEbbandflow) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingEbbandflow), "MorphlingEbbandflow must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingSyntropy : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingSyntropy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float MovementSlowMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowMax, lvl); }
    float MovementSlowMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowMin, lvl); }
    float AttackSlowMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlowMax, lvl); }
    float AttackSlowMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlowMin, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowMax, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MorphlingSyntropy) == sizeof(CAutoCastAbility) && __is_trivially_copyable(MorphlingSyntropy), "MorphlingSyntropy must stay a CAutoCastAbility-sized trivially copyable wrapper");
class MortyHop : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MortyHop;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos Target() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTarget); } // m_vTarget
    int32_t TrackerProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTrackerProjectile); } // m_iTrackerProjectile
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
static_assert(sizeof(MortyHop) == sizeof(CAbilityBase) && __is_trivially_copyable(MortyHop), "MortyHop must stay a CAbilityBase-sized trivially copyable wrapper");
class MortyHopLaunch : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MortyHopLaunch;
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
static_assert(sizeof(MortyHopLaunch) == sizeof(CAbilityBase) && __is_trivially_copyable(MortyHopLaunch), "MortyHopLaunch must stay a CAbilityBase-sized trivially copyable wrapper");
class MudgolemHurlbigboulder : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MudGolemHurlBigBoulder;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration MinTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinTravelTime, lvl); }
    Duration MaxTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxTravelTime, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MudgolemHurlbigboulder) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MudgolemHurlbigboulder), "MudgolemHurlbigboulder must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class NagaSirenSlithereenCutlass_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NagaSirenSlithereenCutlass_2;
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
static_assert(sizeof(NagaSirenSlithereenCutlass_2) == sizeof(CAbilityBase) && __is_trivially_copyable(NagaSirenSlithereenCutlass_2), "NagaSirenSlithereenCutlass_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class NagaSirenReelInAd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NagaSirenReelInAd;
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
static_assert(sizeof(NagaSirenReelInAd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NagaSirenReelInAd), "NagaSirenReelInAd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NagasirenSlithereencutlass : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NagaSirenSlithereenCutlass;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float MissChancePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChancePerStack, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NagasirenSlithereencutlass) == sizeof(CAbilityBase) && __is_trivially_copyable(NagasirenSlithereencutlass), "NagasirenSlithereencutlass must stay a CAbilityBase-sized trivially copyable wrapper");
class NeutralSpellImmunity_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NeutralSpellImmunity_2;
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
static_assert(sizeof(NeutralSpellImmunity_2) == sizeof(CAbilityBase) && __is_trivially_copyable(NeutralSpellImmunity_2), "NeutralSpellImmunity_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class NeutralGoldUpgradeAbility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NeutralGoldUpgradeAbility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpPct, lvl); }
    float XpBountyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpBountyPct, lvl); }
    float GoldBountyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldBountyPct, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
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
static_assert(sizeof(NeutralGoldUpgradeAbility) == sizeof(CAbilityBase) && __is_trivially_copyable(NeutralGoldUpgradeAbility), "NeutralGoldUpgradeAbility must stay a CAbilityBase-sized trivially copyable wrapper");
class NeutralSpellimmunity : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NeutralSpellImmunity;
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
static_assert(sizeof(NeutralSpellimmunity) == sizeof(CAbilityBase) && __is_trivially_copyable(NeutralSpellimmunity), "NeutralSpellimmunity must stay a CAbilityBase-sized trivially copyable wrapper");
class NeutralUpgrade : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NeutralUpgrade;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float IncreaseTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseTime, lvl); }
    Damage IncreaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IncreaseDamage, lvl); }
    float IncreaseAspd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseAspd, lvl); }
    float IncreaseHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseHealth, lvl); }
    float IncreaseArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseArmor, lvl); }
    float IncreaseGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseGold, lvl); }
    float IncreaseXp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseXp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NeutralUpgrade) == sizeof(CAbilityBase) && __is_trivially_copyable(NeutralUpgrade), "NeutralUpgrade must stay a CAbilityBase-sized trivially copyable wrapper");
class NevermorePresence : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NevermorePresence;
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
static_assert(sizeof(NevermorePresence) == sizeof(CAbilityBase) && __is_trivially_copyable(NevermorePresence), "NevermorePresence must stay a CAbilityBase-sized trivially copyable wrapper");
class NevermoreShadowraze : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NevermoreShadowraze;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    bool ReadyToSetCooldown() const noexcept { return ReadField<bool>(schema::FieldId::m_bReadyToSetCooldown); } // m_bReadyToSetCooldown
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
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
static_assert(sizeof(NevermoreShadowraze) == sizeof(CAbilityBase) && __is_trivially_copyable(NevermoreShadowraze), "NevermoreShadowraze must stay a CAbilityBase-sized trivially copyable wrapper");
class NianApocalypse : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianApocalypse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Timing() const noexcept { return ReadField<float>(schema::FieldId::m_flTiming); } // m_flTiming
    int32_t FxIndexRoar() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nfxIndex_roar); } // m_nfxIndex_roar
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
static_assert(sizeof(NianApocalypse) == sizeof(CAbilityBase) && __is_trivially_copyable(NianApocalypse), "NianApocalypse must stay a CAbilityBase-sized trivially copyable wrapper");
class Niancharge : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianCharge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    bool ChargeFinished() const noexcept { return ReadField<bool>(schema::FieldId::m_bChargeFinished); } // m_bChargeFinished
    bool PlayedChargeAnimation() const noexcept { return ReadField<bool>(schema::FieldId::m_bPlayedChargeAnimation); } // m_bPlayedChargeAnimation
    bool Pinning() const noexcept { return ReadField<bool>(schema::FieldId::m_bPinning); } // m_bPinning
    float PinStartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flPinStartTime); } // m_flPinStartTime
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    WorldPos TargetLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetLocation); } // m_vTargetLocation
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    int32_t CurProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iCurProjectileIndex); } // m_iCurProjectileIndex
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
static_assert(sizeof(Niancharge) == sizeof(CAbilityBase) && __is_trivially_copyable(Niancharge), "Niancharge must stay a CAbilityBase-sized trivially copyable wrapper");
class NianDive : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianDive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PlaybackRate() const noexcept { return ReadField<float>(schema::FieldId::m_flPlaybackRate); } // m_flPlaybackRate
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
static_assert(sizeof(NianDive) == sizeof(CAbilityBase) && __is_trivially_copyable(NianDive), "NianDive must stay a CAbilityBase-sized trivially copyable wrapper");
class NianEruption : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianEruption;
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
static_assert(sizeof(NianEruption) == sizeof(CAbilityBase) && __is_trivially_copyable(NianEruption), "NianEruption must stay a CAbilityBase-sized trivially copyable wrapper");
class NianFrenzy : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianFrenzy;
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
static_assert(sizeof(NianFrenzy) == sizeof(CAbilityBase) && __is_trivially_copyable(NianFrenzy), "NianFrenzy must stay a CAbilityBase-sized trivially copyable wrapper");
class NianGreaterbash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianGreaterBash;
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
static_assert(sizeof(NianGreaterbash) == sizeof(CAbilityBase) && __is_trivially_copyable(NianGreaterbash), "NianGreaterbash must stay a CAbilityBase-sized trivially copyable wrapper");
class NianHurricane : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianHurricane;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Timing() const noexcept { return ReadField<float>(schema::FieldId::m_flTiming); } // m_flTiming
    bool Forward() const noexcept { return ReadField<bool>(schema::FieldId::m_bForward); } // m_bForward
    bool UseWind() const noexcept { return ReadField<bool>(schema::FieldId::m_bUseWind); } // m_bUseWind
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FxIndexRoar() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nfxIndex_roar); } // m_nfxIndex_roar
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
static_assert(sizeof(NianHurricane) == sizeof(CAbilityBase) && __is_trivially_copyable(NianHurricane), "NianHurricane must stay a CAbilityBase-sized trivially copyable wrapper");
class NianLeap : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianLeap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PlaybackRate() const noexcept { return ReadField<float>(schema::FieldId::m_flPlaybackRate); } // m_flPlaybackRate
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
static_assert(sizeof(NianLeap) == sizeof(CAbilityBase) && __is_trivially_copyable(NianLeap), "NianLeap must stay a CAbilityBase-sized trivially copyable wrapper");
class NianRoar : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianRoar;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t CastCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCastCount); } // m_nCastCount
    int32_t Projectiles() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectiles); } // m_nProjectiles
    int32_t WaveCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWaveCount); } // m_nWaveCount
    float Timing() const noexcept { return ReadField<float>(schema::FieldId::m_flTiming); } // m_flTiming
    bool ScriptRoar() const noexcept { return ReadField<bool>(schema::FieldId::m_bScriptRoar); } // m_bScriptRoar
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
static_assert(sizeof(NianRoar) == sizeof(CAbilityBase) && __is_trivially_copyable(NianRoar), "NianRoar must stay a CAbilityBase-sized trivially copyable wrapper");
class NianSigils : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianSigils;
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
static_assert(sizeof(NianSigils) == sizeof(CAbilityBase) && __is_trivially_copyable(NianSigils), "NianSigils must stay a CAbilityBase-sized trivially copyable wrapper");
class NianTailSwipe : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianTailSwipe;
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
static_assert(sizeof(NianTailSwipe) == sizeof(CAbilityBase) && __is_trivially_copyable(NianTailSwipe), "NianTailSwipe must stay a CAbilityBase-sized trivially copyable wrapper");
class NianWaterball : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianWaterball;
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
static_assert(sizeof(NianWaterball) == sizeof(CAbilityBase) && __is_trivially_copyable(NianWaterball), "NianWaterball must stay a CAbilityBase-sized trivially copyable wrapper");
class NianWhirlpool : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NianWhirlpool;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Timing() const noexcept { return ReadField<float>(schema::FieldId::m_flTiming); } // m_flTiming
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
static_assert(sizeof(NianWhirlpool) == sizeof(CAbilityBase) && __is_trivially_copyable(NianWhirlpool), "NianWhirlpool must stay a CAbilityBase-sized trivially copyable wrapper");
class NightStalkerMidnightFeast_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerMidnightFeast_2;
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
static_assert(sizeof(NightStalkerMidnightFeast_2) == sizeof(CAbilityBase) && __is_trivially_copyable(NightStalkerMidnightFeast_2), "NightStalkerMidnightFeast_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class NightStalkerMidnightfeast : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerMidnightFeast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Health AttackHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::AttackHeal, lvl); }
    Health HpRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpRestore, lvl); }
    float MpRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MpRestore, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackHeal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NightStalkerMidnightfeast) == sizeof(CAbilityBase) && __is_trivially_copyable(NightStalkerMidnightfeast), "NightStalkerMidnightfeast must stay a CAbilityBase-sized trivially copyable wrapper");
class NyxAssassinNeuroSting_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinNeuroSting_2;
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
static_assert(sizeof(NyxAssassinNeuroSting_2) == sizeof(CAbilityBase) && __is_trivially_copyable(NyxAssassinNeuroSting_2), "NyxAssassinNeuroSting_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class NyxassassinNeurosting : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinNeuroSting;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ManaBurnPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaBurnPct, lvl); }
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
static_assert(sizeof(NyxassassinNeurosting) == sizeof(CAbilityBase) && __is_trivially_copyable(NyxassassinNeurosting), "NyxassassinNeurosting must stay a CAbilityBase-sized trivially copyable wrapper");
class NyxassassinScarabmetabolism : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinScarabMetabolism;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float OutOfCombatTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutOfCombatTime, lvl); }
    float HealthRegenPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenPct, lvl); }
    float ManaRegenPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenPct, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Damage BreaksOnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BreaksOnDamage, lvl); }
    float Multiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Multiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreaksOnDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NyxassassinScarabmetabolism) == sizeof(CAbilityBase) && __is_trivially_copyable(NyxassassinScarabmetabolism), "NyxassassinScarabmetabolism must stay a CAbilityBase-sized trivially copyable wrapper");
class NyxthSense : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NyxthSense;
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
static_assert(sizeof(NyxthSense) == sizeof(CAbilityBase) && __is_trivially_copyable(NyxthSense), "NyxthSense must stay a CAbilityBase-sized trivially copyable wrapper");
class ObsidianDestroyerObjurgation : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerObjurgation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BarrierFlat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierFlat, lvl); }
    float ManaToBarrier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaToBarrier, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Damage AllDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AllDamage, lvl); }
    float AutomaticTriggerThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AutomaticTriggerThreshold, lvl); }
    float AutomaticTriggerCd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AutomaticTriggerCd, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ObsidianDestroyerObjurgation) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ObsidianDestroyerObjurgation), "ObsidianDestroyerObjurgation must stay a CNoTargetAbility-sized trivially copyable wrapper");
class OdobenusBlight : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OdobenusBlight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
    Duration ArmorReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorReductionDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorReductionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OdobenusBlight) == sizeof(CAbilityBase) && __is_trivially_copyable(OdobenusBlight), "OdobenusBlight must stay a CAbilityBase-sized trivially copyable wrapper");
class OgreMagiSchool : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiSchool;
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
static_assert(sizeof(OgreMagiSchool) == sizeof(CAbilityBase) && __is_trivially_copyable(OgreMagiSchool), "OgreMagiSchool must stay a CAbilityBase-sized trivially copyable wrapper");
class OgresealFlop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreSealFlop;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle FlopTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hFlopTarget); } // m_hFlopTarget
    float MovementTurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementTurnRate, lvl); }
    Distance LeapDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeapDistance, lvl); }
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    float LeapAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapAcceleration, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage FlopDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FlopDamage, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float MaxBounces(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBounces, lvl); }
    Duration PlayerCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PlayerCastPoint, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlopDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OgresealFlop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(OgresealFlop), "OgresealFlop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class OgresealpupDisapprovalaura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OgreSealPupDisapprovalAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OgresealpupDisapprovalaura) == sizeof(CAbilityBase) && __is_trivially_copyable(OgresealpupDisapprovalaura), "OgresealpupDisapprovalaura must stay a CAbilityBase-sized trivially copyable wrapper");
class OmniknightInnateDegenAuraRadius : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OmniknightInnateDegenAuraRadius;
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
static_assert(sizeof(OmniknightInnateDegenAuraRadius) == sizeof(CAbilityBase) && __is_trivially_copyable(OmniknightInnateDegenAuraRadius), "OmniknightInnateDegenAuraRadius must stay a CAbilityBase-sized trivially copyable wrapper");
class OmniknightInnateHealinghammer : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OmniknightInnateHealingHammer;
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
static_assert(sizeof(OmniknightInnateHealinghammer) == sizeof(CAbilityBase) && __is_trivially_copyable(OmniknightInnateHealinghammer), "OmniknightInnateHealinghammer must stay a CAbilityBase-sized trivially copyable wrapper");
class OmniknightRighteouspath : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OmniknightRighteousPath;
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
static_assert(sizeof(OmniknightRighteouspath) == sizeof(CAbilityBase) && __is_trivially_copyable(OmniknightRighteouspath), "OmniknightRighteouspath must stay a CAbilityBase-sized trivially copyable wrapper");
class OracleDivinersDeck_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OracleDivinersDeck_2;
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
static_assert(sizeof(OracleDivinersDeck_2) == sizeof(CAbilityBase) && __is_trivially_copyable(OracleDivinersDeck_2), "OracleDivinersDeck_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class OracleDivinersdeck : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OracleDivinersDeck;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Enabled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Enabled, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SpellAmplification(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmplification, lvl); }
    float GoldBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldBonusPct, lvl); }
    float IntBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntBonusPct, lvl); }
    float HealAmplification(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplification, lvl); }
    float BarrierAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierAmount, lvl); }
    Duration BarrierRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierRestoreTime, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplification, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OracleDivinersdeck) == sizeof(CAbilityBase) && __is_trivially_copyable(OracleDivinersdeck), "OracleDivinersdeck must stay a CAbilityBase-sized trivially copyable wrapper");
class PhantomLancerIllusoryArmaments_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhantomLancerIllusoryArmaments_2;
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
static_assert(sizeof(PhantomLancerIllusoryArmaments_2) == sizeof(CAbilityBase) && __is_trivially_copyable(PhantomLancerIllusoryArmaments_2), "PhantomLancerIllusoryArmaments_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class PhantomlancerIllusoryarmaments : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhantomLancerIllusoryArmaments;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float OutgoingFloor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingFloor, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(PhantomlancerIllusoryarmaments) == sizeof(CAbilityBase) && __is_trivially_copyable(PhantomlancerIllusoryarmaments), "PhantomlancerIllusoryarmaments must stay a CAbilityBase-sized trivially copyable wrapper");
class PhoenixSunraytogglemoveempty : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixSunRayToggleMoveEmpty;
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
static_assert(sizeof(PhoenixSunraytogglemoveempty) == sizeof(CAbilityBase) && __is_trivially_copyable(PhoenixSunraytogglemoveempty), "PhoenixSunraytogglemoveempty must stay a CAbilityBase-sized trivially copyable wrapper");
class PineconeAcornshot : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PineConeAcornShot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    uint32_t AcornTree() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nAcornTree); } // m_nAcornTree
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
static_assert(sizeof(PineconeAcornshot) == sizeof(CAbilityBase) && __is_trivially_copyable(PineconeAcornshot), "PineconeAcornshot must stay a CAbilityBase-sized trivially copyable wrapper");
class PineconeShieldbash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PineConeShieldBash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(PineconeShieldbash) == sizeof(CAbilityBase) && __is_trivially_copyable(PineconeShieldbash), "PineconeShieldbash must stay a CAbilityBase-sized trivially copyable wrapper");
class PlusGuildBanner_2 : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PlusGuildBanner_2;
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
static_assert(sizeof(PlusGuildBanner_2) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PlusGuildBanner_2), "PlusGuildBanner_2 must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PlusHighFive_2 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PlusHighFive_2;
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
static_assert(sizeof(PlusHighFive_2) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PlusHighFive_2), "PlusHighFive_2 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PlusGuildbanner : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PlusGuildBanner;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Size(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Size, lvl); }
    float MaxSimultaneous(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSimultaneous, lvl); }
    Duration Lifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Lifetime, lvl); }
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
static_assert(sizeof(PlusGuildbanner) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PlusGuildbanner), "PlusGuildbanner must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PlusHighfive : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PlusHighFive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    Distance AcknowledgeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AcknowledgeRange, lvl); }
    Duration RequestDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    float HighFiveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HighFiveSpeed, lvl); }
    Duration AcknowledgedCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AcknowledgedCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PlusHighfive) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PlusHighfive), "PlusHighfive must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PrimalCompanion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PrimalCompanion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle CurrentBrewling() const noexcept { return ReadField<Handle>(schema::FieldId::m_hCurrentBrewling); } // m_hCurrentBrewling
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
static_assert(sizeof(PrimalCompanion) == sizeof(CAbilityBase) && __is_trivially_copyable(PrimalCompanion), "PrimalCompanion must stay a CAbilityBase-sized trivially copyable wrapper");
class PudgeGraftflesh : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PudgeGraftFlesh;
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
static_assert(sizeof(PudgeGraftflesh) == sizeof(CAbilityBase) && __is_trivially_copyable(PudgeGraftflesh), "PudgeGraftflesh must stay a CAbilityBase-sized trivially copyable wrapper");
class PudgeminibossArmorcorruption : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PudgeMinibossArmorCorruption;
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
static_assert(sizeof(PudgeminibossArmorcorruption) == sizeof(CAbilityBase) && __is_trivially_copyable(PudgeminibossArmorcorruption), "PudgeminibossArmorcorruption must stay a CAbilityBase-sized trivially copyable wrapper");
class PudgeminibossHatefulstrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PudgeMinibossHatefulStrike;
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
static_assert(sizeof(PudgeminibossHatefulstrike) == sizeof(CAbilityBase) && __is_trivially_copyable(PudgeminibossHatefulstrike), "PudgeminibossHatefulstrike must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
