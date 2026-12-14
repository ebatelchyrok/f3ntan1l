#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/async.hpp"

namespace dota::items {

class NetherShawl : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NetherShawl;
    using CPassiveItem::CPassiveItem;
    float BonusMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicResistance, lvl); }
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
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
static_assert(sizeof(NetherShawl) == sizeof(CPassiveItem) && __is_trivially_copyable(NetherShawl), "NetherShawl must stay a CPassiveItem-sized trivially copyable wrapper");

class NinjaGear : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::NinjaGear;
    using CNoTargetItem::CNoTargetItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float PassiveMovementBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveMovementBonus, lvl); }
    Distance VisibilityRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisibilityRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Distance SecondaryApplicationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondaryApplicationRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisibilityRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NinjaGear) == sizeof(CNoTargetItem) && __is_trivially_copyable(NinjaGear), "NinjaGear must stay a CNoTargetItem-sized trivially copyable wrapper");

class NullTalisman : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NullTalisman;
    using CPassiveItem::CPassiveItem;
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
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
static_assert(sizeof(NullTalisman) == sizeof(CPassiveItem) && __is_trivially_copyable(NullTalisman), "NullTalisman must stay a CPassiveItem-sized trivially copyable wrapper");

class Oakheart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Oakheart;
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
static_assert(sizeof(Oakheart) == sizeof(CPassiveItem) && __is_trivially_copyable(Oakheart), "Oakheart must stay a CPassiveItem-sized trivially copyable wrapper");

class OblivionStaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OblivionStaff;
    using CPassiveItem::CPassiveItem;
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(OblivionStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(OblivionStaff), "OblivionStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class OccultBracelet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OccultBracelet;
    using CPassiveItem::CPassiveItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float StackLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimit, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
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
static_assert(sizeof(OccultBracelet) == sizeof(CPassiveItem) && __is_trivially_copyable(OccultBracelet), "OccultBracelet must stay a CPassiveItem-sized trivially copyable wrapper");

class OceanHeart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OceanHeart;
    using CPassiveItem::CPassiveItem;
    float AllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllStats, lvl); }
    float WaterHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterHpRegen, lvl); }
    float WaterMpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterMpRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterHpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OceanHeart) == sizeof(CPassiveItem) && __is_trivially_copyable(OceanHeart), "OceanHeart must stay a CPassiveItem-sized trivially copyable wrapper");

class OctarineCore : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OctarineCore;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Duration BonusCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusCooldown, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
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
static_assert(sizeof(OctarineCore) == sizeof(CPassiveItem) && __is_trivially_copyable(OctarineCore), "OctarineCore must stay a CPassiveItem-sized trivially copyable wrapper");

class Ofrenda : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Ofrenda;
    using CTargetedUnitItem::CTargetedUnitItem;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(Ofrenda) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Ofrenda), "Ofrenda must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class OfrendaPledge : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::OfrendaPledge;
    using CTargetedPointItem::CTargetedPointItem;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OfrendaPledge) == sizeof(CTargetedPointItem) && __is_trivially_copyable(OfrendaPledge), "OfrendaPledge must stay a CTargetedPointItem-sized trivially copyable wrapper");

class OfrendaShovel : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::OfrendaShovel;
    using CTargetedPointItem::CTargetedPointItem;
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
static_assert(sizeof(OfrendaShovel) == sizeof(CTargetedPointItem) && __is_trivially_copyable(OfrendaShovel), "OfrendaShovel must stay a CTargetedPointItem-sized trivially copyable wrapper");

class OgreAxe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OgreAxe;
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
static_assert(sizeof(OgreAxe) == sizeof(CPassiveItem) && __is_trivially_copyable(OgreAxe), "OgreAxe must stay a CPassiveItem-sized trivially copyable wrapper");

