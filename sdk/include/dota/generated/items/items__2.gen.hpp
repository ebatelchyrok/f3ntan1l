#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/async.hpp"

namespace dota::items {

class CasterRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CasterRapier;
    using CPassiveItem::CPassiveItem;
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    Distance CastRangeLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeLimit, lvl); }
    Duration BackstabDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BackstabDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BackstabDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CasterRapier) == sizeof(CPassiveItem) && __is_trivially_copyable(CasterRapier), "CasterRapier must stay a CPassiveItem-sized trivially copyable wrapper");

class CeremonialRobe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CeremonialRobe;
    using CPassiveItem::CPassiveItem;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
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
static_assert(sizeof(CeremonialRobe) == sizeof(CPassiveItem) && __is_trivially_copyable(CeremonialRobe), "CeremonialRobe must stay a CPassiveItem-sized trivially copyable wrapper");

class Chainmail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Chainmail;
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
static_assert(sizeof(Chainmail) == sizeof(CPassiveItem) && __is_trivially_copyable(Chainmail), "Chainmail must stay a CPassiveItem-sized trivially copyable wrapper");

class ChasmStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ChasmStone;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Distance AoeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeBonus, lvl); }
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
static_assert(sizeof(ChasmStone) == sizeof(CPassiveItem) && __is_trivially_copyable(ChasmStone), "ChasmStone must stay a CPassiveItem-sized trivially copyable wrapper");

class Cheese : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Cheese;
    using CNoTargetItem::CNoTargetItem;
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    Health HealthRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestore, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Cheese) == sizeof(CNoTargetItem) && __is_trivially_copyable(Cheese), "Cheese must stay a CNoTargetItem-sized trivially copyable wrapper");

class ChippedVest : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ChippedVest;
    using CPassiveItem::CPassiveItem;
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Damage DamageReturnHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageReturnHero, lvl); }
    Damage DamageReturnCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageReturnCreep, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReturnHero, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChippedVest) == sizeof(CPassiveItem) && __is_trivially_copyable(ChippedVest), "ChippedVest must stay a CPassiveItem-sized trivially copyable wrapper");

class Circlet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Circlet;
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
static_assert(sizeof(Circlet) == sizeof(CPassiveItem) && __is_trivially_copyable(Circlet), "Circlet must stay a CPassiveItem-sized trivially copyable wrapper");

class Clarity : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Clarity;
    using CTargetedUnitItem::CTargetedUnitItem;
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Clarity) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Clarity), "Clarity must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Claymore : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Claymore;
    using CPassiveItem::CPassiveItem;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(Claymore) == sizeof(CPassiveItem) && __is_trivially_copyable(Claymore), "Claymore must stay a CPassiveItem-sized trivially copyable wrapper");

class Cloak : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Cloak;
    using CPassiveItem::CPassiveItem;
    float BonusMagicalArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicalArmor, lvl); }
    float TooltipResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipResist, lvl); }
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
static_assert(sizeof(Cloak) == sizeof(CPassiveItem) && __is_trivially_copyable(Cloak), "Cloak must stay a CPassiveItem-sized trivially copyable wrapper");

class CloakOfFlames : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CloakOfFlames;
    using CPassiveItem::CPassiveItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    Damage DamageIllusions(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageIllusions, lvl); }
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
static_assert(sizeof(CloakOfFlames) == sizeof(CPassiveItem) && __is_trivially_copyable(CloakOfFlames), "CloakOfFlames must stay a CPassiveItem-sized trivially copyable wrapper");

class ClumsyNet : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ClumsyNet;
    using CTargetedUnitItem::CTargetedUnitItem;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllStats, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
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
static_assert(sizeof(ClumsyNet) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(ClumsyNet), "ClumsyNet must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ComboBreaker : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ComboBreaker;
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
static_assert(sizeof(ComboBreaker) == sizeof(CPassiveItem) && __is_trivially_copyable(ComboBreaker), "ComboBreaker must stay a CPassiveItem-sized trivially copyable wrapper");

class ConsecratedWraps : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ConsecratedWraps;
    using CPassiveItem::CPassiveItem;
    bool Spent() const noexcept { return ReadField<bool>(schema::FieldId::m_bSpent); } // m_bSpent
    float BonusSpellResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellResist, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float MovementSpeedPctOnStackGain(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPctOnStackGain, lvl); }
    float StackThresholdDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackThresholdDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BarrierPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierPerStack, lvl); }
    float MaxBarrierTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBarrierTooltip, lvl); }
    Damage DamageMustBePlayerOwnedOrRoshan(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMustBePlayerOwnedOrRoshan, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackThresholdDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ConsecratedWraps) == sizeof(CPassiveItem) && __is_trivially_copyable(ConsecratedWraps), "ConsecratedWraps must stay a CPassiveItem-sized trivially copyable wrapper");

