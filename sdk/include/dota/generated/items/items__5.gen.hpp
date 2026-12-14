#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/async.hpp"

namespace dota::items {

class SolarCrest : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::SolarCrest;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float SelfMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMovementSpeed, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float TargetMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetMovementSpeed, lvl); }
    float TargetAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetAttackSpeed, lvl); }
    float TargetArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetArmor, lvl); }
    float SelfEfficacy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfEfficacy, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AbsorbAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbsorbAmount, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SolarCrest) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(SolarCrest), "SolarCrest must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class SoulBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SoulBooster;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SoulBooster) == sizeof(CPassiveItem) && __is_trivially_copyable(SoulBooster), "SoulBooster must stay a CPassiveItem-sized trivially copyable wrapper");

class SparkOfCourage : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SparkOfCourage;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float HealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SparkOfCourage) == sizeof(CPassiveItem) && __is_trivially_copyable(SparkOfCourage), "SparkOfCourage must stay a CPassiveItem-sized trivially copyable wrapper");

class SpecialistsArray : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SpecialistsArray;
    using CPassiveItem::CPassiveItem;
    float AllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllStats, lvl); }
    float Agility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Agility, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    Distance SecondaryTargetRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondaryTargetRangeBonus, lvl); }
    float SecondaryTargetAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryTargetAngle, lvl); }
    float ProcChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcChance, lvl); }
    Damage BaseProcDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseProcDmg, lvl); }
    float ProcDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcDmgPct, lvl); }
    float ProcDmgPctPrimaryTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcDmgPctPrimaryTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(SpecialistsArray) == sizeof(CPassiveItem) && __is_trivially_copyable(SpecialistsArray), "SpecialistsArray must stay a CPassiveItem-sized trivially copyable wrapper");

class SpellPrism : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SpellPrism;
    using CPassiveItem::CPassiveItem;
    Duration BonusCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusCooldown, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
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
static_assert(sizeof(SpellPrism) == sizeof(CPassiveItem) && __is_trivially_copyable(SpellPrism), "SpellPrism must stay a CPassiveItem-sized trivially copyable wrapper");

class Sphere : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Sphere;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Duration BlockCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlockCooldown, lvl); }
    Duration UpgradeAbsorbDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UpgradeAbsorbDuration, lvl); }
    Damage DamageAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UpgradeAbsorbDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Sphere) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Sphere), "Sphere must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class SpiderLegs : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::SpiderLegs;
    using CNoTargetItem::CNoTargetItem;
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float BonusMovementSpeedActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedActive, lvl); }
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
static_assert(sizeof(SpiderLegs) == sizeof(CNoTargetItem) && __is_trivially_copyable(SpiderLegs), "SpiderLegs must stay a CNoTargetItem-sized trivially copyable wrapper");

class SpiritVessel : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::SpiritVessel;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Distance SoulRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulRadius, lvl); }
    float SoulInitialCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulInitialCharge, lvl); }
    float SoulAdditionalCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulAdditionalCharges, lvl); }
    Health SoulHealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::SoulHealAmount, lvl); }
    Damage SoulDamageAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SoulDamageAmount, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float RestorationReductionEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorationReductionEnemy, lvl); }
    float EnemyHpDrain(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyHpDrain, lvl); }
    float EnemySlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemySlowPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulDamageAmount, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemySlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpiritVessel) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(SpiritVessel), "SpiritVessel must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Splintmail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Splintmail;
    using CPassiveItem::CPassiveItem;
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Splintmail) == sizeof(CPassiveItem) && __is_trivially_copyable(Splintmail), "Splintmail must stay a CPassiveItem-sized trivially copyable wrapper");

class SpyGadget : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SpyGadget;
    using CPassiveItem::CPassiveItem;
    Duration ScanCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScanCooldownReduction, lvl); }
    Distance AttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRange, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Distance AuraRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRange, lvl); }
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
static_assert(sizeof(SpyGadget) == sizeof(CPassiveItem) && __is_trivially_copyable(SpyGadget), "SpyGadget must stay a CPassiveItem-sized trivially copyable wrapper");

class StaffOfWizardry : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::StaffOfWizardry;
    using CPassiveItem::CPassiveItem;
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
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
static_assert(sizeof(StaffOfWizardry) == sizeof(CPassiveItem) && __is_trivially_copyable(StaffOfWizardry), "StaffOfWizardry must stay a CPassiveItem-sized trivially copyable wrapper");

