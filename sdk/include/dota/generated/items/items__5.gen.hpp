#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/item_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

class SolarCrest : public ItemOf<SolarCrest, ItemId::SolarCrest, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::SolarCrest;
    using Base = ItemOf<SolarCrest, ItemId::SolarCrest, Target::Unit>;
    using Base::Base;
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

class SoulBooster : public ItemOf<SoulBooster, ItemId::SoulBooster, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SoulBooster;
    using Base = ItemOf<SoulBooster, ItemId::SoulBooster, Target::Passive>;
    using Base::Base;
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

class SparkOfCourage : public ItemOf<SparkOfCourage, ItemId::SparkOfCourage, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SparkOfCourage;
    using Base = ItemOf<SparkOfCourage, ItemId::SparkOfCourage, Target::Passive>;
    using Base::Base;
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

class SpecialistsArray : public ItemOf<SpecialistsArray, ItemId::SpecialistsArray, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SpecialistsArray;
    using Base = ItemOf<SpecialistsArray, ItemId::SpecialistsArray, Target::Passive>;
    using Base::Base;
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

class SpellPrism : public ItemOf<SpellPrism, ItemId::SpellPrism, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SpellPrism;
    using Base = ItemOf<SpellPrism, ItemId::SpellPrism, Target::Passive>;
    using Base::Base;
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

class Sphere : public ItemOf<Sphere, ItemId::Sphere, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Sphere;
    using Base = ItemOf<Sphere, ItemId::Sphere, Target::Unit>;
    using Base::Base;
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

class SpiderLegs : public ItemOf<SpiderLegs, ItemId::SpiderLegs, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::SpiderLegs;
    using Base = ItemOf<SpiderLegs, ItemId::SpiderLegs, Target::NoTarget>;
    using Base::Base;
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

class SpiritVessel : public ItemOf<SpiritVessel, ItemId::SpiritVessel, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::SpiritVessel;
    using Base = ItemOf<SpiritVessel, ItemId::SpiritVessel, Target::Unit>;
    using Base::Base;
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

class Splintmail : public ItemOf<Splintmail, ItemId::Splintmail, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Splintmail;
    using Base = ItemOf<Splintmail, ItemId::Splintmail, Target::Passive>;
    using Base::Base;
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

class SpyGadget : public ItemOf<SpyGadget, ItemId::SpyGadget, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SpyGadget;
    using Base = ItemOf<SpyGadget, ItemId::SpyGadget, Target::Passive>;
    using Base::Base;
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

class StaffOfWizardry : public ItemOf<StaffOfWizardry, ItemId::StaffOfWizardry, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::StaffOfWizardry;
    using Base = ItemOf<StaffOfWizardry, ItemId::StaffOfWizardry, Target::Passive>;
    using Base::Base;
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

class StarMace : public ItemOf<StarMace, ItemId::StarMace, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::StarMace;
    using Base = ItemOf<StarMace, ItemId::StarMace, Target::Passive>;
    using Base::Base;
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

class StonefeatherSatchel : public ItemOf<StonefeatherSatchel, ItemId::StonefeatherSatchel, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::StonefeatherSatchel;
    using Base = ItemOf<StonefeatherSatchel, ItemId::StonefeatherSatchel, Target::NoTarget>;
    using Base::Base;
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

class Stormcrafter : public ItemOf<Stormcrafter, ItemId::Stormcrafter, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Stormcrafter;
    using Base = ItemOf<Stormcrafter, ItemId::Stormcrafter, Target::Passive>;
    using Base::Base;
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

class StoutShield : public ItemOf<StoutShield, ItemId::StoutShield, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::StoutShield;
    using Base = ItemOf<StoutShield, ItemId::StoutShield, Target::Passive>;
    using Base::Base;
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

class SuperBlink : public ItemOf<SuperBlink, ItemId::SuperBlink, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::SuperBlink;
    using Base = ItemOf<SuperBlink, ItemId::SuperBlink, Target::Point>;
    using Base::Base;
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

class SwiftBlink : public ItemOf<SwiftBlink, ItemId::SwiftBlink, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::SwiftBlink;
    using Base = ItemOf<SwiftBlink, ItemId::SwiftBlink, Target::Point>;
    using Base::Base;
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

class TalismanOfEvasion : public ItemOf<TalismanOfEvasion, ItemId::TalismanOfEvasion, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TalismanOfEvasion;
    using Base = ItemOf<TalismanOfEvasion, ItemId::TalismanOfEvasion, Target::Passive>;
    using Base::Base;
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

class Tango : public ItemOf<Tango, ItemId::Tango, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Tango;
    using Base = ItemOf<Tango, ItemId::Tango, Target::Unit>;
    using Base::Base;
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

