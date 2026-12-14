#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/item_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

class Gem : public ItemOf<Gem, ItemId::Gem, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Gem;
    using Base = ItemOf<Gem, ItemId::Gem, Target::Point>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance ActiveRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActiveRadius, lvl); }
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
static_assert(sizeof(Gem) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Gem), "Gem must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Ghost : public ItemOf<Ghost, ItemId::Ghost, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Ghost;
    using Base = ItemOf<Ghost, ItemId::Ghost, Target::NoTarget>;
    using Base::Base;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ExtraSpellDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpellDamagePercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpellDamagePercent, lvl); }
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
static_assert(sizeof(Ghost) == sizeof(CNoTargetItem) && __is_trivially_copyable(Ghost), "Ghost must stay a CNoTargetItem-sized trivially copyable wrapper");

class GiantMaul : public ItemOf<GiantMaul, ItemId::GiantMaul, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GiantMaul;
    using Base = ItemOf<GiantMaul, ItemId::GiantMaul, Target::Passive>;
    using Base::Base;
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float CastSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSlow, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GiantMaul) == sizeof(CPassiveItem) && __is_trivially_copyable(GiantMaul), "GiantMaul must stay a CPassiveItem-sized trivially copyable wrapper");

class GiantsRing : public ItemOf<GiantsRing, ItemId::GiantsRing, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GiantsRing;
    using Base = ItemOf<GiantsRing, ItemId::GiantsRing, Target::Passive>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float PctStrDamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctStrDamagePerSecond, lvl); }
    Distance DamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctStrDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GiantsRing) == sizeof(CPassiveItem) && __is_trivially_copyable(GiantsRing), "GiantsRing must stay a CPassiveItem-sized trivially copyable wrapper");

class GladiatorHelm : public ItemOf<GladiatorHelm, ItemId::GladiatorHelm, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GladiatorHelm;
    using Base = ItemOf<GladiatorHelm, ItemId::GladiatorHelm, Target::Passive>;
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
static_assert(sizeof(GladiatorHelm) == sizeof(CPassiveItem) && __is_trivially_copyable(GladiatorHelm), "GladiatorHelm must stay a CPassiveItem-sized trivially copyable wrapper");

class Gloves : public ItemOf<Gloves, ItemId::Gloves, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Gloves;
    using Base = ItemOf<Gloves, ItemId::Gloves, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(Gloves) == sizeof(CPassiveItem) && __is_trivially_copyable(Gloves), "Gloves must stay a CPassiveItem-sized trivially copyable wrapper");

class GlovesOfTravel : public ItemOf<GlovesOfTravel, ItemId::GlovesOfTravel, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GlovesOfTravel;
    using Base = ItemOf<GlovesOfTravel, ItemId::GlovesOfTravel, Target::Passive>;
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
static_assert(sizeof(GlovesOfTravel) == sizeof(CPassiveItem) && __is_trivially_copyable(GlovesOfTravel), "GlovesOfTravel must stay a CPassiveItem-sized trivially copyable wrapper");

class GossamerCape : public ItemOf<GossamerCape, ItemId::GossamerCape, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GossamerCape;
    using Base = ItemOf<GossamerCape, ItemId::GossamerCape, Target::Passive>;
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
static_assert(sizeof(GossamerCape) == sizeof(CPassiveItem) && __is_trivially_copyable(GossamerCape), "GossamerCape must stay a CPassiveItem-sized trivially copyable wrapper");

class GrandmastersGlaive : public ItemOf<GrandmastersGlaive, ItemId::GrandmastersGlaive, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GrandmastersGlaive;
    using Base = ItemOf<GrandmastersGlaive, ItemId::GrandmastersGlaive, Target::Passive>;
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
static_assert(sizeof(GrandmastersGlaive) == sizeof(CPassiveItem) && __is_trivially_copyable(GrandmastersGlaive), "GrandmastersGlaive must stay a CPassiveItem-sized trivially copyable wrapper");

class GreatFamango : public ItemOf<GreatFamango, ItemId::GreatFamango, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::GreatFamango;
    using Base = ItemOf<GreatFamango, ItemId::GreatFamango, Target::NoTarget>;
    using Base::Base;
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
static_assert(sizeof(GreatFamango) == sizeof(CNoTargetItem) && __is_trivially_copyable(GreatFamango), "GreatFamango must stay a CNoTargetItem-sized trivially copyable wrapper");

class GreaterCrit : public ItemOf<GreaterCrit, ItemId::GreaterCrit, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GreaterCrit;
    using Base = ItemOf<GreaterCrit, ItemId::GreaterCrit, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float CritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritChance, lvl); }
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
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
static_assert(sizeof(GreaterCrit) == sizeof(CPassiveItem) && __is_trivially_copyable(GreaterCrit), "GreaterCrit must stay a CPassiveItem-sized trivially copyable wrapper");

class GreaterFaerieFire : public ItemOf<GreaterFaerieFire, ItemId::GreaterFaerieFire, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::GreaterFaerieFire;
    using Base = ItemOf<GreaterFaerieFire, ItemId::GreaterFaerieFire, Target::NoTarget>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Health HpRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpRestore, lvl); }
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
static_assert(sizeof(GreaterFaerieFire) == sizeof(CNoTargetItem) && __is_trivially_copyable(GreaterFaerieFire), "GreaterFaerieFire must stay a CNoTargetItem-sized trivially copyable wrapper");

class GreaterFamango : public ItemOf<GreaterFamango, ItemId::GreaterFamango, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::GreaterFamango;
    using Base = ItemOf<GreaterFamango, ItemId::GreaterFamango, Target::NoTarget>;
    using Base::Base;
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
static_assert(sizeof(GreaterFamango) == sizeof(CNoTargetItem) && __is_trivially_copyable(GreaterFamango), "GreaterFamango must stay a CNoTargetItem-sized trivially copyable wrapper");

class GreaterMango : public ItemOf<GreaterMango, ItemId::GreaterMango, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::GreaterMango;
    using Base = ItemOf<GreaterMango, ItemId::GreaterMango, Target::NoTarget>;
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
static_assert(sizeof(GreaterMango) == sizeof(CNoTargetItem) && __is_trivially_copyable(GreaterMango), "GreaterMango must stay a CNoTargetItem-sized trivially copyable wrapper");