class StarMace : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::StarMace;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(StarMace) == sizeof(CPassiveItem) && __is_trivially_copyable(StarMace), "StarMace must stay a CPassiveItem-sized trivially copyable wrapper");

class StonefeatherSatchel : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::StonefeatherSatchel;
    using CNoTargetItem::CNoTargetItem;
    int32_t Stat() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStat); } // m_iStat
    float KnockbackResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackResistance, lvl); }
    float FeatherMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FeatherMovespeed, lvl); }
    float RocksArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RocksArmor, lvl); }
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
static_assert(sizeof(StonefeatherSatchel) == sizeof(CNoTargetItem) && __is_trivially_copyable(StonefeatherSatchel), "StonefeatherSatchel must stay a CNoTargetItem-sized trivially copyable wrapper");

class Stormcrafter : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Stormcrafter;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float MaxTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTargets, lvl); }
    float PassiveMovementBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveMovementBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaxTargets, lvl); }
};
static_assert(sizeof(Stormcrafter) == sizeof(CPassiveItem) && __is_trivially_copyable(Stormcrafter), "Stormcrafter must stay a CPassiveItem-sized trivially copyable wrapper");

class StoutShield : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::StoutShield;
    using CPassiveItem::CPassiveItem;
    float DamageBlockMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockMelee, lvl); }
    float DamageBlockRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockRanged, lvl); }
    float BlockChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockChance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockMelee, lvl); }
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
static_assert(sizeof(StoutShield) == sizeof(CPassiveItem) && __is_trivially_copyable(StoutShield), "StoutShield must stay a CPassiveItem-sized trivially copyable wrapper");

class SuperBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SuperBlink;
    using CTargetedPointItem::CTargetedPointItem;
    Distance BlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    Distance BlinkRangeClamp(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp, lvl); }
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
static_assert(sizeof(SuperBlink) == sizeof(CTargetedPointItem) && __is_trivially_copyable(SuperBlink), "SuperBlink must stay a CTargetedPointItem-sized trivially copyable wrapper");

class SwiftBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SwiftBlink;
    using CTargetedPointItem::CTargetedPointItem;
    Distance BlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    Duration BlinkDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }
    Distance BlinkRangeClamp(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovement, lvl); }
    float BonusAgiActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgiActive, lvl); }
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
static_assert(sizeof(SwiftBlink) == sizeof(CTargetedPointItem) && __is_trivially_copyable(SwiftBlink), "SwiftBlink must stay a CTargetedPointItem-sized trivially copyable wrapper");

class TalismanOfEvasion : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TalismanOfEvasion;
    using CPassiveItem::CPassiveItem;
    float BonusEvasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusEvasion, lvl); }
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
static_assert(sizeof(TalismanOfEvasion) == sizeof(CPassiveItem) && __is_trivially_copyable(TalismanOfEvasion), "TalismanOfEvasion must stay a CPassiveItem-sized trivially copyable wrapper");

class Tango : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Tango;
    using CTargetedUnitItem::CTargetedUnitItem;
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float TooltipCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipCharges, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Tango) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Tango), "Tango must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class TangoSingle : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::TangoSingle;
    using CTargetedUnitItem::CTargetedUnitItem;
    float CreationTime() const noexcept { return ReadField<float>(schema::FieldId::m_flCreationTime); } // m_flCreationTime
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration DurationToUse(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationToUse, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TangoSingle) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(TangoSingle), "TangoSingle must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class TheLeveller : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TheLeveller;
    using CPassiveItem::CPassiveItem;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float Demolish(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Demolish, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TheLeveller) == sizeof(CPassiveItem) && __is_trivially_copyable(TheLeveller), "TheLeveller must stay a CPassiveItem-sized trivially copyable wrapper");

class ThirdEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ThirdEye;
    using CPassiveItem::CPassiveItem;
    Distance TruesightRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TruesightRadius, lvl); }
    float BonusVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusVision, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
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
static_assert(sizeof(ThirdEye) == sizeof(CPassiveItem) && __is_trivially_copyable(ThirdEye), "ThirdEye must stay a CPassiveItem-sized trivially copyable wrapper");