class TangoSingle : public ItemOf<TangoSingle, ItemId::TangoSingle, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::TangoSingle;
    using Base = ItemOf<TangoSingle, ItemId::TangoSingle, Target::Unit>;
    using Base::Base;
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

class TheLeveller : public ItemOf<TheLeveller, ItemId::TheLeveller, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TheLeveller;
    using Base = ItemOf<TheLeveller, ItemId::TheLeveller, Target::Passive>;
    using Base::Base;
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

class ThirdEye : public ItemOf<ThirdEye, ItemId::ThirdEye, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ThirdEye;
    using Base = ItemOf<ThirdEye, ItemId::ThirdEye, Target::Passive>;
    using Base::Base;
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

class TiaraOfSelemene : public ItemOf<TiaraOfSelemene, ItemId::TiaraOfSelemene, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TiaraOfSelemene;
    using Base = ItemOf<TiaraOfSelemene, ItemId::TiaraOfSelemene, Target::Passive>;
    using Base::Base;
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

class Tier1Token : public ItemOf<Tier1Token, ItemId::Tier1Token, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Tier1Token;
    using Base = ItemOf<Tier1Token, ItemId::Tier1Token, Target::NoTarget>;
    using Base::Base;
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

class Tier2Token : public ItemOf<Tier2Token, ItemId::Tier2Token, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Tier2Token;
    using Base = ItemOf<Tier2Token, ItemId::Tier2Token, Target::NoTarget>;
    using Base::Base;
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

class Tier3Token : public ItemOf<Tier3Token, ItemId::Tier3Token, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Tier3Token;
    using Base = ItemOf<Tier3Token, ItemId::Tier3Token, Target::NoTarget>;
    using Base::Base;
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

class Tier4Token : public ItemOf<Tier4Token, ItemId::Tier4Token, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Tier4Token;
    using Base = ItemOf<Tier4Token, ItemId::Tier4Token, Target::NoTarget>;
    using Base::Base;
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

class Tier5Token : public ItemOf<Tier5Token, ItemId::Tier5Token, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Tier5Token;
    using Base = ItemOf<Tier5Token, ItemId::Tier5Token, Target::NoTarget>;
    using Base::Base;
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

class TimelessRelic : public ItemOf<TimelessRelic, ItemId::TimelessRelic, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TimelessRelic;
    using Base = ItemOf<TimelessRelic, ItemId::TimelessRelic, Target::Passive>;
    using Base::Base;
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

class TitanSliver : public ItemOf<TitanSliver, ItemId::TitanSliver, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TitanSliver;
    using Base = ItemOf<TitanSliver, ItemId::TitanSliver, Target::Passive>;
    using Base::Base;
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

class TomeOfAghanim : public ItemOf<TomeOfAghanim, ItemId::TomeOfAghanim, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::TomeOfAghanim;
    using Base = ItemOf<TomeOfAghanim, ItemId::TomeOfAghanim, Target::Unit>;
    using Base::Base;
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

class TomeOfKnowledge : public ItemOf<TomeOfKnowledge, ItemId::TomeOfKnowledge, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::TomeOfKnowledge;
    using Base = ItemOf<TomeOfKnowledge, ItemId::TomeOfKnowledge, Target::NoTarget>;
    using Base::Base;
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

class TomeOfOmniscience : public ItemOf<TomeOfOmniscience, ItemId::TomeOfOmniscience, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TomeOfOmniscience;
    using Base = ItemOf<TomeOfOmniscience, ItemId::TomeOfOmniscience, Target::Passive>;
    using Base::Base;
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

class Tpscroll : public ItemOf<Tpscroll, ItemId::Tpscroll, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Tpscroll;
    using Base = ItemOf<Tpscroll, ItemId::Tpscroll, Target::Point>;
    using Base::Base;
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

class TranquilBoots : public ItemOf<TranquilBoots, ItemId::TranquilBoots, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TranquilBoots;
    using Base = ItemOf<TranquilBoots, ItemId::TranquilBoots, Target::Passive>;
    using Base::Base;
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

class TravelBoots : public ItemOf<TravelBoots, ItemId::TravelBoots, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TravelBoots;
    using Base = ItemOf<TravelBoots, ItemId::TravelBoots, Target::Passive>;
    using Base::Base;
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

class TravelBoots2 : public ItemOf<TravelBoots2, ItemId::TravelBoots2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TravelBoots2;
    using Base = ItemOf<TravelBoots2, ItemId::TravelBoots2, Target::Passive>;
    using Base::Base;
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