class Grisgris : public ItemOf<Grisgris, ItemId::Grisgris, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Grisgris;
    using Base = ItemOf<Grisgris, ItemId::Grisgris, Target::Passive>;
    using Base::Base;
    float DeathGoldLostReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DeathGoldLostReductionPct, lvl); }
    Duration GoldTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GoldTickInterval, lvl); }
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
static_assert(sizeof(Grisgris) == sizeof(CPassiveItem) && __is_trivially_copyable(Grisgris), "Grisgris must stay a CPassiveItem-sized trivially copyable wrapper");

class GroveBow : public ItemOf<GroveBow, ItemId::GroveBow, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GroveBow;
    using Base = ItemOf<GroveBow, ItemId::GroveBow, Target::Passive>;
    using Base::Base;
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float AttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed, lvl); }
    float MagicResistanceReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistanceReduction, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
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
static_assert(sizeof(GroveBow) == sizeof(CPassiveItem) && __is_trivially_copyable(GroveBow), "GroveBow must stay a CPassiveItem-sized trivially copyable wrapper");

class Gungir : public ItemOf<Gungir, ItemId::Gungir, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Gungir;
    using Base = ItemOf<Gungir, ItemId::Gungir, Target::Point>;
    using Base::Base;
    Distance ChainRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainRadius, lvl); }
    Health BonusHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHp, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Distance BonusAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoe, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float RadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RadiusTooltip, lvl); }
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
static_assert(sizeof(Gungir) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Gungir), "Gungir must stay a CTargetedPointItem-sized trivially copyable wrapper");

class GunpowderGauntlets : public ItemOf<GunpowderGauntlets, ItemId::GunpowderGauntlets, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GunpowderGauntlets;
    using Base = ItemOf<GunpowderGauntlets, ItemId::GunpowderGauntlets, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    float SplashPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplashPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GunpowderGauntlets) == sizeof(CPassiveItem) && __is_trivially_copyable(GunpowderGauntlets), "GunpowderGauntlets must stay a CPassiveItem-sized trivially copyable wrapper");

class HandOfMidas : public ItemOf<HandOfMidas, ItemId::HandOfMidas, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::HandOfMidas;
    using Base = ItemOf<HandOfMidas, ItemId::HandOfMidas, Target::Unit>;
    using Base::Base;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGold, lvl); }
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
static_assert(sizeof(HandOfMidas) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HandOfMidas), "HandOfMidas must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Harpoon : public ItemOf<Harpoon, ItemId::Harpoon, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Harpoon;
    using Base = ItemOf<Harpoon, ItemId::Harpoon, Target::Unit>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    Distance BaseAttackRangeMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAttackRangeMelee, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Duration PassiveCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassiveCooldown, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    float PullDistancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullDistancePct, lvl); }
    Distance MinDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDistance, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    Distance CastRangeEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeEnemy, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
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
static_assert(sizeof(Harpoon) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Harpoon), "Harpoon must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HavocHammer : public ItemOf<HavocHammer, ItemId::HavocHammer, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::HavocHammer;
    using Base = ItemOf<HavocHammer, ItemId::HavocHammer, Target::NoTarget>;
    using Base::Base;
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Damage NukeBaseDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::NukeBaseDmg, lvl); }
    float NukeStrDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NukeStrDmg, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float Angle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Angle, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance PullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HavocHammer) == sizeof(CNoTargetItem) && __is_trivially_copyable(HavocHammer), "HavocHammer must stay a CNoTargetItem-sized trivially copyable wrapper");

class Headdress : public ItemOf<Headdress, ItemId::Headdress, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Headdress;
    using Base = ItemOf<Headdress, ItemId::Headdress, Target::Passive>;
    using Base::Base;
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Headdress) == sizeof(CPassiveItem) && __is_trivially_copyable(Headdress), "Headdress must stay a CPassiveItem-sized trivially copyable wrapper");

class Heart : public ItemOf<Heart, ItemId::Heart, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Heart;
    using Base = ItemOf<Heart, ItemId::Heart, Target::Passive>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float MissingHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissingHealthRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissingHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Heart) == sizeof(CPassiveItem) && __is_trivially_copyable(Heart), "Heart must stay a CPassiveItem-sized trivially copyable wrapper");

class HeavensHalberd : public ItemOf<HeavensHalberd, ItemId::HeavensHalberd, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::HeavensHalberd;
    using Base = ItemOf<HeavensHalberd, ItemId::HeavensHalberd, Target::Unit>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance DisarmRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DisarmRange, lvl); }
    float DisarmMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DisarmMelee, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HeavensHalberd) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HeavensHalberd), "HeavensHalberd must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HeavyBlade : public ItemOf<HeavyBlade, ItemId::HeavyBlade, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::HeavyBlade;
    using Base = ItemOf<HeavyBlade, ItemId::HeavyBlade, Target::Point>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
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
static_assert(sizeof(HeavyBlade) == sizeof(CTargetedPointItem) && __is_trivially_copyable(HeavyBlade), "HeavyBlade must stay a CTargetedPointItem-sized trivially copyable wrapper");

class HelmOfIronWill : public ItemOf<HelmOfIronWill, ItemId::HelmOfIronWill, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HelmOfIronWill;
    using Base = ItemOf<HelmOfIronWill, ItemId::HelmOfIronWill, Target::Passive>;
    using Base::Base;
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HelmOfIronWill) == sizeof(CPassiveItem) && __is_trivially_copyable(HelmOfIronWill), "HelmOfIronWill must stay a CPassiveItem-sized trivially copyable wrapper");