class OgreSealTotem : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::OgreSealTotem;
    using CNoTargetItem::CNoTargetItem;
    float MaxBounces(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBounces, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    Distance LeapDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeapDistance, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float MovementTurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementTurnRate, lvl); }
    float LeapAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapAcceleration, lvl); }
    Damage FlopDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FlopDamage, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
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
static_assert(sizeof(OgreSealTotem) == sizeof(CNoTargetItem) && __is_trivially_copyable(OgreSealTotem), "OgreSealTotem must stay a CNoTargetItem-sized trivially copyable wrapper");

class OrbOfCorrosion : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfCorrosion;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float CorruptionArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CorruptionArmor, lvl); }
    float SlowMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMelee, lvl); }
    float SlowRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowRanged, lvl); }
    float HealReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduction, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduction, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMelee, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OrbOfCorrosion) == sizeof(CPassiveItem) && __is_trivially_copyable(OrbOfCorrosion), "OrbOfCorrosion must stay a CPassiveItem-sized trivially copyable wrapper");

class OrbOfDestruction : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfDestruction;
    using CPassiveItem::CPassiveItem;
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
    float SlowMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMelee, lvl); }
    Distance SlowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlowRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMelee, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OrbOfDestruction) == sizeof(CPassiveItem) && __is_trivially_copyable(OrbOfDestruction), "OrbOfDestruction must stay a CPassiveItem-sized trivially copyable wrapper");

class OrbOfFrost : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfFrost;
    using CPassiveItem::CPassiveItem;
    float SlowMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMelee, lvl); }
    float SlowRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowRanged, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HealReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduction, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduction, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMelee, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OrbOfFrost) == sizeof(CPassiveItem) && __is_trivially_copyable(OrbOfFrost), "OrbOfFrost must stay a CPassiveItem-sized trivially copyable wrapper");

class OrbOfVenom : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfVenom;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Duration PoisonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PoisonDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PoisonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OrbOfVenom) == sizeof(CPassiveItem) && __is_trivially_copyable(OrbOfVenom), "OrbOfVenom must stay a CPassiveItem-sized trivially copyable wrapper");

class OutworldStaff : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::OutworldStaff;
    using CNoTargetItem::CNoTargetItem;
    Duration InvulnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulnDuration, lvl); }
    float SelfDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfDmgPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulnDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OutworldStaff) == sizeof(CNoTargetItem) && __is_trivially_copyable(OutworldStaff), "OutworldStaff must stay a CNoTargetItem-sized trivially copyable wrapper");

class OverflowingElixir : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OverflowingElixir;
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
static_assert(sizeof(OverflowingElixir) == sizeof(CPassiveItem) && __is_trivially_copyable(OverflowingElixir), "OverflowingElixir must stay a CPassiveItem-sized trivially copyable wrapper");

class OverwhelmingBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::OverwhelmingBlink;
    using CTargetedPointItem::CTargetedPointItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBase, lvl); }
    float DamagePctInstant(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePctInstant, lvl); }
    Distance BlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    Duration BlinkDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }
    Distance BlinkRangeClamp(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float DamagePctOverTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePctOverTime, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBase, lvl); }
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
static_assert(sizeof(OverwhelmingBlink) == sizeof(CTargetedPointItem) && __is_trivially_copyable(OverwhelmingBlink), "OverwhelmingBlink must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Paintball : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Paintball;
    using CTargetedUnitItem::CTargetedUnitItem;
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float Dps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dps, lvl); }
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
static_assert(sizeof(Paintball) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Paintball), "Paintball must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class PaladinSword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PaladinSword;
    using CPassiveItem::CPassiveItem;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusLifesteal, lvl); }
    float BonusSpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellLifesteal, lvl); }
    float BonusAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAmp, lvl); }
    float CreepLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PaladinSword) == sizeof(CPassiveItem) && __is_trivially_copyable(PaladinSword), "PaladinSword must stay a CPassiveItem-sized trivially copyable wrapper");

class PanicButton : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PanicButton;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Health Heal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Heal, lvl); }
    float HealthThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThreshold, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Heal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PanicButton) == sizeof(CPassiveItem) && __is_trivially_copyable(PanicButton), "PanicButton must stay a CPassiveItem-sized trivially copyable wrapper");