class Cornucopia : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Cornucopia;
    using CPassiveItem::CPassiveItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Cornucopia) == sizeof(CPassiveItem) && __is_trivially_copyable(Cornucopia), "Cornucopia must stay a CPassiveItem-sized trivially copyable wrapper");

class Courier : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Courier;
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
static_assert(sizeof(Courier) == sizeof(CNoTargetItem) && __is_trivially_copyable(Courier), "Courier must stay a CNoTargetItem-sized trivially copyable wrapper");

class CraggyCoat : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::CraggyCoat;
    using CNoTargetItem::CNoTargetItem;
    float ArmorBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorBonus, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    float ActiveArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveArmor, lvl); }
    Duration ActiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CraggyCoat) == sizeof(CNoTargetItem) && __is_trivially_copyable(CraggyCoat), "CraggyCoat must stay a CNoTargetItem-sized trivially copyable wrapper");

class CrellasCrozier : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::CrellasCrozier;
    using CNoTargetItem::CNoTargetItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ExtraSpellDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpellDamagePercent, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HealthSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthSteal, lvl); }
    Duration Interval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Interval, lvl); }
    Distance ActiveRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActiveRadius, lvl); }
    float MovespeedStealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedStealPct, lvl); }
    float ActiveHealthSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveHealthSteal, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpellDamagePercent, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrellasCrozier) == sizeof(CNoTargetItem) && __is_trivially_copyable(CrellasCrozier), "CrellasCrozier must stay a CNoTargetItem-sized trivially copyable wrapper");

class CripplingCrossbow : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::CripplingCrossbow;
    using CTargetedUnitItem::CTargetedUnitItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    float HealReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduce, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduce, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CripplingCrossbow) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(CripplingCrossbow), "CripplingCrossbow must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Crown : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Crown;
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
static_assert(sizeof(Crown) == sizeof(CPassiveItem) && __is_trivially_copyable(Crown), "Crown must stay a CPassiveItem-sized trivially copyable wrapper");

class Cyclone : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Cyclone;
    using CTargetedUnitItem::CTargetedUnitItem;
    Duration CycloneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CycloneDuration, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float TooltipDropDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDropDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDropDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CycloneDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Cyclone) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Cyclone), "Cyclone must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class DaggerOfRistul : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::DaggerOfRistul;
    using CNoTargetItem::CNoTargetItem;
    float Aspd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Aspd, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Health HealthSacrifice(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthSacrifice, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthSacrifice, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DaggerOfRistul) == sizeof(CNoTargetItem) && __is_trivially_copyable(DaggerOfRistul), "DaggerOfRistul must stay a CNoTargetItem-sized trivially copyable wrapper");

class Dagon2 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon2;
    using CTargetedUnitItem::CTargetedUnitItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Duration DamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDelay, lvl); }
    float ManaCostTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostTooltip, lvl); }
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(Dagon2) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Dagon2), "Dagon2 must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Dagon3 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon3;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDelay, lvl); }
    float ManaCostTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostTooltip, lvl); }
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(Dagon3) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Dagon3), "Dagon3 must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Dagon4 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon4;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDelay, lvl); }
    float ManaCostTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostTooltip, lvl); }
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(Dagon4) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Dagon4), "Dagon4 must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class DandelionAmulet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DandelionAmulet;
    using CPassiveItem::CPassiveItem;
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    Mana ManaValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::Mana, lvl); }
    [[deprecated("Use ManaValue()")]] Mana Special_Mana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::Mana, lvl); }
    float MagicBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicBlock, lvl); }
    Damage MinDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinDamage, lvl); }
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
static_assert(sizeof(DandelionAmulet) == sizeof(CPassiveItem) && __is_trivially_copyable(DandelionAmulet), "DandelionAmulet must stay a CPassiveItem-sized trivially copyable wrapper");