class HelmOfTheDominator : public ItemOf<HelmOfTheDominator, ItemId::HelmOfTheDominator, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheDominator;
    using Base = ItemOf<HelmOfTheDominator, ItemId::HelmOfTheDominator, Target::Unit>;
    using Base::Base;
    float BonusStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStats, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    float HealthMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthMin, lvl); }
    float SpeedBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBase, lvl); }
    float BountyGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyGold, lvl); }
    Damage CreepBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CreepBonusDamage, lvl); }
    float CreepBonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusHpRegen, lvl); }
    float CreepBonusMpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusMpRegen, lvl); }
    float CreepBonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusArmor, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float CountLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CountLimit, lvl); }
    float CreepAbilityLevelIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepAbilityLevelIncrease, lvl); }
    Duration CreepDamageTakenCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CreepDamageTakenCooldown, lvl); }
    float BountyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthMin, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HelmOfTheDominator) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HelmOfTheDominator), "HelmOfTheDominator must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HelmOfTheDominator2 : public ItemOf<HelmOfTheDominator2, ItemId::HelmOfTheDominator2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheDominator2;
    using Base = ItemOf<HelmOfTheDominator2, ItemId::HelmOfTheDominator2, Target::Passive>;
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
static_assert(sizeof(HelmOfTheDominator2) == sizeof(CPassiveItem) && __is_trivially_copyable(HelmOfTheDominator2), "HelmOfTheDominator2 must stay a CPassiveItem-sized trivially copyable wrapper");

class HelmOfTheOverlord : public ItemOf<HelmOfTheOverlord, ItemId::HelmOfTheOverlord, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheOverlord;
    using Base = ItemOf<HelmOfTheOverlord, ItemId::HelmOfTheOverlord, Target::Unit>;
    using Base::Base;
    float BonusStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStats, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    float HealthMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthMin, lvl); }
    float SpeedBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBase, lvl); }
    float BountyGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyGold, lvl); }
    Damage CreepBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CreepBonusDamage, lvl); }
    float CreepBonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusHpRegen, lvl); }
    float CreepBonusMpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusMpRegen, lvl); }
    float CreepBonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusArmor, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float CountLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CountLimit, lvl); }
    float CreepAbilityLevelIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepAbilityLevelIncrease, lvl); }
    bool IsOverlord(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsOverlord, lvl); }
    Duration CreepDamageTakenCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CreepDamageTakenCooldown, lvl); }
    float BountyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthMin, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HelmOfTheOverlord) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HelmOfTheOverlord), "HelmOfTheOverlord must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HelmOfTheUndying : public ItemOf<HelmOfTheUndying, ItemId::HelmOfTheUndying, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheUndying;
    using Base = ItemOf<HelmOfTheUndying, ItemId::HelmOfTheUndying, Target::Passive>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration BonusKillDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusKillDuration, lvl); }
    Distance KillRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KillRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KillRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HelmOfTheUndying) == sizeof(CPassiveItem) && __is_trivially_copyable(HelmOfTheUndying), "HelmOfTheUndying must stay a CPassiveItem-sized trivially copyable wrapper");

class HermesSandals : public ItemOf<HermesSandals, ItemId::HermesSandals, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HermesSandals;
    using Base = ItemOf<HermesSandals, ItemId::HermesSandals, Target::Passive>;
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
static_assert(sizeof(HermesSandals) == sizeof(CPassiveItem) && __is_trivially_copyable(HermesSandals), "HermesSandals must stay a CPassiveItem-sized trivially copyable wrapper");

class HolyLocket : public ItemOf<HolyLocket, ItemId::HolyLocket, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::HolyLocket;
    using Base = ItemOf<HolyLocket, ItemId::HolyLocket, Target::Unit>;
    using Base::Base;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Health HealIncreasePassive(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealIncreasePassive, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Distance ChargeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChargeRadius, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float HealthRestorePerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestorePerCharge, lvl); }
    float ManaRestorePerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRestorePerCharge, lvl); }
    float IncomingHealIncreaseActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingHealIncreaseActive, lvl); }
    Duration ActiveBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveBuffDuration, lvl); }
    float ChargeGainTimer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargeGainTimer, lvl); }
    Duration UseCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UseCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChargeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveBuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HolyLocket) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HolyLocket), "HolyLocket must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HoodOfDefiance : public ItemOf<HoodOfDefiance, ItemId::HoodOfDefiance, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::HoodOfDefiance;
    using Base = ItemOf<HoodOfDefiance, ItemId::HoodOfDefiance, Target::NoTarget>;
    using Base::Base;
    float BonusSpellResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellResist, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float TooltipResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipResist, lvl); }
    float BarrierBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierBlock, lvl); }
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodOfDefiance) == sizeof(CNoTargetItem) && __is_trivially_copyable(HoodOfDefiance), "HoodOfDefiance must stay a CNoTargetItem-sized trivially copyable wrapper");

class Horizon : public ItemOf<Horizon, ItemId::Horizon, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Horizon;
    using Base = ItemOf<Horizon, ItemId::Horizon, Target::Unit>;
    using Base::Base;
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Horizon) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Horizon), "Horizon must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HorizonsEquilibrium : public ItemOf<HorizonsEquilibrium, ItemId::HorizonsEquilibrium, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HorizonsEquilibrium;
    using Base = ItemOf<HorizonsEquilibrium, ItemId::HorizonsEquilibrium, Target::Passive>;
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
static_assert(sizeof(HorizonsEquilibrium) == sizeof(CPassiveItem) && __is_trivially_copyable(HorizonsEquilibrium), "HorizonsEquilibrium must stay a CPassiveItem-sized trivially copyable wrapper");

class HydrasBreath : public ItemOf<HydrasBreath, ItemId::HydrasBreath, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HydrasBreath;
    using Base = ItemOf<HydrasBreath, ItemId::HydrasBreath, Target::Passive>;
    using Base::Base;
    float Strength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Strength, lvl); }
    float Agility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Agility, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BaseCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseCount, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    Distance SecondaryTargetRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondaryTargetRangeBonus, lvl); }
    float SecondaryTargetAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryTargetAngle, lvl); }
    float ProcChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcChance, lvl); }
    float ProcDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcDmgPct, lvl); }
    float ProcDmgPctPrimaryTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcDmgPctPrimaryTooltip, lvl); }
    Damage BaseProcDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseProcDmg, lvl); }
    Distance BaseAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAttackRange, lvl); }
    Duration PoisonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PoisonDuration, lvl); }
    Damage PoisonBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PoisonBaseDamage, lvl); }
    float PoisonDamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PoisonDamagePerSecond, lvl); }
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
static_assert(sizeof(HydrasBreath) == sizeof(CPassiveItem) && __is_trivially_copyable(HydrasBreath), "HydrasBreath must stay a CPassiveItem-sized trivially copyable wrapper");