class TiaraOfSelemene : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TiaraOfSelemene;
    using CPassiveItem::CPassiveItem;
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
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
static_assert(sizeof(TiaraOfSelemene) == sizeof(CPassiveItem) && __is_trivially_copyable(TiaraOfSelemene), "TiaraOfSelemene must stay a CPassiveItem-sized trivially copyable wrapper");

class Tier1Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier1Token;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(Tier1Token) == sizeof(CNoTargetItem) && __is_trivially_copyable(Tier1Token), "Tier1Token must stay a CNoTargetItem-sized trivially copyable wrapper");

class Tier2Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier2Token;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(Tier2Token) == sizeof(CNoTargetItem) && __is_trivially_copyable(Tier2Token), "Tier2Token must stay a CNoTargetItem-sized trivially copyable wrapper");

class Tier3Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier3Token;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(Tier3Token) == sizeof(CNoTargetItem) && __is_trivially_copyable(Tier3Token), "Tier3Token must stay a CNoTargetItem-sized trivially copyable wrapper");

class Tier4Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier4Token;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(Tier4Token) == sizeof(CNoTargetItem) && __is_trivially_copyable(Tier4Token), "Tier4Token must stay a CNoTargetItem-sized trivially copyable wrapper");

class Tier5Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier5Token;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(Tier5Token) == sizeof(CNoTargetItem) && __is_trivially_copyable(Tier5Token), "Tier5Token must stay a CNoTargetItem-sized trivially copyable wrapper");

class TimelessRelic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TimelessRelic;
    using CPassiveItem::CPassiveItem;
    float DebuffAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffAmp, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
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
static_assert(sizeof(TimelessRelic) == sizeof(CPassiveItem) && __is_trivially_copyable(TimelessRelic), "TimelessRelic must stay a CPassiveItem-sized trivially copyable wrapper");

class TitanSliver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TitanSliver;
    using CPassiveItem::CPassiveItem;
    Damage BaseAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseAttackDamage, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackDamage, lvl); }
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
static_assert(sizeof(TitanSliver) == sizeof(CPassiveItem) && __is_trivially_copyable(TitanSliver), "TitanSliver must stay a CPassiveItem-sized trivially copyable wrapper");

class TomeOfAghanim : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::TomeOfAghanim;
    using CTargetedUnitItem::CTargetedUnitItem;
    Duration DurationMinutes(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationMinutes, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationMinutes, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TomeOfAghanim) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(TomeOfAghanim), "TomeOfAghanim must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class TomeOfKnowledge : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::TomeOfKnowledge;
    using CNoTargetItem::CNoTargetItem;
    float XpBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpBonus, lvl); }
    float XpPerUse(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpPerUse, lvl); }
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
static_assert(sizeof(TomeOfKnowledge) == sizeof(CNoTargetItem) && __is_trivially_copyable(TomeOfKnowledge), "TomeOfKnowledge must stay a CNoTargetItem-sized trivially copyable wrapper");

class TomeOfOmniscience : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TomeOfOmniscience;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(TomeOfOmniscience) == sizeof(CPassiveItem) && __is_trivially_copyable(TomeOfOmniscience), "TomeOfOmniscience must stay a CPassiveItem-sized trivially copyable wrapper");

class Tpscroll : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Tpscroll;
    using CTargetedPointItem::CTargetedPointItem;
    Distance MinimumDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinimumDistance, lvl); }
    Distance MaximumDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaximumDistance, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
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
static_assert(sizeof(Tpscroll) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Tpscroll), "Tpscroll must stay a CTargetedPointItem-sized trivially copyable wrapper");

class TranquilBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TranquilBoots;
    using CPassiveItem::CPassiveItem;
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Duration HealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    Health HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAmount, lvl); }
    Duration HealInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealInterval, lvl); }
    float BreakTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakTime, lvl); }
    float BreakCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakCount, lvl); }
    float BreakThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakThreshold, lvl); }
    float BrokenMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrokenMovementSpeed, lvl); }
    float BrokenHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrokenHealthRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TranquilBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(TranquilBoots), "TranquilBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class TravelBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TravelBoots;
    using CPassiveItem::CPassiveItem;
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Distance MaximumDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaximumDistance, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration TpCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TpCooldown, lvl); }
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
static_assert(sizeof(TravelBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(TravelBoots), "TravelBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class TravelBoots2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TravelBoots2;
    using CPassiveItem::CPassiveItem;
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Distance MaximumDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaximumDistance, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration TpCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TpCooldown, lvl); }
    Duration TpChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TpChannelTime, lvl); }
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
static_assert(sizeof(TravelBoots2) == sizeof(CPassiveItem) && __is_trivially_copyable(TravelBoots2), "TravelBoots2 must stay a CPassiveItem-sized trivially copyable wrapper");