class DefiantShell : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DefiantShell;
    using CPassiveItem::CPassiveItem;
    Damage CounterDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CounterDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CounterDamage, lvl); }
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
static_assert(sizeof(DefiantShell) == sizeof(CPassiveItem) && __is_trivially_copyable(DefiantShell), "DefiantShell must stay a CPassiveItem-sized trivially copyable wrapper");

class DemonEdge : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DemonEdge;
    using CPassiveItem::CPassiveItem;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(DemonEdge) == sizeof(CPassiveItem) && __is_trivially_copyable(DemonEdge), "DemonEdge must stay a CPassiveItem-sized trivially copyable wrapper");

class Demonicon : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Demonicon;
    using CNoTargetItem::CNoTargetItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Duration SummonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Demonicon) == sizeof(CNoTargetItem) && __is_trivially_copyable(Demonicon), "Demonicon must stay a CNoTargetItem-sized trivially copyable wrapper");

class Desolator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Desolator;
    using CPassiveItem::CPassiveItem;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float CorruptionArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CorruptionArmor, lvl); }
    Duration CorruptionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CorruptionDuration, lvl); }
    float BonusDamagePerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerKill, lvl); }
    float BonusDamagePerAssist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerAssist, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CorruptionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Desolator) == sizeof(CPassiveItem) && __is_trivially_copyable(Desolator), "Desolator must stay a CPassiveItem-sized trivially copyable wrapper");

class Desolator2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Desolator2;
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
static_assert(sizeof(Desolator2) == sizeof(CPassiveItem) && __is_trivially_copyable(Desolator2), "Desolator2 must stay a CPassiveItem-sized trivially copyable wrapper");

class Devastator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Devastator;
    using CPassiveItem::CPassiveItem;
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float IntDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntDamageMultiplier, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float ActiveMresReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveMresReduction, lvl); }
    Duration ReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReductionDuration, lvl); }
    Duration PassiveCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassiveCooldown, lvl); }
    float BuildingEffectivenessPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingEffectivenessPct, lvl); }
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
static_assert(sizeof(Devastator) == sizeof(CPassiveItem) && __is_trivially_copyable(Devastator), "Devastator must stay a CPassiveItem-sized trivially copyable wrapper");

class DezunBloodrite : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DezunBloodrite;
    using CPassiveItem::CPassiveItem;
    float HealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPct, lvl); }
    float AoePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AoePct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(DezunBloodrite) == sizeof(CPassiveItem) && __is_trivially_copyable(DezunBloodrite), "DezunBloodrite must stay a CPassiveItem-sized trivially copyable wrapper");

class Diadem : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Diadem;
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
static_assert(sizeof(Diadem) == sizeof(CPassiveItem) && __is_trivially_copyable(Diadem), "Diadem must stay a CPassiveItem-sized trivially copyable wrapper");

class DiffusalBlade : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::DiffusalBlade;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Mana FeedbackManaBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::FeedbackManaBurn, lvl); }
    float PurgeRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeRate, lvl); }
    Duration PurgeRootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PurgeRootDuration, lvl); }
    Duration PurgeSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PurgeSlowDuration, lvl); }
    float DamagePerBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerBurn, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerBurn, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PurgeRootDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DiffusalBlade) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(DiffusalBlade), "DiffusalBlade must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class DimensionalDoorway : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DimensionalDoorway;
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
static_assert(sizeof(DimensionalDoorway) == sizeof(CPassiveItem) && __is_trivially_copyable(DimensionalDoorway), "DimensionalDoorway must stay a CPassiveItem-sized trivially copyable wrapper");

class Disperser : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Disperser;
    using CTargetedUnitItem::CTargetedUnitItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Mana FeedbackManaBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::FeedbackManaBurn, lvl); }
    float PurgeRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeRate, lvl); }
    Duration PurgeRootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PurgeRootDuration, lvl); }
    float DamagePerBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerBurn, lvl); }
    Duration EnemyEffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EnemyEffectDuration, lvl); }
    Duration AllyEffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AllyEffectDuration, lvl); }
    float MovementSpeedBuffRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedBuffRate, lvl); }
    float PhaseMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhaseMovementSpeed, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerBurn, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PurgeRootDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Disperser) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Disperser), "Disperser must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class DivineRegalia : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DivineRegalia;
    using CPassiveItem::CPassiveItem;
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamage, lvl); }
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
static_assert(sizeof(DivineRegalia) == sizeof(CPassiveItem) && __is_trivially_copyable(DivineRegalia), "DivineRegalia must stay a CPassiveItem-sized trivially copyable wrapper");