class Hyperstone : public ItemOf<Hyperstone, ItemId::Hyperstone, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Hyperstone;
    using Base = ItemOf<Hyperstone, ItemId::Hyperstone, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(Hyperstone) == sizeof(CPassiveItem) && __is_trivially_copyable(Hyperstone), "Hyperstone must stay a CPassiveItem-sized trivially copyable wrapper");

class IcarusWings : public ItemOf<IcarusWings, ItemId::IcarusWings, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::IcarusWings;
    using Base = ItemOf<IcarusWings, ItemId::IcarusWings, Target::Passive>;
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
static_assert(sizeof(IcarusWings) == sizeof(CPassiveItem) && __is_trivially_copyable(IcarusWings), "IcarusWings must stay a CPassiveItem-sized trivially copyable wrapper");

class IdolOfScreeauk : public ItemOf<IdolOfScreeauk, ItemId::IdolOfScreeauk, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::IdolOfScreeauk;
    using Base = ItemOf<IdolOfScreeauk, ItemId::IdolOfScreeauk, Target::NoTarget>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(IdolOfScreeauk) == sizeof(CNoTargetItem) && __is_trivially_copyable(IdolOfScreeauk), "IdolOfScreeauk must stay a CNoTargetItem-sized trivially copyable wrapper");

class IllusionstsCape : public ItemOf<IllusionstsCape, ItemId::IllusionstsCape, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::IllusionstsCape;
    using Base = ItemOf<IllusionstsCape, ItemId::IllusionstsCape, Target::NoTarget>;
    using Base::Base;
    Damage AttackDamageAura(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamageAura, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float OutgoingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamageTooltip, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    float TooltipIncomingDamageTotalPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipIncomingDamageTotalPct, lvl); }
    float BonusAgi(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgi, lvl); }
    float BonusStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStr, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamageAura, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(IllusionstsCape) == sizeof(CNoTargetItem) && __is_trivially_copyable(IllusionstsCape), "IllusionstsCape must stay a CNoTargetItem-sized trivially copyable wrapper");

class ImpClaw : public ItemOf<ImpClaw, ItemId::ImpClaw, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ImpClaw;
    using Base = ItemOf<ImpClaw, ItemId::ImpClaw, Target::Passive>;
    using Base::Base;
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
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
static_assert(sizeof(ImpClaw) == sizeof(CPassiveItem) && __is_trivially_copyable(ImpClaw), "ImpClaw must stay a CPassiveItem-sized trivially copyable wrapper");

class InfusedRaindrop : public ItemOf<InfusedRaindrop, ItemId::InfusedRaindrop, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::InfusedRaindrop;
    using Base = ItemOf<InfusedRaindrop, ItemId::InfusedRaindrop, Target::Passive>;
    using Base::Base;
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float MagicDamageBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamageBlock, lvl); }
    Damage MinDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinDamage, lvl); }
    float InitialCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialCharges, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamageBlock, lvl); }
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
static_assert(sizeof(InfusedRaindrop) == sizeof(CPassiveItem) && __is_trivially_copyable(InfusedRaindrop), "InfusedRaindrop must stay a CPassiveItem-sized trivially copyable wrapper");

class InvisSword : public ItemOf<InvisSword, ItemId::InvisSword, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::InvisSword;
    using Base = ItemOf<InvisSword, ItemId::InvisSword, Target::NoTarget>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration WindwalkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WindwalkDuration, lvl); }
    float WindwalkMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WindwalkMovementSpeed, lvl); }
    Duration WindwalkFadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WindwalkFadeTime, lvl); }
    Damage WindwalkBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WindwalkBonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WindwalkDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvisSword) == sizeof(CNoTargetItem) && __is_trivially_copyable(InvisSword), "InvisSword must stay a CNoTargetItem-sized trivially copyable wrapper");

class IronTalon : public ItemOf<IronTalon, ItemId::IronTalon, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::IronTalon;
    using Base = ItemOf<IronTalon, ItemId::IronTalon, Target::Unit>;
    using Base::Base;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float QuellingRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuellingRangeTooltip, lvl); }
    Distance CastRangeWard(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeWard, lvl); }
    float CreepDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamagePct, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Duration AlternativeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AlternativeCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(IronTalon) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(IronTalon), "IronTalon must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class IronwoodTree : public ItemOf<IronwoodTree, ItemId::IronwoodTree, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::IronwoodTree;
    using Base = ItemOf<IronwoodTree, ItemId::IronwoodTree, Target::Point>;
    using Base::Base;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Duration TreeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(IronwoodTree) == sizeof(CTargetedPointItem) && __is_trivially_copyable(IronwoodTree), "IronwoodTree must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Javelin : public ItemOf<Javelin, ItemId::Javelin, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Javelin;
    using Base = ItemOf<Javelin, ItemId::Javelin, Target::Passive>;
    using Base::Base;
    float BonusChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChance, lvl); }
    float BonusChanceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChanceDamage, lvl); }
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
static_assert(sizeof(Javelin) == sizeof(CPassiveItem) && __is_trivially_copyable(Javelin), "Javelin must stay a CPassiveItem-sized trivially copyable wrapper");

class JidiPollenBag : public ItemOf<JidiPollenBag, ItemId::JidiPollenBag, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::JidiPollenBag;
    using Base = ItemOf<JidiPollenBag, ItemId::JidiPollenBag, Target::NoTarget>;
    using Base::Base;
    float HealthRegenLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenLoss, lvl); }
    float HpDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDamage, lvl); }
    Distance DebuffRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffRadius, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenLoss, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JidiPollenBag) == sizeof(CNoTargetItem) && __is_trivially_copyable(JidiPollenBag), "JidiPollenBag must stay a CNoTargetItem-sized trivially copyable wrapper");