class Pavise : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Pavise;
    using CTargetedUnitItem::CTargetedUnitItem;
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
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
static_assert(sizeof(Pavise) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Pavise), "Pavise must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class PentaEdgedSword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PentaEdgedSword;
    using CPassiveItem::CPassiveItem;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance MeleeAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MeleeAttackRange, lvl); }
    float MaimChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimChance, lvl); }
    float MaimSlowMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimSlowMovement, lvl); }
    float MaimSlowAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimSlowAttack, lvl); }
    Duration MaimDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaimDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaimDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimSlowMovement, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PentaEdgedSword) == sizeof(CPassiveItem) && __is_trivially_copyable(PentaEdgedSword), "PentaEdgedSword must stay a CPassiveItem-sized trivially copyable wrapper");

class Pers : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Pers;
    using CPassiveItem::CPassiveItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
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
static_assert(sizeof(Pers) == sizeof(CPassiveItem) && __is_trivially_copyable(Pers), "Pers must stay a CPassiveItem-sized trivially copyable wrapper");

class PhilosophersStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PhilosophersStone;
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
static_assert(sizeof(PhilosophersStone) == sizeof(CPassiveItem) && __is_trivially_copyable(PhilosophersStone), "PhilosophersStone must stay a CPassiveItem-sized trivially copyable wrapper");

class PhoenixAsh : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PhoenixAsh;
    using CPassiveItem::CPassiveItem;
    float HealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPct, lvl); }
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
static_assert(sizeof(PhoenixAsh) == sizeof(CPassiveItem) && __is_trivially_copyable(PhoenixAsh), "PhoenixAsh must stay a CPassiveItem-sized trivially copyable wrapper");

class Phylactery : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Phylactery;
    using CPassiveItem::CPassiveItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Damage BonusSpellDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusSpellDamage, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float KillBonusWindow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillBonusWindow, lvl); }
    float BonusPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPerKill, lvl); }
    float MaxKillBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxKillBonus, lvl); }
    float Haste(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Haste, lvl); }
    Duration HasteDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HasteDuration, lvl); }
    Health BonusHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHeal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Phylactery) == sizeof(CPassiveItem) && __is_trivially_copyable(Phylactery), "Phylactery must stay a CPassiveItem-sized trivially copyable wrapper");

class PirateHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PirateHat;
    using CPassiveItem::CPassiveItem;
    float GoldStealBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldStealBase, lvl); }
    float GoldStealKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldStealKill, lvl); }
    float GoldStealRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldStealRange, lvl); }
    float GoldLossReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldLossReduction, lvl); }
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
static_assert(sizeof(PirateHat) == sizeof(CPassiveItem) && __is_trivially_copyable(PirateHat), "PirateHat must stay a CPassiveItem-sized trivially copyable wrapper");

class Platemail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Platemail;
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
static_assert(sizeof(Platemail) == sizeof(CPassiveItem) && __is_trivially_copyable(Platemail), "Platemail must stay a CPassiveItem-sized trivially copyable wrapper");

class PocketRoshan : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::PocketRoshan;
    using CNoTargetItem::CNoTargetItem;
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
static_assert(sizeof(PocketRoshan) == sizeof(CNoTargetItem) && __is_trivially_copyable(PocketRoshan), "PocketRoshan must stay a CNoTargetItem-sized trivially copyable wrapper");

class PocketTower : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::PocketTower;
    using CTargetedPointItem::CTargetedPointItem;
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
static_assert(sizeof(PocketTower) == sizeof(CTargetedPointItem) && __is_trivially_copyable(PocketTower), "PocketTower must stay a CTargetedPointItem-sized trivially copyable wrapper");