class TricksterCloak : public ItemOf<TricksterCloak, ItemId::TricksterCloak, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::TricksterCloak;
    using Base = ItemOf<TricksterCloak, ItemId::TricksterCloak, Target::NoTarget>;
    using Base::Base;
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

class Trident : public ItemOf<Trident, ItemId::Trident, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Trident;
    using Base = ItemOf<Trident, ItemId::Trident, Target::Passive>;
    using Base::Base;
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

class TrustyShovel : public ItemOf<TrustyShovel, ItemId::TrustyShovel, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::TrustyShovel;
    using Base = ItemOf<TrustyShovel, ItemId::TrustyShovel, Target::Point>;
    using Base::Base;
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

class TurtleShell : public ItemOf<TurtleShell, ItemId::TurtleShell, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TurtleShell;
    using Base = ItemOf<TurtleShell, ItemId::TurtleShell, Target::Passive>;
    using Base::Base;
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

class UltimateOrb : public ItemOf<UltimateOrb, ItemId::UltimateOrb, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UltimateOrb;
    using Base = ItemOf<UltimateOrb, ItemId::UltimateOrb, Target::Passive>;
    using Base::Base;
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

class UltimateScepter : public ItemOf<UltimateScepter, ItemId::UltimateScepter, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UltimateScepter;
    using Base = ItemOf<UltimateScepter, ItemId::UltimateScepter, Target::Passive>;
    using Base::Base;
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

class UltimateScepter2 : public ItemOf<UltimateScepter2, ItemId::UltimateScepter2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UltimateScepter2;
    using Base = ItemOf<UltimateScepter2, ItemId::UltimateScepter2, Target::Passive>;
    using Base::Base;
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

class UltimateScepterRoshan : public ItemOf<UltimateScepterRoshan, ItemId::UltimateScepterRoshan, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::UltimateScepterRoshan;
    using Base = ItemOf<UltimateScepterRoshan, ItemId::UltimateScepterRoshan, Target::NoTarget>;
    using Base::Base;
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

class UnrelentingEye : public ItemOf<UnrelentingEye, ItemId::UnrelentingEye, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UnrelentingEye;
    using Base = ItemOf<UnrelentingEye, ItemId::UnrelentingEye, Target::Passive>;
    using Base::Base;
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

class UnstableWand : public ItemOf<UnstableWand, ItemId::UnstableWand, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::UnstableWand;
    using Base = ItemOf<UnstableWand, ItemId::UnstableWand, Target::NoTarget>;
    using Base::Base;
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

class UnwaveringCondition : public ItemOf<UnwaveringCondition, ItemId::UnwaveringCondition, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::UnwaveringCondition;
    using Base = ItemOf<UnwaveringCondition, ItemId::UnwaveringCondition, Target::Passive>;
    using Base::Base;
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

class UrnOfShadows : public ItemOf<UrnOfShadows, ItemId::UrnOfShadows, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::UrnOfShadows;
    using Base = ItemOf<UrnOfShadows, ItemId::UrnOfShadows, Target::Unit>;
    using Base::Base;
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

class Vambrace : public ItemOf<Vambrace, ItemId::Vambrace, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Vambrace;
    using Base = ItemOf<Vambrace, ItemId::Vambrace, Target::NoTarget>;
    using Base::Base;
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

class VampireFangs : public ItemOf<VampireFangs, ItemId::VampireFangs, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VampireFangs;
    using Base = ItemOf<VampireFangs, ItemId::VampireFangs, Target::Passive>;
    using Base::Base;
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

class Vanguard : public ItemOf<Vanguard, ItemId::Vanguard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Vanguard;
    using Base = ItemOf<Vanguard, ItemId::Vanguard, Target::Passive>;
    using Base::Base;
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

class VeilOfDiscord : public ItemOf<VeilOfDiscord, ItemId::VeilOfDiscord, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::VeilOfDiscord;
    using Base = ItemOf<VeilOfDiscord, ItemId::VeilOfDiscord, Target::NoTarget>;
    using Base::Base;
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

class VengeancesShadow : public ItemOf<VengeancesShadow, ItemId::VengeancesShadow, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VengeancesShadow;
    using Base = ItemOf<VengeancesShadow, ItemId::VengeancesShadow, Target::Passive>;
    using Base::Base;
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

class VenomGland : public ItemOf<VenomGland, ItemId::VenomGland, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VenomGland;
    using Base = ItemOf<VenomGland, ItemId::VenomGland, Target::Passive>;
    using Base::Base;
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

class VindicatorsAxe : public ItemOf<VindicatorsAxe, ItemId::VindicatorsAxe, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VindicatorsAxe;
    using Base = ItemOf<VindicatorsAxe, ItemId::VindicatorsAxe, Target::Passive>;
    using Base::Base;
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