class Kaya : public ItemOf<Kaya, ItemId::Kaya, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Kaya;
    using Base = ItemOf<Kaya, ItemId::Kaya, Target::Passive>;
    using Base::Base;
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float ManaRegenMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenMultiplier, lvl); }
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
static_assert(sizeof(Kaya) == sizeof(CPassiveItem) && __is_trivially_copyable(Kaya), "Kaya must stay a CPassiveItem-sized trivially copyable wrapper");

class KayaAndSange : public ItemOf<KayaAndSange, ItemId::KayaAndSange, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::KayaAndSange;
    using Base = ItemOf<KayaAndSange, ItemId::KayaAndSange, Target::Passive>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float ManaRegenMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenMultiplier, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float HpRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    float ManacostReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManacostReduction, lvl); }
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
static_assert(sizeof(KayaAndSange) == sizeof(CPassiveItem) && __is_trivially_copyable(KayaAndSange), "KayaAndSange must stay a CPassiveItem-sized trivially copyable wrapper");

class KeenOptic : public ItemOf<KeenOptic, ItemId::KeenOptic, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::KeenOptic;
    using Base = ItemOf<KeenOptic, ItemId::KeenOptic, Target::Passive>;
    using Base::Base;
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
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
static_assert(sizeof(KeenOptic) == sizeof(CPassiveItem) && __is_trivially_copyable(KeenOptic), "KeenOptic must stay a CPassiveItem-sized trivially copyable wrapper");

class KoboldCup : public ItemOf<KoboldCup, ItemId::KoboldCup, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::KoboldCup;
    using Base = ItemOf<KoboldCup, ItemId::KoboldCup, Target::NoTarget>;
    using Base::Base;
    float MovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedPct, lvl); }
    Distance BuffRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BuffRadius, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BuffRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KoboldCup) == sizeof(CNoTargetItem) && __is_trivially_copyable(KoboldCup), "KoboldCup must stay a CNoTargetItem-sized trivially copyable wrapper");

class LanceOfPursuit : public ItemOf<LanceOfPursuit, ItemId::LanceOfPursuit, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::LanceOfPursuit;
    using Base = ItemOf<LanceOfPursuit, ItemId::LanceOfPursuit, Target::Passive>;
    using Base::Base;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Damage BackstabDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BackstabDamage, lvl); }
    float BackstabAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BackstabAngle, lvl); }
    float SlowPctMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPctMelee, lvl); }
    float SlowPctRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPctRanged, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BackstabDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPctMelee, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LanceOfPursuit) == sizeof(CPassiveItem) && __is_trivially_copyable(LanceOfPursuit), "LanceOfPursuit must stay a CPassiveItem-sized trivially copyable wrapper");

class LesserCrit : public ItemOf<LesserCrit, ItemId::LesserCrit, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::LesserCrit;
    using Base = ItemOf<LesserCrit, ItemId::LesserCrit, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float CritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritChance, lvl); }
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
    float TooltipCritDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipCritDamage, lvl); }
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
static_assert(sizeof(LesserCrit) == sizeof(CPassiveItem) && __is_trivially_copyable(LesserCrit), "LesserCrit must stay a CPassiveItem-sized trivially copyable wrapper");

class Lifesteal : public ItemOf<Lifesteal, ItemId::Lifesteal, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Lifesteal;
    using Base = ItemOf<Lifesteal, ItemId::Lifesteal, Target::Passive>;
    using Base::Base;
    float LifestealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Lifesteal) == sizeof(CPassiveItem) && __is_trivially_copyable(Lifesteal), "Lifesteal must stay a CPassiveItem-sized trivially copyable wrapper");

class LightCollector : public ItemOf<LightCollector, ItemId::LightCollector, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::LightCollector;
    using Base = ItemOf<LightCollector, ItemId::LightCollector, Target::NoTarget>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float Penalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Penalty, lvl); }
    float MovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedPct, lvl); }
    Distance TreeDestructionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeDestructionRadius, lvl); }
    float MissRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissRate, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LightCollector) == sizeof(CNoTargetItem) && __is_trivially_copyable(LightCollector), "LightCollector must stay a CNoTargetItem-sized trivially copyable wrapper");

class LightRobes : public ItemOf<LightRobes, ItemId::LightRobes, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::LightRobes;
    using Base = ItemOf<LightRobes, ItemId::LightRobes, Target::Passive>;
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
static_assert(sizeof(LightRobes) == sizeof(CPassiveItem) && __is_trivially_copyable(LightRobes), "LightRobes must stay a CPassiveItem-sized trivially copyable wrapper");

class LunarCrest : public ItemOf<LunarCrest, ItemId::LunarCrest, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::LunarCrest;
    using Base = ItemOf<LunarCrest, ItemId::LunarCrest, Target::Passive>;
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
static_assert(sizeof(LunarCrest) == sizeof(CPassiveItem) && __is_trivially_copyable(LunarCrest), "LunarCrest must stay a CPassiveItem-sized trivially copyable wrapper");

class Maelstrom : public ItemOf<Maelstrom, ItemId::Maelstrom, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Maelstrom;
    using Base = ItemOf<Maelstrom, ItemId::Maelstrom, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float ChainChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChainChance, lvl); }
    Damage ChainDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ChainDamage, lvl); }
    float ChainStrikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChainStrikes, lvl); }
    Distance ChainRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainRadius, lvl); }
    Duration ChainDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChainDelay, lvl); }
    Duration ChainCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChainCooldown, lvl); }
    float IllusionMultiplierPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionMultiplierPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Maelstrom) == sizeof(CPassiveItem) && __is_trivially_copyable(Maelstrom), "Maelstrom must stay a CPassiveItem-sized trivially copyable wrapper");

class MageSlayer : public ItemOf<MageSlayer, ItemId::MageSlayer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MageSlayer;
    using Base = ItemOf<MageSlayer, ItemId::MageSlayer, Target::Passive>;
    using Base::Base;
    float BonusMagicalArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicalArmor, lvl); }
    float SpellAmpDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDebuff, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Dps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dps, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MageSlayer) == sizeof(CPassiveItem) && __is_trivially_copyable(MageSlayer), "MageSlayer must stay a CPassiveItem-sized trivially copyable wrapper");