class PogoStick : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::PogoStick;
    using CNoTargetItem::CNoTargetItem;
    Distance LeapDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeapDistance, lvl); }
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    float LeapAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapAcceleration, lvl); }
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
static_assert(sizeof(PogoStick) == sizeof(CNoTargetItem) && __is_trivially_copyable(PogoStick), "PogoStick must stay a CNoTargetItem-sized trivially copyable wrapper");

class PointBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PointBooster;
    using CPassiveItem::CPassiveItem;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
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
static_assert(sizeof(PointBooster) == sizeof(CPassiveItem) && __is_trivially_copyable(PointBooster), "PointBooster must stay a CPassiveItem-sized trivially copyable wrapper");

class PolliwogCharm : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::PolliwogCharm;
    using CTargetedUnitItem::CTargetedUnitItem;
    float RegenBoost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenBoost, lvl); }
    float WaterMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterMovespeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenBoost, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PolliwogCharm) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(PolliwogCharm), "PolliwogCharm must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class PoorMansShield : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PoorMansShield;
    using CPassiveItem::CPassiveItem;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float DamageBlockMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockMelee, lvl); }
    float DamageBlockRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockRanged, lvl); }
    float BlockChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockChance, lvl); }
    float BlockChanceHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockChanceHero, lvl); }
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
static_assert(sizeof(PoorMansShield) == sizeof(CPassiveItem) && __is_trivially_copyable(PoorMansShield), "PoorMansShield must stay a CPassiveItem-sized trivially copyable wrapper");

class PossessedMask : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PossessedMask;
    using CPassiveItem::CPassiveItem;
    float PrimaryAttribute(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PrimaryAttribute, lvl); }
    float Lifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PossessedMask) == sizeof(CPassiveItem) && __is_trivially_copyable(PossessedMask), "PossessedMask must stay a CPassiveItem-sized trivially copyable wrapper");

class PrincesKnife : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PrincesKnife;
    using CPassiveItem::CPassiveItem;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float ProjectileBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBonus, lvl); }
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
static_assert(sizeof(PrincesKnife) == sizeof(CPassiveItem) && __is_trivially_copyable(PrincesKnife), "PrincesKnife must stay a CPassiveItem-sized trivially copyable wrapper");

class PsychicHeadband : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::PsychicHeadband;
    using CTargetedUnitItem::CTargetedUnitItem;
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    float IntelligencePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntelligencePct, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Duration PushDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PsychicHeadband) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(PsychicHeadband), "PsychicHeadband must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class PupilsGift : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PupilsGift;
    using CPassiveItem::CPassiveItem;
    float SecondaryStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryStats, lvl); }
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
static_assert(sizeof(PupilsGift) == sizeof(CPassiveItem) && __is_trivially_copyable(PupilsGift), "PupilsGift must stay a CPassiveItem-sized trivially copyable wrapper");

class PyrrhicCloak : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::PyrrhicCloak;
    using CTargetedUnitItem::CTargetedUnitItem;
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float DamageTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTime, lvl); }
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
static_assert(sizeof(PyrrhicCloak) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(PyrrhicCloak), "PyrrhicCloak must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Quarterstaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Quarterstaff;
    using CPassiveItem::CPassiveItem;
    float BonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpeed, lvl); }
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
static_assert(sizeof(Quarterstaff) == sizeof(CPassiveItem) && __is_trivially_copyable(Quarterstaff), "Quarterstaff must stay a CPassiveItem-sized trivially copyable wrapper");