class DivineRegaliaBroken : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DivineRegaliaBroken;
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
static_assert(sizeof(DivineRegaliaBroken) == sizeof(CPassiveItem) && __is_trivially_copyable(DivineRegaliaBroken), "DivineRegaliaBroken must stay a CPassiveItem-sized trivially copyable wrapper");

class DormantCurio : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DormantCurio;
    using CPassiveItem::CPassiveItem;
    float ItemPotency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ItemPotency, lvl); }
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
static_assert(sizeof(DormantCurio) == sizeof(CPassiveItem) && __is_trivially_copyable(DormantCurio), "DormantCurio must stay a CPassiveItem-sized trivially copyable wrapper");

class Doubloon : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Doubloon;
    using CToggleItem::CToggleItem;
    float ConversionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ConversionPct, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float RegenBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenBonusPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Doubloon) == sizeof(CToggleItem) && __is_trivially_copyable(Doubloon), "Doubloon must stay a CToggleItem-sized trivially copyable wrapper");

class DragonLance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DragonLance;
    using CPassiveItem::CPassiveItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    Distance BaseAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAttackRange, lvl); }
    Distance BaseAttackRangeMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAttackRangeMelee, lvl); }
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
static_assert(sizeof(DragonLance) == sizeof(CPassiveItem) && __is_trivially_copyable(DragonLance), "DragonLance must stay a CPassiveItem-sized trivially copyable wrapper");

class DragonScale : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DragonScale;
    using CPassiveItem::CPassiveItem;
    float DamagePerSec(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSec, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSec, lvl); }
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
static_assert(sizeof(DragonScale) == sizeof(CPassiveItem) && __is_trivially_copyable(DragonScale), "DragonScale must stay a CPassiveItem-sized trivially copyable wrapper");

class DuelistGloves : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DuelistGloves;
    using CPassiveItem::CPassiveItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(DuelistGloves) == sizeof(CPassiveItem) && __is_trivially_copyable(DuelistGloves), "DuelistGloves must stay a CPassiveItem-sized trivially copyable wrapper");

class Dust : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Dust;
    using CNoTargetItem::CNoTargetItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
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
static_assert(sizeof(Dust) == sizeof(CNoTargetItem) && __is_trivially_copyable(Dust), "Dust must stay a CNoTargetItem-sized trivially copyable wrapper");

class Eagle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Eagle;
    using CPassiveItem::CPassiveItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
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
static_assert(sizeof(Eagle) == sizeof(CPassiveItem) && __is_trivially_copyable(Eagle), "Eagle must stay a CPassiveItem-sized trivially copyable wrapper");

class EchoSabre : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EchoSabre;
    using CPassiveItem::CPassiveItem;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EchoSabre) == sizeof(CPassiveItem) && __is_trivially_copyable(EchoSabre), "EchoSabre must stay a CPassiveItem-sized trivially copyable wrapper");

class Elixer : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Elixer;
    using CTargetedUnitItem::CTargetedUnitItem;
    Health HealthValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    [[deprecated("Use HealthValue()")]] Health Special_Health(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    Mana ManaValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::Mana, lvl); }
    [[deprecated("Use ManaValue()")]] Mana Special_Mana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::Mana, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Health, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Elixer) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Elixer), "Elixer must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ElvenTunic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ElvenTunic;
    using CPassiveItem::CPassiveItem;
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float Movment(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movment, lvl); }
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
static_assert(sizeof(ElvenTunic) == sizeof(CPassiveItem) && __is_trivially_copyable(ElvenTunic), "ElvenTunic must stay a CPassiveItem-sized trivially copyable wrapper");

class EnchantedMango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::EnchantedMango;
    using CNoTargetItem::CNoTargetItem;
    float ReplenishAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplenishAmount, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnchantedMango) == sizeof(CNoTargetItem) && __is_trivially_copyable(EnchantedMango), "EnchantedMango must stay a CNoTargetItem-sized trivially copyable wrapper");