class MagnifyingMonocle : public ItemOf<MagnifyingMonocle, ItemId::MagnifyingMonocle, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MagnifyingMonocle;
    using Base = ItemOf<MagnifyingMonocle, ItemId::MagnifyingMonocle, Target::Passive>;
    using Base::Base;
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance BonusCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusCastRange, lvl); }
    Damage DamageDisable(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageDisable, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageDisable, lvl); }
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
static_assert(sizeof(MagnifyingMonocle) == sizeof(CPassiveItem) && __is_trivially_copyable(MagnifyingMonocle), "MagnifyingMonocle must stay a CPassiveItem-sized trivially copyable wrapper");

class ManaDraught : public ItemOf<ManaDraught, ItemId::ManaDraught, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::ManaDraught;
    using Base = ItemOf<ManaDraught, ItemId::ManaDraught, Target::NoTarget>;
    using Base::Base;
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    float ManaRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRestorePct, lvl); }
    Duration HealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    float WaterAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaterAcceleration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ManaDraught) == sizeof(CNoTargetItem) && __is_trivially_copyable(ManaDraught), "ManaDraught must stay a CNoTargetItem-sized trivially copyable wrapper");

class ManaclesOfPower : public ItemOf<ManaclesOfPower, ItemId::ManaclesOfPower, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ManaclesOfPower;
    using Base = ItemOf<ManaclesOfPower, ItemId::ManaclesOfPower, Target::Passive>;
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
static_assert(sizeof(ManaclesOfPower) == sizeof(CPassiveItem) && __is_trivially_copyable(ManaclesOfPower), "ManaclesOfPower must stay a CPassiveItem-sized trivially copyable wrapper");

class MangoTree : public ItemOf<MangoTree, ItemId::MangoTree, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::MangoTree;
    using Base = ItemOf<MangoTree, ItemId::MangoTree, Target::Point>;
    using Base::Base;
    float Seconds(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Seconds, lvl); }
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
static_assert(sizeof(MangoTree) == sizeof(CTargetedPointItem) && __is_trivially_copyable(MangoTree), "MangoTree must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Manta : public ItemOf<Manta, ItemId::Manta, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Manta;
    using Base = ItemOf<Manta, ItemId::Manta, Target::NoTarget>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float ImagesCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesCount, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    float ImagesDoDamagePercentMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentMelee, lvl); }
    float TooltipDamageOutgoingMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDamageOutgoingMelee, lvl); }
    float ImagesTakeDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesTakeDamagePercent, lvl); }
    float TooltipDamageIncomingTotalPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDamageIncomingTotalPct, lvl); }
    float ImagesDoDamagePercentRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentRanged, lvl); }
    float TooltipDamageOutgoingRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDamageOutgoingRanged, lvl); }
    Duration InvulnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulnDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentMelee, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Manta) == sizeof(CNoTargetItem) && __is_trivially_copyable(Manta), "Manta must stay a CNoTargetItem-sized trivially copyable wrapper");

class Mantle : public ItemOf<Mantle, ItemId::Mantle, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Mantle;
    using Base = ItemOf<Mantle, ItemId::Mantle, Target::Passive>;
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
static_assert(sizeof(Mantle) == sizeof(CPassiveItem) && __is_trivially_copyable(Mantle), "Mantle must stay a CPassiveItem-sized trivially copyable wrapper");

class MartyrsPlate : public ItemOf<MartyrsPlate, ItemId::MartyrsPlate, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MartyrsPlate;
    using Base = ItemOf<MartyrsPlate, ItemId::MartyrsPlate, Target::NoTarget>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    Damage DamageRedirection(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageRedirection, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageRedirection, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MartyrsPlate) == sizeof(CNoTargetItem) && __is_trivially_copyable(MartyrsPlate), "MartyrsPlate must stay a CNoTargetItem-sized trivially copyable wrapper");

class MaskOfMadness : public ItemOf<MaskOfMadness, ItemId::MaskOfMadness, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MaskOfMadness;
    using Base = ItemOf<MaskOfMadness, ItemId::MaskOfMadness, Target::NoTarget>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float LifestealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    float BerserkBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkBonusAttackSpeed, lvl); }
    float BerserkBonusMovementSpeedMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkBonusMovementSpeedMelee, lvl); }
    float BerserkBonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkBonusMovementSpeed, lvl); }
    float BerserkArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkArmorReduction, lvl); }
    float BerserkSlowResistMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkSlowResistMelee, lvl); }
    float BerserkSlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkSlowResist, lvl); }
    Duration BerserkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BerserkDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BerserkDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkSlowResistMelee, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MaskOfMadness) == sizeof(CNoTargetItem) && __is_trivially_copyable(MaskOfMadness), "MaskOfMadness must stay a CNoTargetItem-sized trivially copyable wrapper");

class MechanicalArm : public ItemOf<MechanicalArm, ItemId::MechanicalArm, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MechanicalArm;
    using Base = ItemOf<MechanicalArm, ItemId::MechanicalArm, Target::Passive>;
    using Base::Base;
    float Bat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Bat, lvl); }
    float StunChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunChance, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MechanicalArm) == sizeof(CPassiveItem) && __is_trivially_copyable(MechanicalArm), "MechanicalArm must stay a CPassiveItem-sized trivially copyable wrapper");

class MedallionOfCourage : public ItemOf<MedallionOfCourage, ItemId::MedallionOfCourage, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::MedallionOfCourage;
    using Base = ItemOf<MedallionOfCourage, ItemId::MedallionOfCourage, Target::Unit>;
    using Base::Base;
    float AllyArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyArmor, lvl); }
    float EnemyArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyArmor, lvl); }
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
static_assert(sizeof(MedallionOfCourage) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(MedallionOfCourage), "MedallionOfCourage must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class MetamorphicMandible : public ItemOf<MetamorphicMandible, ItemId::MetamorphicMandible, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MetamorphicMandible;
    using Base = ItemOf<MetamorphicMandible, ItemId::MetamorphicMandible, Target::NoTarget>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicResistance, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    float SizeDecrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SizeDecrease, lvl); }
    float ArmorDecrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorDecrease, lvl); }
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
static_assert(sizeof(MetamorphicMandible) == sizeof(CNoTargetItem) && __is_trivially_copyable(MetamorphicMandible), "MetamorphicMandible must stay a CNoTargetItem-sized trivially copyable wrapper");