class QuellingBlade : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::QuellingBlade;
    using CTargetedUnitItem::CTargetedUnitItem;
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    Damage DamageBonusRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonusRanged, lvl); }
    float QuellingRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuellingRangeTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBonus, lvl); }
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
static_assert(sizeof(QuellingBlade) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(QuellingBlade), "QuellingBlade must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class QuickeningCharm : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::QuickeningCharm;
    using CPassiveItem::CPassiveItem;
    Duration BonusCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusCooldown, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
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
static_assert(sizeof(QuickeningCharm) == sizeof(CPassiveItem) && __is_trivially_copyable(QuickeningCharm), "QuickeningCharm must stay a CPassiveItem-sized trivially copyable wrapper");

class QuicksilverAmulet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::QuicksilverAmulet;
    using CPassiveItem::CPassiveItem;
    float BaseMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseMovement, lvl); }
    float BaseAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttack, lvl); }
    float BonusMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovement, lvl); }
    float BonusAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttack, lvl); }
    float AnimIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimIncrease, lvl); }
    float ProjectileIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileIncrease, lvl); }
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
static_assert(sizeof(QuicksilverAmulet) == sizeof(CPassiveItem) && __is_trivially_copyable(QuicksilverAmulet), "QuicksilverAmulet must stay a CPassiveItem-sized trivially copyable wrapper");

class Radiance : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Radiance;
    using CToggleItem::CToggleItem;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Damage AuraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AuraDamage, lvl); }
    Damage AuraDamageIllusions(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AuraDamageIllusions, lvl); }
    float UpgradeDayVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeDayVision, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float BlindPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlindPct, lvl); }
    float IllusionMultiplierPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionMultiplierPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(Radiance) == sizeof(CToggleItem) && __is_trivially_copyable(Radiance), "Radiance must stay a CToggleItem-sized trivially copyable wrapper");

class Rapier : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Rapier;
    using CToggleItem::CToggleItem;
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Damage BonusDamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageBase, lvl); }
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
static_assert(sizeof(Rapier) == sizeof(CToggleItem) && __is_trivially_copyable(Rapier), "Rapier must stay a CToggleItem-sized trivially copyable wrapper");

class Rattlecage : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Rattlecage;
    using CPassiveItem::CPassiveItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage ProjectileDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ProjectileDamage, lvl); }
    float TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetCount, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
};
static_assert(sizeof(Rattlecage) == sizeof(CPassiveItem) && __is_trivially_copyable(Rattlecage), "Rattlecage must stay a CPassiveItem-sized trivially copyable wrapper");

class Reaver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Reaver;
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
static_assert(sizeof(Reaver) == sizeof(CPassiveItem) && __is_trivially_copyable(Reaver), "Reaver must stay a CPassiveItem-sized trivially copyable wrapper");

class Refresher : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Refresher;
    using CNoTargetItem::CNoTargetItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    Duration CooldownDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownDuration, lvl); }
    float RefreshItems(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RefreshItems, lvl); }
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
static_assert(sizeof(Refresher) == sizeof(CNoTargetItem) && __is_trivially_copyable(Refresher), "Refresher must stay a CNoTargetItem-sized trivially copyable wrapper");

class RefresherShard : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::RefresherShard;
    using CNoTargetItem::CNoTargetItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float RefreshItems(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RefreshItems, lvl); }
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
static_assert(sizeof(RefresherShard) == sizeof(CNoTargetItem) && __is_trivially_copyable(RefresherShard), "RefresherShard must stay a CNoTargetItem-sized trivially copyable wrapper");

class Relic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Relic;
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
static_assert(sizeof(Relic) == sizeof(CPassiveItem) && __is_trivially_copyable(Relic), "Relic must stay a CPassiveItem-sized trivially copyable wrapper");

class RepairKit : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::RepairKit;
    using CTargetedUnitItem::CTargetedUnitItem;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercent, lvl); }
    float ArmorBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorBonus, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercent, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RepairKit) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(RepairKit), "RepairKit must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class RevenantsBrooch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RevenantsBrooch;
    using CPassiveItem::CPassiveItem;
    float CritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritChance, lvl); }
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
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
static_assert(sizeof(RevenantsBrooch) == sizeof(CPassiveItem) && __is_trivially_copyable(RevenantsBrooch), "RevenantsBrooch must stay a CPassiveItem-sized trivially copyable wrapper");