class TricksterCloak : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::TricksterCloak;
    using CNoTargetItem::CNoTargetItem;
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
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
static_assert(sizeof(TricksterCloak) == sizeof(CNoTargetItem) && __is_trivially_copyable(TricksterCloak), "TricksterCloak must stay a CNoTargetItem-sized trivially copyable wrapper");

class Trident : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Trident;
    using CPassiveItem::CPassiveItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float MovementSpeedPercentBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPercentBonus, lvl); }
    float HpRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    float ManaRegenMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenMultiplier, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    Damage MagicDamageAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagicDamageAttack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamageAttack, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Trident) == sizeof(CPassiveItem) && __is_trivially_copyable(Trident), "Trident must stay a CPassiveItem-sized trivially copyable wrapper");

class TrustyShovel : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::TrustyShovel;
    using CTargetedPointItem::CTargetedPointItem;
    WorldPos ChannelPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vChannelPos); } // m_vChannelPos
    bool IsUnderwater() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsUnderwater); } // m_bIsUnderwater
    int32_t PhaseStartFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPhaseStartFXIndex); } // m_nPhaseStartFXIndex
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float ChanceBountyRune(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChanceBountyRune, lvl); }
    float ChanceOtherItem(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChanceOtherItem, lvl); }
    Duration KoboldDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KoboldDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KoboldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TrustyShovel) == sizeof(CTargetedPointItem) && __is_trivially_copyable(TrustyShovel), "TrustyShovel must stay a CTargetedPointItem-sized trivially copyable wrapper");

class TurtleShell : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TurtleShell;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(TurtleShell) == sizeof(CPassiveItem) && __is_trivially_copyable(TurtleShell), "TurtleShell must stay a CPassiveItem-sized trivially copyable wrapper");

class UltimateOrb : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UltimateOrb;
    using CPassiveItem::CPassiveItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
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
static_assert(sizeof(UltimateOrb) == sizeof(CPassiveItem) && __is_trivially_copyable(UltimateOrb), "UltimateOrb must stay a CPassiveItem-sized trivially copyable wrapper");

class UltimateScepter : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UltimateScepter;
    using CPassiveItem::CPassiveItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UltimateScepter) == sizeof(CPassiveItem) && __is_trivially_copyable(UltimateScepter), "UltimateScepter must stay a CPassiveItem-sized trivially copyable wrapper");

class UltimateScepter2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UltimateScepter2;
    using CPassiveItem::CPassiveItem;
    bool IsFromAlchemistScepter() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsFromAlchemistScepter); } // m_bIsFromAlchemistScepter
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
static_assert(sizeof(UltimateScepter2) == sizeof(CPassiveItem) && __is_trivially_copyable(UltimateScepter2), "UltimateScepter2 must stay a CPassiveItem-sized trivially copyable wrapper");

class UltimateScepterRoshan : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::UltimateScepterRoshan;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(UltimateScepterRoshan) == sizeof(CNoTargetItem) && __is_trivially_copyable(UltimateScepterRoshan), "UltimateScepterRoshan must stay a CNoTargetItem-sized trivially copyable wrapper");

class UnrelentingEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UnrelentingEye;
    using CPassiveItem::CPassiveItem;
    float MaxSlowRes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlowRes, lvl); }
    float HeroReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroReduction, lvl); }
    float StatusResPctIncreasePerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResPctIncreasePerHero, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlowRes, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UnrelentingEye) == sizeof(CPassiveItem) && __is_trivially_copyable(UnrelentingEye), "UnrelentingEye must stay a CPassiveItem-sized trivially copyable wrapper");