class MeteorHammer : public ItemOf<MeteorHammer, ItemId::MeteorHammer, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::MeteorHammer;
    using Base = ItemOf<MeteorHammer, ItemId::MeteorHammer, Target::Point>;
    using Base::Base;
    WorldPos CastPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecCastPosition); } // m_vecCastPosition
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
    Duration LandTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandTime, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Damage ImpactDamageUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamageUnits, lvl); }
    Damage ImpactDamageBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamageBuildings, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float ManaRegenMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenMultiplier, lvl); }
    float BurnDpsUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDpsUnits, lvl); }
    float BurnSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnSlow, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    float BuildingDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingDamagePct, lvl); }
    float EnemyParticlesVisible(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyParticlesVisible, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageUnits, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MeteorHammer) == sizeof(CTargetedPointItem) && __is_trivially_copyable(MeteorHammer), "MeteorHammer must stay a CTargetedPointItem-sized trivially copyable wrapper");

class MindBreaker : public ItemOf<MindBreaker, ItemId::MindBreaker, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MindBreaker;
    using Base = ItemOf<MindBreaker, ItemId::MindBreaker, Target::Passive>;
    using Base::Base;
    Damage MagicDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagicDamage, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamage, lvl); }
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
static_assert(sizeof(MindBreaker) == sizeof(CPassiveItem) && __is_trivially_copyable(MindBreaker), "MindBreaker must stay a CPassiveItem-sized trivially copyable wrapper");

class MinotaurHorn : public ItemOf<MinotaurHorn, ItemId::MinotaurHorn, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MinotaurHorn;
    using Base = ItemOf<MinotaurHorn, ItemId::MinotaurHorn, Target::NoTarget>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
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
static_assert(sizeof(MinotaurHorn) == sizeof(CNoTargetItem) && __is_trivially_copyable(MinotaurHorn), "MinotaurHorn must stay a CNoTargetItem-sized trivially copyable wrapper");

class MirrorShield : public ItemOf<MirrorShield, ItemId::MirrorShield, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MirrorShield;
    using Base = ItemOf<MirrorShield, ItemId::MirrorShield, Target::Passive>;
    using Base::Base;
    float ReflectChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReflectChance, lvl); }
    float AllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllStats, lvl); }
    Duration BlockCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlockCooldown, lvl); }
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
static_assert(sizeof(MirrorShield) == sizeof(CPassiveItem) && __is_trivially_copyable(MirrorShield), "MirrorShield must stay a CPassiveItem-sized trivially copyable wrapper");

class Misericorde : public ItemOf<Misericorde, ItemId::Misericorde, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Misericorde;
    using Base = ItemOf<Misericorde, ItemId::Misericorde, Target::Passive>;
    using Base::Base;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float MissingHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissingHp, lvl); }
    float Aspd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Aspd, lvl); }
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
static_assert(sizeof(Misericorde) == sizeof(CPassiveItem) && __is_trivially_copyable(Misericorde), "Misericorde must stay a CPassiveItem-sized trivially copyable wrapper");

class MithrilHammer : public ItemOf<MithrilHammer, ItemId::MithrilHammer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MithrilHammer;
    using Base = ItemOf<MithrilHammer, ItemId::MithrilHammer, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(MithrilHammer) == sizeof(CPassiveItem) && __is_trivially_copyable(MithrilHammer), "MithrilHammer must stay a CPassiveItem-sized trivially copyable wrapper");

class Mjollnir : public ItemOf<Mjollnir, ItemId::Mjollnir, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Mjollnir;
    using Base = ItemOf<Mjollnir, ItemId::Mjollnir, Target::Unit>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration StaticDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StaticDuration, lvl); }
    float StaticChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StaticChance, lvl); }
    float StaticStrikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StaticStrikes, lvl); }
    Damage StaticDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StaticDamage, lvl); }
    Distance StaticPrimaryRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticPrimaryRadius, lvl); }
    Distance StaticSeconaryRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticSeconaryRadius, lvl); }
    Distance StaticRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticRadius, lvl); }
    Duration StaticCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StaticCooldown, lvl); }
    float ChainChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChainChance, lvl); }
    Damage ChainDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ChainDamage, lvl); }
    float ChainStrikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChainStrikes, lvl); }
    Distance ChainRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainRadius, lvl); }
    Duration ChainDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChainDelay, lvl); }
    Duration ChainCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChainCooldown, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    float IllusionMultiplierPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionMultiplierPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticPrimaryRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StaticDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Mjollnir) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Mjollnir), "Mjollnir must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class MonkeyKingBar : public ItemOf<MonkeyKingBar, ItemId::MonkeyKingBar, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MonkeyKingBar;
    using Base = ItemOf<MonkeyKingBar, ItemId::MonkeyKingBar, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChance, lvl); }
    float BonusChanceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChanceDamage, lvl); }
    float BonusChanceDamageIllu(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChanceDamageIllu, lvl); }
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
static_assert(sizeof(MonkeyKingBar) == sizeof(CPassiveItem) && __is_trivially_copyable(MonkeyKingBar), "MonkeyKingBar must stay a CPassiveItem-sized trivially copyable wrapper");