class EnchantedQuiver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnchantedQuiver;
    using CPassiveItem::CPassiveItem;
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance ActiveBonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActiveBonusAttackRange, lvl); }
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
static_assert(sizeof(EnchantedQuiver) == sizeof(CPassiveItem) && __is_trivially_copyable(EnchantedQuiver), "EnchantedQuiver must stay a CPassiveItem-sized trivially copyable wrapper");

class EnergyBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnergyBooster;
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
static_assert(sizeof(EnergyBooster) == sizeof(CPassiveItem) && __is_trivially_copyable(EnergyBooster), "EnergyBooster must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementAlert : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementAlert;
    using CPassiveItem::CPassiveItem;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance BonusAttackRangeMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRangeMelee, lvl); }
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
static_assert(sizeof(EnhancementAlert) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementAlert), "EnhancementAlert must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementAudacious : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementAudacious;
    using CPassiveItem::CPassiveItem;
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    Damage MagicDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagicDamage, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamage, lvl); }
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
static_assert(sizeof(EnhancementAudacious) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementAudacious), "EnhancementAudacious must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementBoundless : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementBoundless;
    using CPassiveItem::CPassiveItem;
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance BonusCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusCastRange, lvl); }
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
static_assert(sizeof(EnhancementBoundless) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementBoundless), "EnhancementBoundless must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementBrawny : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementBrawny;
    using CPassiveItem::CPassiveItem;
    Health HealthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthBonus, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float Lifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBonus, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementBrawny) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementBrawny), "EnhancementBrawny must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementCrude : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementCrude;
    using CPassiveItem::CPassiveItem;
    float HealthRestoration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestoration, lvl); }
    float BatReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BatReduce, lvl); }
    float IntelligencePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntelligencePct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestoration, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementCrude) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementCrude), "EnhancementCrude must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementFeverish : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementFeverish;
    using CPassiveItem::CPassiveItem;
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    float MaxMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMana, lvl); }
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
static_assert(sizeof(EnhancementFeverish) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementFeverish), "EnhancementFeverish must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementFleetfooted : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementFleetfooted;
    using CPassiveItem::CPassiveItem;
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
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
static_assert(sizeof(EnhancementFleetfooted) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementFleetfooted), "EnhancementFleetfooted must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementGreedy : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementGreedy;
    using CPassiveItem::CPassiveItem;
    float BonusGpm(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGpm, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(EnhancementGreedy) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementGreedy), "EnhancementGreedy must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementKeenEyed : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementKeenEyed;
    using CPassiveItem::CPassiveItem;
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float ManaReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaReductionPct, lvl); }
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
static_assert(sizeof(EnhancementKeenEyed) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementKeenEyed), "EnhancementKeenEyed must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementMystical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementMystical;
    using CPassiveItem::CPassiveItem;
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float MagicRes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicRes, lvl); }
    float ManacostReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManacostReduction, lvl); }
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
static_assert(sizeof(EnhancementMystical) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementMystical), "EnhancementMystical must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementQuickened : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementQuickened;
    using CPassiveItem::CPassiveItem;
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float MaxMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMana, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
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
static_assert(sizeof(EnhancementQuickened) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementQuickened), "EnhancementQuickened must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementTimeless : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTimeless;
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
static_assert(sizeof(EnhancementTimeless) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementTimeless), "EnhancementTimeless must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementTitanic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTitanic;
    using CPassiveItem::CPassiveItem;
    Damage BaseAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseAttackDamage, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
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
static_assert(sizeof(EnhancementTitanic) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementTitanic), "EnhancementTitanic must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementVampiric : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementVampiric;
    using CPassiveItem::CPassiveItem;
    float AttackLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackLifesteal, lvl); }
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(EnhancementVampiric) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementVampiric), "EnhancementVampiric must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementVast : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementVast;
    using CPassiveItem::CPassiveItem;
    Distance AttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRange, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementVast) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementVast), "EnhancementVast must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementWise : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementWise;
    using CPassiveItem::CPassiveItem;
    float BonusXpm(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXpm, lvl); }
    float MaxManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxManaPct, lvl); }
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
static_assert(sizeof(EnhancementWise) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementWise), "EnhancementWise must stay a CPassiveItem-sized trivially copyable wrapper");