class RingOfAquila : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::RingOfAquila;
    using CToggleItem::CToggleItem;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float AuraManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraManaRegen, lvl); }
    float AuraBonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraBonusArmor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(RingOfAquila) == sizeof(CToggleItem) && __is_trivially_copyable(RingOfAquila), "RingOfAquila must stay a CToggleItem-sized trivially copyable wrapper");

class RingOfBasilius : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfBasilius;
    using CPassiveItem::CPassiveItem;
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float AuraManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraManaRegen, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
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
static_assert(sizeof(RingOfBasilius) == sizeof(CPassiveItem) && __is_trivially_copyable(RingOfBasilius), "RingOfBasilius must stay a CPassiveItem-sized trivially copyable wrapper");

class RingOfHealth : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfHealth;
    using CPassiveItem::CPassiveItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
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
static_assert(sizeof(RingOfHealth) == sizeof(CPassiveItem) && __is_trivially_copyable(RingOfHealth), "RingOfHealth must stay a CPassiveItem-sized trivially copyable wrapper");

class RingOfProtection : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfProtection;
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
static_assert(sizeof(RingOfProtection) == sizeof(CPassiveItem) && __is_trivially_copyable(RingOfProtection), "RingOfProtection must stay a CPassiveItem-sized trivially copyable wrapper");

class RingOfRegen : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfRegen;
    using CPassiveItem::CPassiveItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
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
static_assert(sizeof(RingOfRegen) == sizeof(CPassiveItem) && __is_trivially_copyable(RingOfRegen), "RingOfRegen must stay a CPassiveItem-sized trivially copyable wrapper");

class RingOfTarrasque : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfTarrasque;
    using CPassiveItem::CPassiveItem;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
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
static_assert(sizeof(RingOfTarrasque) == sizeof(CPassiveItem) && __is_trivially_copyable(RingOfTarrasque), "RingOfTarrasque must stay a CPassiveItem-sized trivially copyable wrapper");

class RippersLash : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RippersLash;
    using CTargetedPointItem::CTargetedPointItem;
    float ThornArea(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ThornArea, lvl); }
    Damage BonusDamageHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageHero, lvl); }
    Damage BonusDamageCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageCreep, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageHero, lvl); }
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
static_assert(sizeof(RippersLash) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RippersLash), "RippersLash must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter;
    using CTargetedPointItem::CTargetedPointItem;
    int32_t RiverPaintColor() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRiverPaintColor); } // m_iRiverPaintColor
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter), "RiverPainter must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter2 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter2;
    using CTargetedPointItem::CTargetedPointItem;
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter2) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter2), "RiverPainter2 must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter3 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter3;
    using CTargetedPointItem::CTargetedPointItem;
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter3) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter3), "RiverPainter3 must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter4 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter4;
    using CTargetedPointItem::CTargetedPointItem;
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter4) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter4), "RiverPainter4 must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter5 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter5;
    using CTargetedPointItem::CTargetedPointItem;
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter5) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter5), "RiverPainter5 must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter6 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter6;
    using CTargetedPointItem::CTargetedPointItem;
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter6) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter6), "RiverPainter6 must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RiverPainter7 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter7;
    using CTargetedPointItem::CTargetedPointItem;
    Duration PaintDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PaintDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiverPainter7) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RiverPainter7), "RiverPainter7 must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Robe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Robe;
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
static_assert(sizeof(Robe) == sizeof(CPassiveItem) && __is_trivially_copyable(Robe), "Robe must stay a CPassiveItem-sized trivially copyable wrapper");

class RoshansBanner : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RoshansBanner;
    using CTargetedPointItem::CTargetedPointItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Health HealthValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    [[deprecated("Use HealthValue()")]] Health Special_Health(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    float HealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthTooltip, lvl); }
    Health HpBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpBonus, lvl); }
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    Duration BuffLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BuffLingerDuration, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBonus, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Health, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RoshansBanner) == sizeof(CTargetedPointItem) && __is_trivially_copyable(RoshansBanner), "RoshansBanner must stay a CTargetedPointItem-sized trivially copyable wrapper");