class MoonShard : public ItemOf<MoonShard, ItemId::MoonShard, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::MoonShard;
    using Base = ItemOf<MoonShard, ItemId::MoonShard, Target::Unit>;
    using Base::Base;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
    float ConsumedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ConsumedBonus, lvl); }
    float ConsumedBonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ConsumedBonusNightVision, lvl); }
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
static_assert(sizeof(MoonShard) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(MoonShard), "MoonShard must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class MuertasGun : public CVectorTargetItem {
public:
    static constexpr ItemId kId = ItemId::MuertasGun;
    using CVectorTargetItem::CVectorTargetItem;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance RicochetRadiusStart(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RicochetRadiusStart, lvl); }
    Distance RicochetRadiusEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RicochetRadiusEnd, lvl); }
    Duration RicochetStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RicochetStunDuration, lvl); }
    float RicochetDistanceMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RicochetDistanceMultiplier, lvl); }
    Duration RicochetFearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RicochetFearDuration, lvl); }
    float ImpactSlowPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactSlowPercent, lvl); }
    Duration ImpactSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpactSlowDuration, lvl); }
    float BonusCastPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusCastPct, lvl); }
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    float HealthPctPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPctPenalty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPctPenalty, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RicochetStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactSlowPercent, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MuertasGun) == sizeof(CVectorTargetItem) && __is_trivially_copyable(MuertasGun), "MuertasGun must stay a CVectorTargetItem-sized trivially copyable wrapper");

class MutationTombstone : public ItemOf<MutationTombstone, ItemId::MutationTombstone, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MutationTombstone;
    using Base = ItemOf<MutationTombstone, ItemId::MutationTombstone, Target::NoTarget>;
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
static_assert(sizeof(MutationTombstone) == sizeof(CNoTargetItem) && __is_trivially_copyable(MutationTombstone), "MutationTombstone must stay a CNoTargetItem-sized trivially copyable wrapper");

class MysteriousHat : public ItemOf<MysteriousHat, ItemId::MysteriousHat, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MysteriousHat;
    using Base = ItemOf<MysteriousHat, ItemId::MysteriousHat, Target::Passive>;
    using Base::Base;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float ManacostReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManacostReduction, lvl); }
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
static_assert(sizeof(MysteriousHat) == sizeof(CPassiveItem) && __is_trivially_copyable(MysteriousHat), "MysteriousHat must stay a CPassiveItem-sized trivially copyable wrapper");

class MysticStaff : public ItemOf<MysticStaff, ItemId::MysticStaff, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MysticStaff;
    using Base = ItemOf<MysticStaff, ItemId::MysticStaff, Target::Passive>;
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
static_assert(sizeof(MysticStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(MysticStaff), "MysticStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class Necronomicon : public ItemOf<Necronomicon, ItemId::Necronomicon, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Necronomicon;
    using Base = ItemOf<Necronomicon, ItemId::Necronomicon, Target::NoTarget>;
    using Base::Base;
    Handle Warrior() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWarrior); } // m_hWarrior
    Handle Archer() const noexcept { return ReadField<Handle>(schema::FieldId::m_hArcher); } // m_hArcher
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Duration SummonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    float WarriorHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealthTooltip, lvl); }
    float WarriorDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamageTooltip, lvl); }
    float WarriorManaFeedback(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaFeedback, lvl); }
    float WarriorManaBreakTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaBreakTooltip, lvl); }
    float Explosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Explosion, lvl); }
    float WarriorTruesight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorTruesight, lvl); }
    float ArcherHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherHealthTooltip, lvl); }
    float ArcherDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherDamageTooltip, lvl); }
    Mana ArcherManaBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ArcherManaBurn, lvl); }
    float ArcherAuraRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    float ArcherMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherMoveSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamageTooltip, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealthTooltip, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Necronomicon) == sizeof(CNoTargetItem) && __is_trivially_copyable(Necronomicon), "Necronomicon must stay a CNoTargetItem-sized trivially copyable wrapper");

class Necronomicon2 : public ItemOf<Necronomicon2, ItemId::Necronomicon2, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Necronomicon2;
    using Base = ItemOf<Necronomicon2, ItemId::Necronomicon2, Target::NoTarget>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Duration SummonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    float WarriorHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealthTooltip, lvl); }
    float WarriorDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamageTooltip, lvl); }
    float WarriorManaFeedback(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaFeedback, lvl); }
    float WarriorManaBreakTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaBreakTooltip, lvl); }
    float Explosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Explosion, lvl); }
    float WarriorTruesight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorTruesight, lvl); }
    float ArcherHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherHealthTooltip, lvl); }
    float ArcherDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherDamageTooltip, lvl); }
    Mana ArcherManaBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ArcherManaBurn, lvl); }
    float ArcherAuraRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    float ArcherMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherMoveSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamageTooltip, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealthTooltip, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Necronomicon2) == sizeof(CNoTargetItem) && __is_trivially_copyable(Necronomicon2), "Necronomicon2 must stay a CNoTargetItem-sized trivially copyable wrapper");

class Necronomicon3 : public ItemOf<Necronomicon3, ItemId::Necronomicon3, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Necronomicon3;
    using Base = ItemOf<Necronomicon3, ItemId::Necronomicon3, Target::NoTarget>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Duration SummonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    float WarriorHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealthTooltip, lvl); }
    float WarriorDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamageTooltip, lvl); }
    float WarriorManaFeedback(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaFeedback, lvl); }
    float WarriorManaBreakTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaBreakTooltip, lvl); }
    float Explosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Explosion, lvl); }
    float WarriorTruesight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorTruesight, lvl); }
    float ArcherHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherHealthTooltip, lvl); }
    float ArcherDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherDamageTooltip, lvl); }
    Mana ArcherManaBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ArcherManaBurn, lvl); }
    float ArcherAuraRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    float ArcherMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherMoveSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamageTooltip, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealthTooltip, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SummonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Necronomicon3) == sizeof(CNoTargetItem) && __is_trivially_copyable(Necronomicon3), "Necronomicon3 must stay a CNoTargetItem-sized trivially copyable wrapper");

class NemesisCurse : public ItemOf<NemesisCurse, ItemId::NemesisCurse, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::NemesisCurse;
    using Base = ItemOf<NemesisCurse, ItemId::NemesisCurse, Target::Passive>;
    using Base::Base;
    float DebuffSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffSelf, lvl); }
    float DebuffEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffEnemy, lvl); }
    Duration DebuffEnemyDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffEnemyDuration, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffEnemyDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NemesisCurse) == sizeof(CPassiveItem) && __is_trivially_copyable(NemesisCurse), "NemesisCurse must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