class VitalityBooster : public ItemOf<VitalityBooster, ItemId::VitalityBooster, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VitalityBooster;
    using Base = ItemOf<VitalityBooster, ItemId::VitalityBooster, Target::Passive>;
    using Base::Base;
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

class Vladmir : public ItemOf<Vladmir, ItemId::Vladmir, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Vladmir;
    using Base = ItemOf<Vladmir, ItemId::Vladmir, Target::Passive>;
    using Base::Base;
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

class VoidStone : public ItemOf<VoidStone, ItemId::VoidStone, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VoidStone;
    using Base = ItemOf<VoidStone, ItemId::VoidStone, Target::Passive>;
    using Base::Base;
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

class VoodooMask : public ItemOf<VoodooMask, ItemId::VoodooMask, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VoodooMask;
    using Base = ItemOf<VoodooMask, ItemId::VoodooMask, Target::Passive>;
    using Base::Base;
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

class WandOfSanctitude : public ItemOf<WandOfSanctitude, ItemId::WandOfSanctitude, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WandOfSanctitude;
    using Base = ItemOf<WandOfSanctitude, ItemId::WandOfSanctitude, Target::Passive>;
    using Base::Base;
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

class WandOfTheBrine : public ItemOf<WandOfTheBrine, ItemId::WandOfTheBrine, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WandOfTheBrine;
    using Base = ItemOf<WandOfTheBrine, ItemId::WandOfTheBrine, Target::Passive>;
    using Base::Base;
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

class WardDispenser : public ItemOf<WardDispenser, ItemId::WardDispenser, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::WardDispenser;
    using Base = ItemOf<WardDispenser, ItemId::WardDispenser, Target::Point>;
    using Base::Base;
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

class WardObserver : public ItemOf<WardObserver, ItemId::WardObserver, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::WardObserver;
    using Base = ItemOf<WardObserver, ItemId::WardObserver, Target::Point>;
    using Base::Base;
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

class WardSentry : public ItemOf<WardSentry, ItemId::WardSentry, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::WardSentry;
    using Base = ItemOf<WardSentry, ItemId::WardSentry, Target::Point>;
    using Base::Base;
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

class Warhammer : public ItemOf<Warhammer, ItemId::Warhammer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Warhammer;
    using Base = ItemOf<Warhammer, ItemId::Warhammer, Target::Passive>;
    using Base::Base;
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

class WeightedDice : public ItemOf<WeightedDice, ItemId::WeightedDice, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WeightedDice;
    using Base = ItemOf<WeightedDice, ItemId::WeightedDice, Target::Passive>;
    using Base::Base;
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

class WhisperOfTheDread : public ItemOf<WhisperOfTheDread, ItemId::WhisperOfTheDread, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WhisperOfTheDread;
    using Base = ItemOf<WhisperOfTheDread, ItemId::WhisperOfTheDread, Target::Passive>;
    using Base::Base;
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

class WindLace : public ItemOf<WindLace, ItemId::WindLace, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WindLace;
    using Base = ItemOf<WindLace, ItemId::WindLace, Target::Passive>;
    using Base::Base;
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

class WitchBlade : public ItemOf<WitchBlade, ItemId::WitchBlade, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WitchBlade;
    using Base = ItemOf<WitchBlade, ItemId::WitchBlade, Target::Passive>;
    using Base::Base;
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

class WitchesSwitch : public ItemOf<WitchesSwitch, ItemId::WitchesSwitch, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WitchesSwitch;
    using Base = ItemOf<WitchesSwitch, ItemId::WitchesSwitch, Target::Passive>;
    using Base::Base;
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

class WitlessShako : public ItemOf<WitlessShako, ItemId::WitlessShako, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WitlessShako;
    using Base = ItemOf<WitlessShako, ItemId::WitlessShako, Target::Passive>;
    using Base::Base;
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

class WizardGlass : public ItemOf<WizardGlass, ItemId::WizardGlass, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WizardGlass;
    using Base = ItemOf<WizardGlass, ItemId::WizardGlass, Target::Passive>;
    using Base::Base;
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

class WizardHat : public ItemOf<WizardHat, ItemId::WizardHat, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WizardHat;
    using Base = ItemOf<WizardHat, ItemId::WizardHat, Target::Passive>;
    using Base::Base;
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

class WoodlandStriders : public ItemOf<WoodlandStriders, ItemId::WoodlandStriders, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::WoodlandStriders;
    using Base = ItemOf<WoodlandStriders, ItemId::WoodlandStriders, Target::NoTarget>;
    using Base::Base;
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