class RoyalJelly : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::RoyalJelly;
    using CTargetedUnitItem::CTargetedUnitItem;
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    Duration RegenDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RegenDuration, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Duration UseCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UseCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RegenDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RoyalJelly) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(RoyalJelly), "RoyalJelly must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class RoyaleWithCheese : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::RoyaleWithCheese;
    using CNoTargetItem::CNoTargetItem;
    Health HealthRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore, lvl); }
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    float Shield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Shield, lvl); }
    float Regen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Regen, lvl); }
    float Idle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Idle, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Regen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RoyaleWithCheese) == sizeof(CNoTargetItem) && __is_trivially_copyable(RoyaleWithCheese), "RoyaleWithCheese must stay a CNoTargetItem-sized trivially copyable wrapper");

class SafetyBubble : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SafetyBubble;
    using CPassiveItem::CPassiveItem;
    bool Unequipped() const noexcept { return ReadField<bool>(schema::FieldId::m_bUnequipped); } // m_bUnequipped
    float Shield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Shield, lvl); }
    Duration RestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RestoreTime, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SafetyBubble) == sizeof(CPassiveItem) && __is_trivially_copyable(SafetyBubble), "SafetyBubble must stay a CPassiveItem-sized trivially copyable wrapper");

class SamplePicker : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SamplePicker;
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
static_assert(sizeof(SamplePicker) == sizeof(CPassiveItem) && __is_trivially_copyable(SamplePicker), "SamplePicker must stay a CPassiveItem-sized trivially copyable wrapper");

class SamuraiTabi : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SamuraiTabi;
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
static_assert(sizeof(SamuraiTabi) == sizeof(CPassiveItem) && __is_trivially_copyable(SamuraiTabi), "SamuraiTabi must stay a CPassiveItem-sized trivially copyable wrapper");

class Sange : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Sange;
    using CPassiveItem::CPassiveItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float SlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float HpRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Sange) == sizeof(CPassiveItem) && __is_trivially_copyable(Sange), "Sange must stay a CPassiveItem-sized trivially copyable wrapper");

class SangeAndYasha : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SangeAndYasha;
    using CPassiveItem::CPassiveItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float MovementSpeedPercentBonusMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPercentBonusMelee, lvl); }
    float MovementSpeedPercentBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPercentBonus, lvl); }
    float HpRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    float SlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SangeAndYasha) == sizeof(CPassiveItem) && __is_trivially_copyable(SangeAndYasha), "SangeAndYasha must stay a CPassiveItem-sized trivially copyable wrapper");

class Satanic : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Satanic;
    using CNoTargetItem::CNoTargetItem;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float LifestealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    float UnholyLifestealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyLifestealPercent, lvl); }
    float UnholyLifestealTotalTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyLifestealTotalTooltip, lvl); }
    Duration UnholyDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnholyDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnholyDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Satanic) == sizeof(CNoTargetItem) && __is_trivially_copyable(Satanic), "Satanic must stay a CNoTargetItem-sized trivially copyable wrapper");

class Satchel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Satchel;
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
static_assert(sizeof(Satchel) == sizeof(CPassiveItem) && __is_trivially_copyable(Satchel), "Satchel must stay a CPassiveItem-sized trivially copyable wrapper");

class SearingSignet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SearingSignet;
    using CPassiveItem::CPassiveItem;
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float BurnTickrate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnTickrate, lvl); }
    float CreepPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepPenalty, lvl); }
    Distance MaxRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SearingSignet) == sizeof(CPassiveItem) && __is_trivially_copyable(SearingSignet), "SearingSignet must stay a CPassiveItem-sized trivially copyable wrapper");

class SeedsOfSerenity : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SeedsOfSerenity;
    using CTargetedPointItem::CTargetedPointItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    float AuraHealthRegenPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegenPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(SeedsOfSerenity) == sizeof(CTargetedPointItem) && __is_trivially_copyable(SeedsOfSerenity), "SeedsOfSerenity must stay a CTargetedPointItem-sized trivially copyable wrapper");