class UnstableWand : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::UnstableWand;
    using CNoTargetItem::CNoTargetItem;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllStats, lvl); }
    float ActiveMovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveMovespeedPct, lvl); }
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
static_assert(sizeof(UnstableWand) == sizeof(CNoTargetItem) && __is_trivially_copyable(UnstableWand), "UnstableWand must stay a CNoTargetItem-sized trivially copyable wrapper");

class UnwaveringCondition : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UnwaveringCondition;
    using CPassiveItem::CPassiveItem;
    float MaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UnwaveringCondition) == sizeof(CPassiveItem) && __is_trivially_copyable(UnwaveringCondition), "UnwaveringCondition must stay a CPassiveItem-sized trivially copyable wrapper");

class UrnOfShadows : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::UrnOfShadows;
    using CTargetedUnitItem::CTargetedUnitItem;
    Health SoulHealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::SoulHealAmount, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Distance SoulRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulRadius, lvl); }
    float SoulInitialCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulInitialCharge, lvl); }
    float SoulAdditionalCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulAdditionalCharges, lvl); }
    Damage SoulDamageAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SoulDamageAmount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulDamageAmount, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulHealAmount, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UrnOfShadows) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(UrnOfShadows), "UrnOfShadows must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Vambrace : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Vambrace;
    using CNoTargetItem::CNoTargetItem;
    int32_t Stat() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStat); } // m_iStat
    float BonusPrimaryStat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPrimaryStat, lvl); }
    float BonusSecondaryStat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSecondaryStat, lvl); }
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    float BonusMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicResistance, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(Vambrace) == sizeof(CNoTargetItem) && __is_trivially_copyable(Vambrace), "Vambrace must stay a CNoTargetItem-sized trivially copyable wrapper");

class VampireFangs : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VampireFangs;
    using CPassiveItem::CPassiveItem;
    float AttackLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackLifesteal, lvl); }
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float VisionLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionLoss, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VampireFangs) == sizeof(CPassiveItem) && __is_trivially_copyable(VampireFangs), "VampireFangs must stay a CPassiveItem-sized trivially copyable wrapper");

class Vanguard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Vanguard;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BlockDamageMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageMelee, lvl); }
    float BlockDamageRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageRanged, lvl); }
    float BlockChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockChance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageMelee, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Vanguard) == sizeof(CPassiveItem) && __is_trivially_copyable(Vanguard), "Vanguard must stay a CPassiveItem-sized trivially copyable wrapper");

class VeilOfDiscord : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::VeilOfDiscord;
    using CNoTargetItem::CNoTargetItem;
    Distance DebuffRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffRadius, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    Duration ResistDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ResistDebuffDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ResistDebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VeilOfDiscord) == sizeof(CNoTargetItem) && __is_trivially_copyable(VeilOfDiscord), "VeilOfDiscord must stay a CNoTargetItem-sized trivially copyable wrapper");

class VengeancesShadow : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VengeancesShadow;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(VengeancesShadow) == sizeof(CPassiveItem) && __is_trivially_copyable(VengeancesShadow), "VengeancesShadow must stay a CPassiveItem-sized trivially copyable wrapper");

class VenomGland : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VenomGland;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(VenomGland) == sizeof(CPassiveItem) && __is_trivially_copyable(VenomGland), "VenomGland must stay a CPassiveItem-sized trivially copyable wrapper");

class VindicatorsAxe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VindicatorsAxe;
    using CPassiveItem::CPassiveItem;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusSlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VindicatorsAxe) == sizeof(CPassiveItem) && __is_trivially_copyable(VindicatorsAxe), "VindicatorsAxe must stay a CPassiveItem-sized trivially copyable wrapper");

class VitalityBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VitalityBooster;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VitalityBooster) == sizeof(CPassiveItem) && __is_trivially_copyable(VitalityBooster), "VitalityBooster must stay a CPassiveItem-sized trivially copyable wrapper");

class Vladmir : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Vladmir;
    using CPassiveItem::CPassiveItem;
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float ArmorAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorAura, lvl); }
    float ManaRegenAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenAura, lvl); }
    float LifestealAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealAura, lvl); }
    Damage DamageAura(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAura, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float LifestealCreepsTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealCreepsTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAura, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealAura, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Vladmir) == sizeof(CPassiveItem) && __is_trivially_copyable(Vladmir), "Vladmir must stay a CPassiveItem-sized trivially copyable wrapper");

class VoidStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VoidStone;
    using CPassiveItem::CPassiveItem;
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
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
static_assert(sizeof(VoidStone) == sizeof(CPassiveItem) && __is_trivially_copyable(VoidStone), "VoidStone must stay a CPassiveItem-sized trivially copyable wrapper");

class VoodooMask : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VoodooMask;
    using CPassiveItem::CPassiveItem;
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VoodooMask) == sizeof(CPassiveItem) && __is_trivially_copyable(VoodooMask), "VoodooMask must stay a CPassiveItem-sized trivially copyable wrapper");

class WandOfSanctitude : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WandOfSanctitude;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(WandOfSanctitude) == sizeof(CPassiveItem) && __is_trivially_copyable(WandOfSanctitude), "WandOfSanctitude must stay a CPassiveItem-sized trivially copyable wrapper");

class WandOfTheBrine : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WandOfTheBrine;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(WandOfTheBrine) == sizeof(CPassiveItem) && __is_trivially_copyable(WandOfTheBrine), "WandOfTheBrine must stay a CPassiveItem-sized trivially copyable wrapper");

class WardDispenser : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WardDispenser;
    using CTargetedPointItem::CTargetedPointItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float ObserverCost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ObserverCost, lvl); }
    float SentryCost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SentryCost, lvl); }
    Duration LifetimeObserver(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LifetimeObserver, lvl); }
    Duration LifetimeSentry(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LifetimeSentry, lvl); }
    float ObserverVisionRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ObserverVisionRangeTooltip, lvl); }
    Duration ObserverDurationMinutesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ObserverDurationMinutesTooltip, lvl); }
    Duration SentryDurationMinutesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SentryDurationMinutesTooltip, lvl); }
    Distance TrueSightRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrueSightRange, lvl); }
    Distance CastRangeObserver(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeObserver, lvl); }
    Distance CastRangeSentry(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeSentry, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ObserverDurationMinutesTooltip, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WardDispenser) == sizeof(CTargetedPointItem) && __is_trivially_copyable(WardDispenser), "WardDispenser must stay a CTargetedPointItem-sized trivially copyable wrapper");

class WardObserver : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WardObserver;
    using CTargetedPointItem::CTargetedPointItem;
    Duration Lifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Lifetime, lvl); }
    float VisionRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionRangeTooltip, lvl); }
    Health HealthValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    [[deprecated("Use HealthValue()")]] Health Special_Health(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    Duration DurationMinutesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationMinutesTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Health, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationMinutesTooltip, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WardObserver) == sizeof(CTargetedPointItem) && __is_trivially_copyable(WardObserver), "WardObserver must stay a CTargetedPointItem-sized trivially copyable wrapper");

class WardSentry : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WardSentry;
    using CTargetedPointItem::CTargetedPointItem;
    Duration Lifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Lifetime, lvl); }
    Distance VisionRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRange, lvl); }
    Distance TrueSightRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrueSightRange, lvl); }
    Health HealthValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    [[deprecated("Use HealthValue()")]] Health Special_Health(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    Duration DurationMinutesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationMinutesTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Health, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationMinutesTooltip, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WardSentry) == sizeof(CTargetedPointItem) && __is_trivially_copyable(WardSentry), "WardSentry must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Warhammer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Warhammer;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(Warhammer) == sizeof(CPassiveItem) && __is_trivially_copyable(Warhammer), "Warhammer must stay a CPassiveItem-sized trivially copyable wrapper");

class WeightedDice : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WeightedDice;
    using CPassiveItem::CPassiveItem;
    float RollCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RollCount, lvl); }
    Damage BonusMaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusMaxDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMaxDamage, lvl); }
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
static_assert(sizeof(WeightedDice) == sizeof(CPassiveItem) && __is_trivially_copyable(WeightedDice), "WeightedDice must stay a CPassiveItem-sized trivially copyable wrapper");

class WhisperOfTheDread : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WhisperOfTheDread;
    using CPassiveItem::CPassiveItem;
    float VisionPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionPenalty, lvl); }
    Damage BonusSpellDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusSpellDamage, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamage, lvl); }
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
static_assert(sizeof(WhisperOfTheDread) == sizeof(CPassiveItem) && __is_trivially_copyable(WhisperOfTheDread), "WhisperOfTheDread must stay a CPassiveItem-sized trivially copyable wrapper");