class WraithBand : public ItemOf<WraithBand, ItemId::WraithBand, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::WraithBand;
    using Base = ItemOf<WraithBand, ItemId::WraithBand, Target::Passive>;
    using Base::Base;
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

class WraithPact : public ItemOf<WraithPact, ItemId::WraithPact, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::WraithPact;
    using Base = ItemOf<WraithPact, ItemId::WraithPact, Target::Point>;
    using Base::Base;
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

class Yasha : public ItemOf<Yasha, ItemId::Yasha, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Yasha;
    using Base = ItemOf<Yasha, ItemId::Yasha, Target::Passive>;
    using Base::Base;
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

class YashaAndKaya : public ItemOf<YashaAndKaya, ItemId::YashaAndKaya, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::YashaAndKaya;
    using Base = ItemOf<YashaAndKaya, ItemId::YashaAndKaya, Target::Passive>;
    using Base::Base;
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

class AssaultCuirass : public ItemOf<AssaultCuirass, ItemId::AssaultCuirass, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AssaultCuirass;
    using Base = ItemOf<AssaultCuirass, ItemId::AssaultCuirass, Target::Passive>;
    using Base::Base;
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

class BagOfGold : public ItemOf<BagOfGold, ItemId::BagOfGold, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BagOfGold;
    using Base = ItemOf<BagOfGold, ItemId::BagOfGold, Target::Passive>;
    using Base::Base;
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

class BerserkersHood : public ItemOf<BerserkersHood, ItemId::BerserkersHood, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::BerserkersHood;
    using Base = ItemOf<BerserkersHood, ItemId::BerserkersHood, Target::NoTarget>;
    using Base::Base;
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

class Bloodslinger : public ItemOf<Bloodslinger, ItemId::Bloodslinger, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Bloodslinger;
    using Base = ItemOf<Bloodslinger, ItemId::Bloodslinger, Target::Point>;
    using Base::Base;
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

class BootsOfElven : public ItemOf<BootsOfElven, ItemId::BootsOfElven, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BootsOfElven;
    using Base = ItemOf<BootsOfElven, ItemId::BootsOfElven, Target::Passive>;
    using Base::Base;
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

class BootsOfSpeed : public ItemOf<BootsOfSpeed, ItemId::BootsOfSpeed, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BootsOfSpeed;
    using Base = ItemOf<BootsOfSpeed, ItemId::BootsOfSpeed, Target::Passive>;
    using Base::Base;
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

class BootsOfTravel : public ItemOf<BootsOfTravel, ItemId::BootsOfTravel, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BootsOfTravel;
    using Base = ItemOf<BootsOfTravel, ItemId::BootsOfTravel, Target::Passive>;
    using Base::Base;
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

class BotChallengeMeteorStaff : public ItemOf<BotChallengeMeteorStaff, ItemId::BotChallengeMeteorStaff, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BotChallengeMeteorStaff;
    using Base = ItemOf<BotChallengeMeteorStaff, ItemId::BotChallengeMeteorStaff, Target::Passive>;
    using Base::Base;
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

class Caduceus : public ItemOf<Caduceus, ItemId::Caduceus, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Caduceus;
    using Base = ItemOf<Caduceus, ItemId::Caduceus, Target::Unit>;
    using Base::Base;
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

class ClaszianTimepiece : public ItemOf<ClaszianTimepiece, ItemId::ClaszianTimepiece, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ClaszianTimepiece;
    using Base = ItemOf<ClaszianTimepiece, ItemId::ClaszianTimepiece, Target::Passive>;
    using Base::Base;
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

class CraniumBasher : public ItemOf<CraniumBasher, ItemId::CraniumBasher, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::CraniumBasher;
    using Base = ItemOf<CraniumBasher, ItemId::CraniumBasher, Target::Passive>;
    using Base::Base;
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

class DagonUpgraded : public ItemOf<DagonUpgraded, ItemId::DagonUpgraded, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded;
    using Base = ItemOf<DagonUpgraded, ItemId::DagonUpgraded, Target::Passive>;
    using Base::Base;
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

class DagonUpgraded2 : public ItemOf<DagonUpgraded2, ItemId::DagonUpgraded2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded2;
    using Base = ItemOf<DagonUpgraded2, ItemId::DagonUpgraded2, Target::Passive>;
    using Base::Base;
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

class DagonUpgraded3 : public ItemOf<DagonUpgraded3, ItemId::DagonUpgraded3, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded3;
    using Base = ItemOf<DagonUpgraded3, ItemId::DagonUpgraded3, Target::Passive>;
    using Base::Base;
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