class SeerStone : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SeerStone;
    using CTargetedPointItem::CTargetedPointItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float VisionBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionBonus, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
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
static_assert(sizeof(SeerStone) == sizeof(CTargetedPointItem) && __is_trivially_copyable(SeerStone), "SeerStone must stay a CTargetedPointItem-sized trivially copyable wrapper");

class SerratedShiv : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SerratedShiv;
    using CPassiveItem::CPassiveItem;
    float ProcChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcChance, lvl); }
    float HpDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDmg, lvl); }
    float HpDmgRosh(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDmgRosh, lvl); }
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
static_assert(sizeof(SerratedShiv) == sizeof(CPassiveItem) && __is_trivially_copyable(SerratedShiv), "SerratedShiv must stay a CPassiveItem-sized trivially copyable wrapper");

class ShadowAmulet : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ShadowAmulet;
    using CTargetedUnitItem::CTargetedUnitItem;
    float LastTimeCast() const noexcept { return ReadField<float>(schema::FieldId::m_flLastTimeCast); } // m_flLastTimeCast
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    float MovementSpeedReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedReduction, lvl); }
    Duration FadeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowAmulet) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(ShadowAmulet), "ShadowAmulet must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Shawl : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Shawl;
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
static_assert(sizeof(Shawl) == sizeof(CPassiveItem) && __is_trivially_copyable(Shawl), "Shawl must stay a CPassiveItem-sized trivially copyable wrapper");

class SistersShroud : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SistersShroud;
    using CPassiveItem::CPassiveItem;
    float HpThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpThreshold, lvl); }
    float EvasionMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EvasionMax, lvl); }
    float EvasionLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EvasionLoss, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SistersShroud) == sizeof(CPassiveItem) && __is_trivially_copyable(SistersShroud), "SistersShroud must stay a CPassiveItem-sized trivially copyable wrapper");

class Skadi : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Skadi;
    using CPassiveItem::CPassiveItem;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float ColdSlowMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ColdSlowMelee, lvl); }
    float ColdAttackSlowMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ColdAttackSlowMelee, lvl); }
    float ColdSlowRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ColdSlowRanged, lvl); }
    float ColdAttackSlowRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ColdAttackSlowRanged, lvl); }
    Duration ColdDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ColdDuration, lvl); }
    float RestorationReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorationReduction, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ColdDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ColdSlowMelee, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Skadi) == sizeof(CPassiveItem) && __is_trivially_copyable(Skadi), "Skadi must stay a CPassiveItem-sized trivially copyable wrapper");

class SlimeVial : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SlimeVial;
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
static_assert(sizeof(SlimeVial) == sizeof(CPassiveItem) && __is_trivially_copyable(SlimeVial), "SlimeVial must stay a CPassiveItem-sized trivially copyable wrapper");

class Slippers : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Slippers;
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
static_assert(sizeof(Slippers) == sizeof(CPassiveItem) && __is_trivially_copyable(Slippers), "Slippers must stay a CPassiveItem-sized trivially copyable wrapper");

class SmokeOfDeceit : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::SmokeOfDeceit;
    using CNoTargetItem::CNoTargetItem;
    Distance ApplicationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ApplicationRadius, lvl); }
    Distance VisibilityRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisibilityRadius, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration SecondCastCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondCastCooldown, lvl); }
    Distance SecondaryApplicationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondaryApplicationRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ApplicationRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SmokeOfDeceit) == sizeof(CNoTargetItem) && __is_trivially_copyable(SmokeOfDeceit), "SmokeOfDeceit must stay a CNoTargetItem-sized trivially copyable wrapper");

class SobiMask : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SobiMask;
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
static_assert(sizeof(SobiMask) == sizeof(CPassiveItem) && __is_trivially_copyable(SobiMask), "SobiMask must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