class WindLace : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WindLace;
    using CPassiveItem::CPassiveItem;
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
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
static_assert(sizeof(WindLace) == sizeof(CPassiveItem) && __is_trivially_copyable(WindLace), "WindLace must stay a CPassiveItem-sized trivially copyable wrapper");

class WitchBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WitchBlade;
    using CPassiveItem::CPassiveItem;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float IntDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntDamageMultiplier, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntDamageMultiplier, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitchBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(WitchBlade), "WitchBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class WitchesSwitch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WitchesSwitch;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(WitchesSwitch) == sizeof(CPassiveItem) && __is_trivially_copyable(WitchesSwitch), "WitchesSwitch must stay a CPassiveItem-sized trivially copyable wrapper");

class WitlessShako : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WitlessShako;
    using CPassiveItem::CPassiveItem;
    float MaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    float MaxMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMana, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitlessShako) == sizeof(CPassiveItem) && __is_trivially_copyable(WitlessShako), "WitlessShako must stay a CPassiveItem-sized trivially copyable wrapper");

class WizardGlass : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WizardGlass;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(WizardGlass) == sizeof(CPassiveItem) && __is_trivially_copyable(WizardGlass), "WizardGlass must stay a CPassiveItem-sized trivially copyable wrapper");

class WizardHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WizardHat;
    using CPassiveItem::CPassiveItem;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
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
static_assert(sizeof(WizardHat) == sizeof(CPassiveItem) && __is_trivially_copyable(WizardHat), "WizardHat must stay a CPassiveItem-sized trivially copyable wrapper");

class WoodlandStriders : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::WoodlandStriders;
    using CNoTargetItem::CNoTargetItem;
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    Duration ActiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration TreeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WoodlandStriders) == sizeof(CNoTargetItem) && __is_trivially_copyable(WoodlandStriders), "WoodlandStriders must stay a CNoTargetItem-sized trivially copyable wrapper");

class WraithBand : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WraithBand;
    using CPassiveItem::CPassiveItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WraithBand) == sizeof(CPassiveItem) && __is_trivially_copyable(WraithBand), "WraithBand must stay a CPassiveItem-sized trivially copyable wrapper");

class WraithPact : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WraithPact;
    using CTargetedPointItem::CTargetedPointItem;
    Handle Ward() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWard); } // m_hWard
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float ArmorAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorAura, lvl); }
    float ManaRegenAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenAura, lvl); }
    float LifestealAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealAura, lvl); }
    float CreepLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    Damage DamageAura(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAura, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Distance PactAuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PactAuraRadius, lvl); }
    Damage DamagePenaltyAura(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamagePenaltyAura, lvl); }
    float AuraDps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDps, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAura, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealAura, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WraithPact) == sizeof(CTargetedPointItem) && __is_trivially_copyable(WraithPact), "WraithPact must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Yasha : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Yasha;
    using CPassiveItem::CPassiveItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float MovementSpeedPercentBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPercentBonus, lvl); }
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
static_assert(sizeof(Yasha) == sizeof(CPassiveItem) && __is_trivially_copyable(Yasha), "Yasha must stay a CPassiveItem-sized trivially copyable wrapper");

class YashaAndKaya : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::YashaAndKaya;
    using CPassiveItem::CPassiveItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float ManaRegenMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenMultiplier, lvl); }
    float MovementSpeedPercentBonusMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPercentBonusMelee, lvl); }
    float MovementSpeedPercentBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPercentBonus, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float CastSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSpeedPct, lvl); }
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
static_assert(sizeof(YashaAndKaya) == sizeof(CPassiveItem) && __is_trivially_copyable(YashaAndKaya), "YashaAndKaya must stay a CPassiveItem-sized trivially copyable wrapper");

class AssaultCuirass : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AssaultCuirass;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(AssaultCuirass) == sizeof(CPassiveItem) && __is_trivially_copyable(AssaultCuirass), "AssaultCuirass must stay a CPassiveItem-sized trivially copyable wrapper");

class BagOfGold : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BagOfGold;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(BagOfGold) == sizeof(CPassiveItem) && __is_trivially_copyable(BagOfGold), "BagOfGold must stay a CPassiveItem-sized trivially copyable wrapper");