class EssenceDistiller : public CTargetedPointOrUnitItem {
public:
    static constexpr ItemId kId = ItemId::EssenceDistiller;
    using CTargetedPointOrUnitItem::CTargetedPointOrUnitItem;
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Distance SoulRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoulRadius, lvl); }
    float SoulInitialCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulInitialCharge, lvl); }
    float SoulAdditionalCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulAdditionalCharges, lvl); }
    Health SoulHealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::SoulHealAmount, lvl); }
    Damage SoulDamageAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SoulDamageAmount, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration GroundDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GroundDuration, lvl); }
    Distance LatchRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LatchRange, lvl); }
    float LatchVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LatchVision, lvl); }
    Duration LingerAfterLatchDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerAfterLatchDuration, lvl); }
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
static_assert(sizeof(EssenceDistiller) == sizeof(CTargetedPointOrUnitItem) && __is_trivially_copyable(EssenceDistiller), "EssenceDistiller must stay a CTargetedPointOrUnitItem-sized trivially copyable wrapper");

class EssenceRing : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::EssenceRing;
    using CNoTargetItem::CNoTargetItem;
    Health HealthGain(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthGain, lvl); }
    float BonusInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusInt, lvl); }
    float MpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MpRegen, lvl); }
    Duration HealthGainDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealthGainDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthGain, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealthGainDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EssenceRing) == sizeof(CNoTargetItem) && __is_trivially_copyable(EssenceRing), "EssenceRing must stay a CNoTargetItem-sized trivially copyable wrapper");

class EternalShroud : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EternalShroud;
    using CPassiveItem::CPassiveItem;
    float BonusSpellResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellResist, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float StackThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackThreshold, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float StackResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackResist, lvl); }
    float ManaRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRestorePct, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EternalShroud) == sizeof(CPassiveItem) && __is_trivially_copyable(EternalShroud), "EternalShroud must stay a CPassiveItem-sized trivially copyable wrapper");

class ExMachina : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ExMachina;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(ExMachina) == sizeof(CNoTargetItem) && __is_trivially_copyable(ExMachina), "ExMachina must stay a CNoTargetItem-sized trivially copyable wrapper");

class EyeOfTheVizier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EyeOfTheVizier;
    using CPassiveItem::CPassiveItem;
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float ManaReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaReductionPct, lvl); }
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
static_assert(sizeof(EyeOfTheVizier) == sizeof(CPassiveItem) && __is_trivially_copyable(EyeOfTheVizier), "EyeOfTheVizier must stay a CPassiveItem-sized trivially copyable wrapper");

class FadedBroach : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FadedBroach;
    using CPassiveItem::CPassiveItem;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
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
static_assert(sizeof(FadedBroach) == sizeof(CPassiveItem) && __is_trivially_copyable(FadedBroach), "FadedBroach must stay a CPassiveItem-sized trivially copyable wrapper");

class FaerieFire : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FaerieFire;
    using CNoTargetItem::CNoTargetItem;
    Health HpRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpRestore, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(FaerieFire) == sizeof(CNoTargetItem) && __is_trivially_copyable(FaerieFire), "FaerieFire must stay a CNoTargetItem-sized trivially copyable wrapper");

class FalconBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FalconBlade;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(FalconBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(FalconBlade), "FalconBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class FallenSky : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::FallenSky;
    using CTargetedPointItem::CTargetedPointItem;
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Damage ImpactDamageUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamageUnits, lvl); }
    Damage ImpactDamageBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamageBuildings, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BurnDpsBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDpsBuildings, lvl); }
    float BurnDpsUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDpsUnits, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration LandTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandTime, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    Duration BlinkDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageUnits, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FallenSky) == sizeof(CTargetedPointItem) && __is_trivially_copyable(FallenSky), "FallenSky must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Famango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Famango;
    using CNoTargetItem::CNoTargetItem;
    float ReplenishAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplenishAmount, lvl); }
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
static_assert(sizeof(Famango) == sizeof(CNoTargetItem) && __is_trivially_copyable(Famango), "Famango must stay a CNoTargetItem-sized trivially copyable wrapper");