class BerserkersHood : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::BerserkersHood;
    using CNoTargetItem::CNoTargetItem;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ViewAngleRestriction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ViewAngleRestriction, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(BerserkersHood) == sizeof(CNoTargetItem) && __is_trivially_copyable(BerserkersHood), "BerserkersHood must stay a CNoTargetItem-sized trivially copyable wrapper");

class Bloodslinger : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Bloodslinger;
    using CTargetedPointItem::CTargetedPointItem;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MovespeedSlowMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlowMin, lvl); }
    float MovespeedSlowMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlowMax, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float DamageOverTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageOverTime, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlowMin, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Bloodslinger) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Bloodslinger), "Bloodslinger must stay a CTargetedPointItem-sized trivially copyable wrapper");

class BootsOfElven : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfElven;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(BootsOfElven) == sizeof(CPassiveItem) && __is_trivially_copyable(BootsOfElven), "BootsOfElven must stay a CPassiveItem-sized trivially copyable wrapper");

class BootsOfSpeed : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfSpeed;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(BootsOfSpeed) == sizeof(CPassiveItem) && __is_trivially_copyable(BootsOfSpeed), "BootsOfSpeed must stay a CPassiveItem-sized trivially copyable wrapper");

class BootsOfTravel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfTravel;
    using CPassiveItem::CPassiveItem;
    float TeleportTimeOverride() const noexcept { return ReadField<float>(schema::FieldId::m_flTeleportTimeOverride); } // m_flTeleportTimeOverride
    bool PendingSellExcessScrolls() const noexcept { return ReadField<bool>(schema::FieldId::m_bPendingSellExcessScrolls); } // m_bPendingSellExcessScrolls
    bool QueueSellScrolls() const noexcept { return ReadField<bool>(schema::FieldId::m_bQueueSellScrolls); } // m_bQueueSellScrolls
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
static_assert(sizeof(BootsOfTravel) == sizeof(CPassiveItem) && __is_trivially_copyable(BootsOfTravel), "BootsOfTravel must stay a CPassiveItem-sized trivially copyable wrapper");

class BotChallengeMeteorStaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BotChallengeMeteorStaff;
    using CPassiveItem::CPassiveItem;
    WorldPos CastPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecCastPosition); } // m_vecCastPosition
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
static_assert(sizeof(BotChallengeMeteorStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(BotChallengeMeteorStaff), "BotChallengeMeteorStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class Caduceus : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Caduceus;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Damage BonusSpellDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusSpellDamage, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Health BonusHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHeal, lvl); }
    float Haste(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Haste, lvl); }
    Duration HasteDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HasteDuration, lvl); }
    Duration EnemyProcCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EnemyProcCooldown, lvl); }
    Duration AllyProcCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AllyProcCooldown, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    float PushTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PushTime, lvl); }
    Distance EnemyCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EnemyCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Caduceus) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Caduceus), "Caduceus must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ClaszianTimepiece : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ClaszianTimepiece;
    using CPassiveItem::CPassiveItem;
    float CastSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSpeedPct, lvl); }
    Duration CooldownSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownSlowPct, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ClaszianTimepiece) == sizeof(CPassiveItem) && __is_trivially_copyable(ClaszianTimepiece), "ClaszianTimepiece must stay a CPassiveItem-sized trivially copyable wrapper");

class CraniumBasher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CraniumBasher;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(CraniumBasher) == sizeof(CPassiveItem) && __is_trivially_copyable(CraniumBasher), "CraniumBasher must stay a CPassiveItem-sized trivially copyable wrapper");

class DagonUpgraded : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DagonUpgraded) == sizeof(CPassiveItem) && __is_trivially_copyable(DagonUpgraded), "DagonUpgraded must stay a CPassiveItem-sized trivially copyable wrapper");

class DagonUpgraded2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded2;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DagonUpgraded2) == sizeof(CPassiveItem) && __is_trivially_copyable(DagonUpgraded2), "DagonUpgraded2 must stay a CPassiveItem-sized trivially copyable wrapper");

class DagonUpgraded3 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded3;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DagonUpgraded3) == sizeof(CPassiveItem) && __is_trivially_copyable(DagonUpgraded3), "DagonUpgraded3 must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