class Flask : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Flask;
    using CTargetedUnitItem::CTargetedUnitItem;
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Damage BreakOnHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BreakOnHeroDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakOnHeroDamage, lvl); }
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
static_assert(sizeof(Flask) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Flask), "Flask must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class FlayersBota : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FlayersBota;
    using CNoTargetItem::CNoTargetItem;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    Distance DeathRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DeathRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DeathRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FlayersBota) == sizeof(CNoTargetItem) && __is_trivially_copyable(FlayersBota), "FlayersBota must stay a CNoTargetItem-sized trivially copyable wrapper");

class Flicker : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Flicker;
    using CNoTargetItem::CNoTargetItem;
    Distance MaxRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxRange, lvl); }
    Distance MinRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRange, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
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
static_assert(sizeof(Flicker) == sizeof(CNoTargetItem) && __is_trivially_copyable(Flicker), "Flicker must stay a CNoTargetItem-sized trivially copyable wrapper");

class FluffyHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FluffyHat;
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
static_assert(sizeof(FluffyHat) == sizeof(CPassiveItem) && __is_trivially_copyable(FluffyHat), "FluffyHat must stay a CPassiveItem-sized trivially copyable wrapper");

class FlyingCourier : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FlyingCourier;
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
static_assert(sizeof(FlyingCourier) == sizeof(CNoTargetItem) && __is_trivially_copyable(FlyingCourier), "FlyingCourier must stay a CNoTargetItem-sized trivially copyable wrapper");

class ForagersHealth : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ForagersHealth;
    using CTargetedUnitItem::CTargetedUnitItem;
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float HealthRegenPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenPct, lvl); }
    Damage BreakOnHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BreakOnHeroDamage, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakOnHeroDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ForagersHealth) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(ForagersHealth), "ForagersHealth must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ForagersMana : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ForagersMana;
    using CNoTargetItem::CNoTargetItem;
    float BonusInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusInt, lvl); }
    float ReplenishAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplenishAmount, lvl); }
    float ManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPct, lvl); }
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
static_assert(sizeof(ForagersMana) == sizeof(CNoTargetItem) && __is_trivially_copyable(ForagersMana), "ForagersMana must stay a CNoTargetItem-sized trivially copyable wrapper");

class ForagersStats : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ForagersStats;
    using CNoTargetItem::CNoTargetItem;
    float BonusStat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStat, lvl); }
    float BonusStatUni(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStatUni, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ForagersStats) == sizeof(CNoTargetItem) && __is_trivially_copyable(ForagersStats), "ForagersStats must stay a CNoTargetItem-sized trivially copyable wrapper");

class ForceBoots : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ForceBoots;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    Duration PushDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDuration, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ForceBoots) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(ForceBoots), "ForceBoots must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ForceField : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ForceField;
    using CNoTargetItem::CNoTargetItem;
    Distance BonusAoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoeRadius, lvl); }
    float BonusAoeArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAoeArmor, lvl); }
    float SelfArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfArmor, lvl); }
    float SelfMres(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMres, lvl); }
    Distance BonusAoeMres(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoeMres, lvl); }
    float ActiveReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveReflectionPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoeRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ForceField) == sizeof(CNoTargetItem) && __is_trivially_copyable(ForceField), "ForceField must stay a CNoTargetItem-sized trivially copyable wrapper");

class FortitudeRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FortitudeRing;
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
static_assert(sizeof(FortitudeRing) == sizeof(CPassiveItem) && __is_trivially_copyable(FortitudeRing), "FortitudeRing must stay a CPassiveItem-sized trivially copyable wrapper");

class FusionRune : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::FusionRune;
    using CTargetedUnitItem::CTargetedUnitItem;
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
static_assert(sizeof(FusionRune) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(FusionRune), "FusionRune must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class GaleGuard : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GaleGuard;
    using CNoTargetItem::CNoTargetItem;
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    float BarrierAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierAmount, lvl); }
    float BarrierPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierPct, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GaleGuard) == sizeof(CNoTargetItem) && __is_trivially_copyable(GaleGuard), "GaleGuard must stay a CNoTargetItem-sized trivially copyable wrapper");

class Gauntlets : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Gauntlets;
    using CPassiveItem::CPassiveItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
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
static_assert(sizeof(Gauntlets) == sizeof(CPassiveItem) && __is_trivially_copyable(Gauntlets), "Gauntlets must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
