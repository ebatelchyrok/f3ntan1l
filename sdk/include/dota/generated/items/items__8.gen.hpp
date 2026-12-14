#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/item_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

class VilePhial : public ItemOf<VilePhial, ItemId::VilePhial, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VilePhial;
    using Base = ItemOf<VilePhial, ItemId::VilePhial, Target::Passive>;
    using Base::Base;
    float RequiredHits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiredHits, lvl); }
    Duration CounterDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    Duration PoisonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PoisonDuration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduce, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduce, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VilePhial) == sizeof(CPassiveItem) && __is_trivially_copyable(VilePhial), "VilePhial must stay a CPassiveItem-sized trivially copyable wrapper");

class VoidwalkerScythe : public ItemOf<VoidwalkerScythe, ItemId::VoidwalkerScythe, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::VoidwalkerScythe;
    using Base = ItemOf<VoidwalkerScythe, ItemId::VoidwalkerScythe, Target::Passive>;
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
static_assert(sizeof(VoidwalkerScythe) == sizeof(CPassiveItem) && __is_trivially_copyable(VoidwalkerScythe), "VoidwalkerScythe must stay a CPassiveItem-sized trivially copyable wrapper");

class AghsfortBootsOfTravel : public ItemOf<AghsfortBootsOfTravel, ItemId::AghsfortBootsOfTravel, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AghsfortBootsOfTravel;
    using Base = ItemOf<AghsfortBootsOfTravel, ItemId::AghsfortBootsOfTravel, Target::Passive>;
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
static_assert(sizeof(AghsfortBootsOfTravel) == sizeof(CPassiveItem) && __is_trivially_copyable(AghsfortBootsOfTravel), "AghsfortBootsOfTravel must stay a CPassiveItem-sized trivially copyable wrapper");

class AghsfortBootsOfTravel2 : public ItemOf<AghsfortBootsOfTravel2, ItemId::AghsfortBootsOfTravel2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AghsfortBootsOfTravel2;
    using Base = ItemOf<AghsfortBootsOfTravel2, ItemId::AghsfortBootsOfTravel2, Target::Passive>;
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
static_assert(sizeof(AghsfortBootsOfTravel2) == sizeof(CPassiveItem) && __is_trivially_copyable(AghsfortBootsOfTravel2), "AghsfortBootsOfTravel2 must stay a CPassiveItem-sized trivially copyable wrapper");

class AghsFortRefresherOrbShard : public ItemOf<AghsFortRefresherOrbShard, ItemId::AghsFortRefresherOrbShard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AghsFortRefresherOrbShard;
    using Base = ItemOf<AghsFortRefresherOrbShard, ItemId::AghsFortRefresherOrbShard, Target::Passive>;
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
static_assert(sizeof(AghsFortRefresherOrbShard) == sizeof(CPassiveItem) && __is_trivially_copyable(AghsFortRefresherOrbShard), "AghsFortRefresherOrbShard must stay a CPassiveItem-sized trivially copyable wrapper");

class Balmhook : public ItemOf<Balmhook, ItemId::Balmhook, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Balmhook;
    using Base = ItemOf<Balmhook, ItemId::Balmhook, Target::Passive>;
    using Base::Base;
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Balmhook) == sizeof(CPassiveItem) && __is_trivially_copyable(Balmhook), "Balmhook must stay a CPassiveItem-sized trivially copyable wrapper");

class Battlefury : public ItemOf<Battlefury, ItemId::Battlefury, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Battlefury;
    using Base = ItemOf<Battlefury, ItemId::Battlefury, Target::Passive>;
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
static_assert(sizeof(Battlefury) == sizeof(CPassiveItem) && __is_trivially_copyable(Battlefury), "Battlefury must stay a CPassiveItem-sized trivially copyable wrapper");

class BerserkersSabatons : public ItemOf<BerserkersSabatons, ItemId::BerserkersSabatons, Target::Toggle> {
public:
    static constexpr ItemId kId = ItemId::BerserkersSabatons;
    using Base = ItemOf<BerserkersSabatons, ItemId::BerserkersSabatons, Target::Toggle>;
    using Base::Base;
    float BonusMovementSpeedRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedRanged, lvl); }
    float BonusMovementSpeedMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedMelee, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float PhaseMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhaseMovementSpeed, lvl); }
    float PhaseMovementSpeedRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhaseMovementSpeedRange, lvl); }
    Damage UnholyBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::UnholyBonusDamage, lvl); }
    float UnholyBonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusStrength, lvl); }
    float UnholyBonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusArmor, lvl); }
    float UnholyBonusSlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusSlowResistance, lvl); }
    float UnholyHealthDrainPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyHealthDrainPerSecond, lvl); }
    float UnholyHealthDrainPctPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyHealthDrainPctPerSecond, lvl); }
    Duration ToggleCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ToggleCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusSlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BerserkersSabatons) == sizeof(CToggleItem) && __is_trivially_copyable(BerserkersSabatons), "BerserkersSabatons must stay a CToggleItem-sized trivially copyable wrapper");

class Book : public ItemOf<Book, ItemId::Book, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Book;
    using Base = ItemOf<Book, ItemId::Book, Target::Passive>;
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
static_assert(sizeof(Book) == sizeof(CPassiveItem) && __is_trivially_copyable(Book), "Book must stay a CPassiveItem-sized trivially copyable wrapper");

class BookAgility : public ItemOf<BookAgility, ItemId::BookAgility, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BookAgility;
    using Base = ItemOf<BookAgility, ItemId::BookAgility, Target::Passive>;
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
static_assert(sizeof(BookAgility) == sizeof(CPassiveItem) && __is_trivially_copyable(BookAgility), "BookAgility must stay a CPassiveItem-sized trivially copyable wrapper");

class BookIntelligence : public ItemOf<BookIntelligence, ItemId::BookIntelligence, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BookIntelligence;
    using Base = ItemOf<BookIntelligence, ItemId::BookIntelligence, Target::Passive>;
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
static_assert(sizeof(BookIntelligence) == sizeof(CPassiveItem) && __is_trivially_copyable(BookIntelligence), "BookIntelligence must stay a CPassiveItem-sized trivially copyable wrapper");

class BookStrength : public ItemOf<BookStrength, ItemId::BookStrength, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BookStrength;
    using Base = ItemOf<BookStrength, ItemId::BookStrength, Target::Passive>;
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
static_assert(sizeof(BookStrength) == sizeof(CPassiveItem) && __is_trivially_copyable(BookStrength), "BookStrength must stay a CPassiveItem-sized trivially copyable wrapper");

class BootsOfTravel2 : public ItemOf<BootsOfTravel2, ItemId::BootsOfTravel2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BootsOfTravel2;
    using Base = ItemOf<BootsOfTravel2, ItemId::BootsOfTravel2, Target::Passive>;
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
static_assert(sizeof(BootsOfTravel2) == sizeof(CPassiveItem) && __is_trivially_copyable(BootsOfTravel2), "BootsOfTravel2 must stay a CPassiveItem-sized trivially copyable wrapper");

class Brick : public ItemOf<Brick, ItemId::Brick, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Brick;
    using Base = ItemOf<Brick, ItemId::Brick, Target::Unit>;
    using Base::Base;
    Damage BarrierDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BarrierDamage, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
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
static_assert(sizeof(Brick) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Brick), "Brick must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ConjurersCatalyst : public ItemOf<ConjurersCatalyst, ItemId::ConjurersCatalyst, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ConjurersCatalyst;
    using Base = ItemOf<ConjurersCatalyst, ItemId::ConjurersCatalyst, Target::Passive>;
    using Base::Base;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Distance DamageAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageAoe, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Damage DamageCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageCreep, lvl); }
    Duration CooldownValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Cooldown, lvl); }
    [[deprecated("Use CooldownValue()")]] Duration Special_Cooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Cooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(ConjurersCatalyst) == sizeof(CPassiveItem) && __is_trivially_copyable(ConjurersCatalyst), "ConjurersCatalyst must stay a CPassiveItem-sized trivially copyable wrapper");

class EnchantersBauble : public ItemOf<EnchantersBauble, ItemId::EnchantersBauble, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::EnchantersBauble;
    using Base = ItemOf<EnchantersBauble, ItemId::EnchantersBauble, Target::Passive>;
    using Base::Base;
    float EnchantmentBonusBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnchantmentBonusBase, lvl); }
    float EnchantmentBonusGrowth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnchantmentBonusGrowth, lvl); }
    float CurrentBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentBonus, lvl); }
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
static_assert(sizeof(EnchantersBauble) == sizeof(CPassiveItem) && __is_trivially_copyable(EnchantersBauble), "EnchantersBauble must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementEvolved : public ItemOf<EnhancementEvolved, ItemId::EnhancementEvolved, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::EnhancementEvolved;
    using Base = ItemOf<EnhancementEvolved, ItemId::EnhancementEvolved, Target::Passive>;
    using Base::Base;
    float BonusPotency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPotency, lvl); }
    float PrimaryStat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PrimaryStat, lvl); }
    float PrimaryStatUniversal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PrimaryStatUniversal, lvl); }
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
static_assert(sizeof(EnhancementEvolved) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementEvolved), "EnhancementEvolved must stay a CPassiveItem-sized trivially copyable wrapper");

class FalconersGlove : public ItemOf<FalconersGlove, ItemId::FalconersGlove, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::FalconersGlove;
    using Base = ItemOf<FalconersGlove, ItemId::FalconersGlove, Target::Passive>;
    using Base::Base;
    Handle ExistingFalcon() const noexcept { return ReadField<Handle>(schema::FieldId::m_hExistingFalcon); } // m_hExistingFalcon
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
static_assert(sizeof(FalconersGlove) == sizeof(CPassiveItem) && __is_trivially_copyable(FalconersGlove), "FalconersGlove must stay a CPassiveItem-sized trivially copyable wrapper");

class ForageBase : public ItemOf<ForageBase, ItemId::ForageBase, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ForageBase;
    using Base = ItemOf<ForageBase, ItemId::ForageBase, Target::Passive>;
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
static_assert(sizeof(ForageBase) == sizeof(CPassiveItem) && __is_trivially_copyable(ForageBase), "ForageBase must stay a CPassiveItem-sized trivially copyable wrapper");

class ForageHealth : public ItemOf<ForageHealth, ItemId::ForageHealth, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ForageHealth;
    using Base = ItemOf<ForageHealth, ItemId::ForageHealth, Target::Passive>;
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
static_assert(sizeof(ForageHealth) == sizeof(CPassiveItem) && __is_trivially_copyable(ForageHealth), "ForageHealth must stay a CPassiveItem-sized trivially copyable wrapper");

class FurionGoldBag : public ItemOf<FurionGoldBag, ItemId::FurionGoldBag, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::FurionGoldBag;
    using Base = ItemOf<FurionGoldBag, ItemId::FurionGoldBag, Target::NoTarget>;
    using Base::Base;
    Duration GoldBagDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GoldBagDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GoldBagDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionGoldBag) == sizeof(CNoTargetItem) && __is_trivially_copyable(FurionGoldBag), "FurionGoldBag must stay a CNoTargetItem-sized trivially copyable wrapper");

class GuardianShell : public ItemOf<GuardianShell, ItemId::GuardianShell, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::GuardianShell;
    using Base = ItemOf<GuardianShell, ItemId::GuardianShell, Target::Passive>;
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
static_assert(sizeof(GuardianShell) == sizeof(CPassiveItem) && __is_trivially_copyable(GuardianShell), "GuardianShell must stay a CPassiveItem-sized trivially copyable wrapper");

class Harmonizer : public ItemOf<Harmonizer, ItemId::Harmonizer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Harmonizer;
    using Base = ItemOf<Harmonizer, ItemId::Harmonizer, Target::Passive>;
    using Base::Base;
    float ManacostReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManacostReduction, lvl); }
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
static_assert(sizeof(Harmonizer) == sizeof(CPassiveItem) && __is_trivially_copyable(Harmonizer), "Harmonizer must stay a CPassiveItem-sized trivially copyable wrapper");

class HelmOfTheHivemind : public ItemOf<HelmOfTheHivemind, ItemId::HelmOfTheHivemind, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheHivemind;
    using Base = ItemOf<HelmOfTheHivemind, ItemId::HelmOfTheHivemind, Target::Passive>;
    using Base::Base;
    Distance BonusCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusCastRange, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    float HpLossPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpLossPct, lvl); }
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
static_assert(sizeof(HelmOfTheHivemind) == sizeof(CPassiveItem) && __is_trivially_copyable(HelmOfTheHivemind), "HelmOfTheHivemind must stay a CPassiveItem-sized trivially copyable wrapper");

class MaskCritLifesteal : public ItemOf<MaskCritLifesteal, ItemId::MaskCritLifesteal, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MaskCritLifesteal;
    using Base = ItemOf<MaskCritLifesteal, ItemId::MaskCritLifesteal, Target::Passive>;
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
static_assert(sizeof(MaskCritLifesteal) == sizeof(CPassiveItem) && __is_trivially_copyable(MaskCritLifesteal), "MaskCritLifesteal must stay a CPassiveItem-sized trivially copyable wrapper");

class MaskSpinCrit : public ItemOf<MaskSpinCrit, ItemId::MaskSpinCrit, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::MaskSpinCrit;
    using Base = ItemOf<MaskSpinCrit, ItemId::MaskSpinCrit, Target::Passive>;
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
static_assert(sizeof(MaskSpinCrit) == sizeof(CPassiveItem) && __is_trivially_copyable(MaskSpinCrit), "MaskSpinCrit must stay a CPassiveItem-sized trivially copyable wrapper");

class ObserverWard : public ItemOf<ObserverWard, ItemId::ObserverWard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ObserverWard;
    using Base = ItemOf<ObserverWard, ItemId::ObserverWard, Target::Passive>;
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
static_assert(sizeof(ObserverWard) == sizeof(CPassiveItem) && __is_trivially_copyable(ObserverWard), "ObserverWard must stay a CPassiveItem-sized trivially copyable wrapper");

class PartisansBrand : public ItemOf<PartisansBrand, ItemId::PartisansBrand, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::PartisansBrand;
    using Base = ItemOf<PartisansBrand, ItemId::PartisansBrand, Target::Passive>;
    using Base::Base;
    float BonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PartisansBrand) == sizeof(CPassiveItem) && __is_trivially_copyable(PartisansBrand), "PartisansBrand must stay a CPassiveItem-sized trivially copyable wrapper");

class ProphetsPendulum : public ItemOf<ProphetsPendulum, ItemId::ProphetsPendulum, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ProphetsPendulum;
    using Base = ItemOf<ProphetsPendulum, ItemId::ProphetsPendulum, Target::Passive>;
    using Base::Base;
    Duration DelayPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DelayPct, lvl); }
    Duration DelayTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DelayTime, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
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
static_assert(sizeof(ProphetsPendulum) == sizeof(CPassiveItem) && __is_trivially_copyable(ProphetsPendulum), "ProphetsPendulum must stay a CPassiveItem-sized trivially copyable wrapper");

class RabbitsFoot : public ItemOf<RabbitsFoot, ItemId::RabbitsFoot, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RabbitsFoot;
    using Base = ItemOf<RabbitsFoot, ItemId::RabbitsFoot, Target::Passive>;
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
static_assert(sizeof(RabbitsFoot) == sizeof(CPassiveItem) && __is_trivially_copyable(RabbitsFoot), "RabbitsFoot must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeAetherLens : public ItemOf<RecipeAetherLens, ItemId::RecipeAetherLens, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeAetherLens;
    using Base = ItemOf<RecipeAetherLens, ItemId::RecipeAetherLens, Target::Passive>;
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
static_assert(sizeof(RecipeAetherLens) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeAetherLens), "RecipeAetherLens must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeApex : public ItemOf<RecipeApex, ItemId::RecipeApex, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeApex;
    using Base = ItemOf<RecipeApex, ItemId::RecipeApex, Target::Passive>;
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
static_assert(sizeof(RecipeApex) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeApex), "RecipeApex must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeArcaneBlink : public ItemOf<RecipeArcaneBlink, ItemId::RecipeArcaneBlink, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeArcaneBlink;
    using Base = ItemOf<RecipeArcaneBlink, ItemId::RecipeArcaneBlink, Target::Passive>;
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
static_assert(sizeof(RecipeArcaneBlink) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeArcaneBlink), "RecipeArcaneBlink must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBallista : public ItemOf<RecipeBallista, ItemId::RecipeBallista, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeBallista;
    using Base = ItemOf<RecipeBallista, ItemId::RecipeBallista, Target::Passive>;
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
static_assert(sizeof(RecipeBallista) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBallista), "RecipeBallista must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBattlefury : public ItemOf<RecipeBattlefury, ItemId::RecipeBattlefury, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeBattlefury;
    using Base = ItemOf<RecipeBattlefury, ItemId::RecipeBattlefury, Target::Passive>;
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
static_assert(sizeof(RecipeBattlefury) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBattlefury), "RecipeBattlefury must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBerserkersSabatons : public ItemOf<RecipeBerserkersSabatons, ItemId::RecipeBerserkersSabatons, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeBerserkersSabatons;
    using Base = ItemOf<RecipeBerserkersSabatons, ItemId::RecipeBerserkersSabatons, Target::Passive>;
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
static_assert(sizeof(RecipeBerserkersSabatons) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBerserkersSabatons), "RecipeBerserkersSabatons must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBootsOfTravel2 : public ItemOf<RecipeBootsOfTravel2, ItemId::RecipeBootsOfTravel2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeBootsOfTravel2;
    using Base = ItemOf<RecipeBootsOfTravel2, ItemId::RecipeBootsOfTravel2, Target::Passive>;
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
static_assert(sizeof(RecipeBootsOfTravel2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBootsOfTravel2), "RecipeBootsOfTravel2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBroomHandle : public ItemOf<RecipeBroomHandle, ItemId::RecipeBroomHandle, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeBroomHandle;
    using Base = ItemOf<RecipeBroomHandle, ItemId::RecipeBroomHandle, Target::Passive>;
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
static_assert(sizeof(RecipeBroomHandle) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBroomHandle), "RecipeBroomHandle must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeClumsyNet : public ItemOf<RecipeClumsyNet, ItemId::RecipeClumsyNet, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeClumsyNet;
    using Base = ItemOf<RecipeClumsyNet, ItemId::RecipeClumsyNet, Target::Passive>;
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
static_assert(sizeof(RecipeClumsyNet) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeClumsyNet), "RecipeClumsyNet must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCrimsonGuard : public ItemOf<RecipeCrimsonGuard, ItemId::RecipeCrimsonGuard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeCrimsonGuard;
    using Base = ItemOf<RecipeCrimsonGuard, ItemId::RecipeCrimsonGuard, Target::Passive>;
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
static_assert(sizeof(RecipeCrimsonGuard) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCrimsonGuard), "RecipeCrimsonGuard must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDemonicon : public ItemOf<RecipeDemonicon, ItemId::RecipeDemonicon, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeDemonicon;
    using Base = ItemOf<RecipeDemonicon, ItemId::RecipeDemonicon, Target::Passive>;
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
static_assert(sizeof(RecipeDemonicon) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDemonicon), "RecipeDemonicon must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDiffusalBlade2 : public ItemOf<RecipeDiffusalBlade2, ItemId::RecipeDiffusalBlade2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeDiffusalBlade2;
    using Base = ItemOf<RecipeDiffusalBlade2, ItemId::RecipeDiffusalBlade2, Target::Passive>;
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
static_assert(sizeof(RecipeDiffusalBlade2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDiffusalBlade2), "RecipeDiffusalBlade2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDragonScale : public ItemOf<RecipeDragonScale, ItemId::RecipeDragonScale, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeDragonScale;
    using Base = ItemOf<RecipeDragonScale, ItemId::RecipeDragonScale, Target::Passive>;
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
static_assert(sizeof(RecipeDragonScale) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDragonScale), "RecipeDragonScale must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDragonLance : public ItemOf<RecipeDragonLance, ItemId::RecipeDragonLance, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeDragonLance;
    using Base = ItemOf<RecipeDragonLance, ItemId::RecipeDragonLance, Target::Passive>;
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
static_assert(sizeof(RecipeDragonLance) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDragonLance), "RecipeDragonLance must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEagleEye : public ItemOf<RecipeEagleEye, ItemId::RecipeEagleEye, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeEagleEye;
    using Base = ItemOf<RecipeEagleEye, ItemId::RecipeEagleEye, Target::Passive>;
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
static_assert(sizeof(RecipeEagleEye) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEagleEye), "RecipeEagleEye must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEchoSabre : public ItemOf<RecipeEchoSabre, ItemId::RecipeEchoSabre, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeEchoSabre;
    using Base = ItemOf<RecipeEchoSabre, ItemId::RecipeEchoSabre, Target::Passive>;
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
static_assert(sizeof(RecipeEchoSabre) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEchoSabre), "RecipeEchoSabre must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEnchantedQuiver : public ItemOf<RecipeEnchantedQuiver, ItemId::RecipeEnchantedQuiver, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeEnchantedQuiver;
    using Base = ItemOf<RecipeEnchantedQuiver, ItemId::RecipeEnchantedQuiver, Target::Passive>;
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
static_assert(sizeof(RecipeEnchantedQuiver) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEnchantedQuiver), "RecipeEnchantedQuiver must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEssenceRing : public ItemOf<RecipeEssenceRing, ItemId::RecipeEssenceRing, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeEssenceRing;
    using Base = ItemOf<RecipeEssenceRing, ItemId::RecipeEssenceRing, Target::Passive>;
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
static_assert(sizeof(RecipeEssenceRing) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEssenceRing), "RecipeEssenceRing must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeExMachina : public ItemOf<RecipeExMachina, ItemId::RecipeExMachina, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeExMachina;
    using Base = ItemOf<RecipeExMachina, ItemId::RecipeExMachina, Target::Passive>;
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
static_assert(sizeof(RecipeExMachina) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeExMachina), "RecipeExMachina must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeFadedBroach : public ItemOf<RecipeFadedBroach, ItemId::RecipeFadedBroach, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeFadedBroach;
    using Base = ItemOf<RecipeFadedBroach, ItemId::RecipeFadedBroach, Target::Passive>;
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
static_assert(sizeof(RecipeFadedBroach) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeFadedBroach), "RecipeFadedBroach must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeFallenSky : public ItemOf<RecipeFallenSky, ItemId::RecipeFallenSky, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeFallenSky;
    using Base = ItemOf<RecipeFallenSky, ItemId::RecipeFallenSky, Target::Passive>;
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
static_assert(sizeof(RecipeFallenSky) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeFallenSky), "RecipeFallenSky must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeForceBoots : public ItemOf<RecipeForceBoots, ItemId::RecipeForceBoots, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeForceBoots;
    using Base = ItemOf<RecipeForceBoots, ItemId::RecipeForceBoots, Target::Passive>;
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
static_assert(sizeof(RecipeForceBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeForceBoots), "RecipeForceBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeForceStaff : public ItemOf<RecipeForceStaff, ItemId::RecipeForceStaff, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeForceStaff;
    using Base = ItemOf<RecipeForceStaff, ItemId::RecipeForceStaff, Target::Passive>;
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
static_assert(sizeof(RecipeForceStaff) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeForceStaff), "RecipeForceStaff must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGlimmerCape : public ItemOf<RecipeGlimmerCape, ItemId::RecipeGlimmerCape, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeGlimmerCape;
    using Base = ItemOf<RecipeGlimmerCape, ItemId::RecipeGlimmerCape, Target::Passive>;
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
static_assert(sizeof(RecipeGlimmerCape) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGlimmerCape), "RecipeGlimmerCape must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGreaterFamango : public ItemOf<RecipeGreaterFamango, ItemId::RecipeGreaterFamango, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeGreaterFamango;
    using Base = ItemOf<RecipeGreaterFamango, ItemId::RecipeGreaterFamango, Target::Passive>;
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
static_assert(sizeof(RecipeGreaterFamango) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGreaterFamango), "RecipeGreaterFamango must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGreatFamango : public ItemOf<RecipeGreatFamango, ItemId::RecipeGreatFamango, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeGreatFamango;
    using Base = ItemOf<RecipeGreatFamango, ItemId::RecipeGreatFamango, Target::Passive>;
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
static_assert(sizeof(RecipeGreatFamango) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGreatFamango), "RecipeGreatFamango must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGroveBow : public ItemOf<RecipeGroveBow, ItemId::RecipeGroveBow, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeGroveBow;
    using Base = ItemOf<RecipeGroveBow, ItemId::RecipeGroveBow, Target::Passive>;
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
static_assert(sizeof(RecipeGroveBow) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGroveBow), "RecipeGroveBow must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGuardianGreaves : public ItemOf<RecipeGuardianGreaves, ItemId::RecipeGuardianGreaves, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeGuardianGreaves;
    using Base = ItemOf<RecipeGuardianGreaves, ItemId::RecipeGuardianGreaves, Target::Passive>;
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
static_assert(sizeof(RecipeGuardianGreaves) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGuardianGreaves), "RecipeGuardianGreaves must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHarpoon : public ItemOf<RecipeHarpoon, ItemId::RecipeHarpoon, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHarpoon;
    using Base = ItemOf<RecipeHarpoon, ItemId::RecipeHarpoon, Target::Passive>;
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
static_assert(sizeof(RecipeHarpoon) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHarpoon), "RecipeHarpoon must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHavocHammer : public ItemOf<RecipeHavocHammer, ItemId::RecipeHavocHammer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHavocHammer;
    using Base = ItemOf<RecipeHavocHammer, ItemId::RecipeHavocHammer, Target::Passive>;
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
static_assert(sizeof(RecipeHavocHammer) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHavocHammer), "RecipeHavocHammer must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHurricanePike : public ItemOf<RecipeHurricanePike, ItemId::RecipeHurricanePike, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHurricanePike;
    using Base = ItemOf<RecipeHurricanePike, ItemId::RecipeHurricanePike, Target::Passive>;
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
static_assert(sizeof(RecipeHurricanePike) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHurricanePike), "RecipeHurricanePike must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHydrasBreath : public ItemOf<RecipeHydrasBreath, ItemId::RecipeHydrasBreath, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeHydrasBreath;
    using Base = ItemOf<RecipeHydrasBreath, ItemId::RecipeHydrasBreath, Target::Passive>;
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
static_assert(sizeof(RecipeHydrasBreath) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHydrasBreath), "RecipeHydrasBreath must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeIllusionstsCape : public ItemOf<RecipeIllusionstsCape, ItemId::RecipeIllusionstsCape, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeIllusionstsCape;
    using Base = ItemOf<RecipeIllusionstsCape, ItemId::RecipeIllusionstsCape, Target::Passive>;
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
static_assert(sizeof(RecipeIllusionstsCape) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeIllusionstsCape), "RecipeIllusionstsCape must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeIronTalon : public ItemOf<RecipeIronTalon, ItemId::RecipeIronTalon, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeIronTalon;
    using Base = ItemOf<RecipeIronTalon, ItemId::RecipeIronTalon, Target::Passive>;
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
static_assert(sizeof(RecipeIronTalon) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeIronTalon), "RecipeIronTalon must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeKayaAndSange : public ItemOf<RecipeKayaAndSange, ItemId::RecipeKayaAndSange, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeKayaAndSange;
    using Base = ItemOf<RecipeKayaAndSange, ItemId::RecipeKayaAndSange, Target::Passive>;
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
static_assert(sizeof(RecipeKayaAndSange) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeKayaAndSange), "RecipeKayaAndSange must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeKeenOptic : public ItemOf<RecipeKeenOptic, ItemId::RecipeKeenOptic, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeKeenOptic;
    using Base = ItemOf<RecipeKeenOptic, ItemId::RecipeKeenOptic, Target::Passive>;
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
static_assert(sizeof(RecipeKeenOptic) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeKeenOptic), "RecipeKeenOptic must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeLotusOrb : public ItemOf<RecipeLotusOrb, ItemId::RecipeLotusOrb, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeLotusOrb;
    using Base = ItemOf<RecipeLotusOrb, ItemId::RecipeLotusOrb, Target::Passive>;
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
static_assert(sizeof(RecipeLotusOrb) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeLotusOrb), "RecipeLotusOrb must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMeteorHammer : public ItemOf<RecipeMeteorHammer, ItemId::RecipeMeteorHammer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMeteorHammer;
    using Base = ItemOf<RecipeMeteorHammer, ItemId::RecipeMeteorHammer, Target::Passive>;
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
static_assert(sizeof(RecipeMeteorHammer) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMeteorHammer), "RecipeMeteorHammer must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMindBreaker2 : public ItemOf<RecipeMindBreaker2, ItemId::RecipeMindBreaker2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMindBreaker2;
    using Base = ItemOf<RecipeMindBreaker2, ItemId::RecipeMindBreaker2, Target::Passive>;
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
static_assert(sizeof(RecipeMindBreaker2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMindBreaker2), "RecipeMindBreaker2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeMoonshard : public ItemOf<RecipeMoonshard, ItemId::RecipeMoonshard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeMoonshard;
    using Base = ItemOf<RecipeMoonshard, ItemId::RecipeMoonshard, Target::Passive>;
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
static_assert(sizeof(RecipeMoonshard) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeMoonshard), "RecipeMoonshard must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNetherShawl : public ItemOf<RecipeNetherShawl, ItemId::RecipeNetherShawl, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNetherShawl;
    using Base = ItemOf<RecipeNetherShawl, ItemId::RecipeNetherShawl, Target::Passive>;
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
static_assert(sizeof(RecipeNetherShawl) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNetherShawl), "RecipeNetherShawl must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNinjaGear : public ItemOf<RecipeNinjaGear, ItemId::RecipeNinjaGear, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNinjaGear;
    using Base = ItemOf<RecipeNinjaGear, ItemId::RecipeNinjaGear, Target::Passive>;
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
static_assert(sizeof(RecipeNinjaGear) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNinjaGear), "RecipeNinjaGear must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeNullifier : public ItemOf<RecipeNullifier, ItemId::RecipeNullifier, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeNullifier;
    using Base = ItemOf<RecipeNullifier, ItemId::RecipeNullifier, Target::Passive>;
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
static_assert(sizeof(RecipeNullifier) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeNullifier), "RecipeNullifier must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOceanHeart : public ItemOf<RecipeOceanHeart, ItemId::RecipeOceanHeart, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOceanHeart;
    using Base = ItemOf<RecipeOceanHeart, ItemId::RecipeOceanHeart, Target::Passive>;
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
static_assert(sizeof(RecipeOceanHeart) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOceanHeart), "RecipeOceanHeart must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOctarineCore : public ItemOf<RecipeOctarineCore, ItemId::RecipeOctarineCore, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOctarineCore;
    using Base = ItemOf<RecipeOctarineCore, ItemId::RecipeOctarineCore, Target::Passive>;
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
static_assert(sizeof(RecipeOctarineCore) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOctarineCore), "RecipeOctarineCore must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOrbOfDestruction : public ItemOf<RecipeOrbOfDestruction, ItemId::RecipeOrbOfDestruction, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOrbOfDestruction;
    using Base = ItemOf<RecipeOrbOfDestruction, ItemId::RecipeOrbOfDestruction, Target::Passive>;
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
static_assert(sizeof(RecipeOrbOfDestruction) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOrbOfDestruction), "RecipeOrbOfDestruction must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOrbOfPestilence : public ItemOf<RecipeOrbOfPestilence, ItemId::RecipeOrbOfPestilence, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOrbOfPestilence;
    using Base = ItemOf<RecipeOrbOfPestilence, ItemId::RecipeOrbOfPestilence, Target::Passive>;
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
static_assert(sizeof(RecipeOrbOfPestilence) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOrbOfPestilence), "RecipeOrbOfPestilence must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeOverwhelmingBlink : public ItemOf<RecipeOverwhelmingBlink, ItemId::RecipeOverwhelmingBlink, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeOverwhelmingBlink;
    using Base = ItemOf<RecipeOverwhelmingBlink, ItemId::RecipeOverwhelmingBlink, Target::Passive>;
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
static_assert(sizeof(RecipeOverwhelmingBlink) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeOverwhelmingBlink), "RecipeOverwhelmingBlink must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePaladinSword : public ItemOf<RecipePaladinSword, ItemId::RecipePaladinSword, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePaladinSword;
    using Base = ItemOf<RecipePaladinSword, ItemId::RecipePaladinSword, Target::Passive>;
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
static_assert(sizeof(RecipePaladinSword) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePaladinSword), "RecipePaladinSword must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePanicButton : public ItemOf<RecipePanicButton, ItemId::RecipePanicButton, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePanicButton;
    using Base = ItemOf<RecipePanicButton, ItemId::RecipePanicButton, Target::Passive>;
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
static_assert(sizeof(RecipePanicButton) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePanicButton), "RecipePanicButton must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePavise : public ItemOf<RecipePavise, ItemId::RecipePavise, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePavise;
    using Base = ItemOf<RecipePavise, ItemId::RecipePavise, Target::Passive>;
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
static_assert(sizeof(RecipePavise) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePavise), "RecipePavise must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipePirateHat : public ItemOf<RecipePirateHat, ItemId::RecipePirateHat, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipePirateHat;
    using Base = ItemOf<RecipePirateHat, ItemId::RecipePirateHat, Target::Passive>;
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
static_assert(sizeof(RecipePirateHat) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipePirateHat), "RecipePirateHat must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeQuickeningCharm : public ItemOf<RecipeQuickeningCharm, ItemId::RecipeQuickeningCharm, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeQuickeningCharm;
    using Base = ItemOf<RecipeQuickeningCharm, ItemId::RecipeQuickeningCharm, Target::Passive>;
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
static_assert(sizeof(RecipeQuickeningCharm) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeQuickeningCharm), "RecipeQuickeningCharm must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeQuicksilverAmulet : public ItemOf<RecipeQuicksilverAmulet, ItemId::RecipeQuicksilverAmulet, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeQuicksilverAmulet;
    using Base = ItemOf<RecipeQuicksilverAmulet, ItemId::RecipeQuicksilverAmulet, Target::Passive>;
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
static_assert(sizeof(RecipeQuicksilverAmulet) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeQuicksilverAmulet), "RecipeQuicksilverAmulet must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSeerStone : public ItemOf<RecipeSeerStone, ItemId::RecipeSeerStone, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSeerStone;
    using Base = ItemOf<RecipeSeerStone, ItemId::RecipeSeerStone, Target::Passive>;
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
static_assert(sizeof(RecipeSeerStone) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSeerStone), "RecipeSeerStone must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSilverEdge : public ItemOf<RecipeSilverEdge, ItemId::RecipeSilverEdge, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSilverEdge;
    using Base = ItemOf<RecipeSilverEdge, ItemId::RecipeSilverEdge, Target::Passive>;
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
static_assert(sizeof(RecipeSilverEdge) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSilverEdge), "RecipeSilverEdge must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSolarCrest : public ItemOf<RecipeSolarCrest, ItemId::RecipeSolarCrest, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSolarCrest;
    using Base = ItemOf<RecipeSolarCrest, ItemId::RecipeSolarCrest, Target::Passive>;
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
static_assert(sizeof(RecipeSolarCrest) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSolarCrest), "RecipeSolarCrest must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSpecialistsArray : public ItemOf<RecipeSpecialistsArray, ItemId::RecipeSpecialistsArray, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSpecialistsArray;
    using Base = ItemOf<RecipeSpecialistsArray, ItemId::RecipeSpecialistsArray, Target::Passive>;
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
static_assert(sizeof(RecipeSpecialistsArray) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSpecialistsArray), "RecipeSpecialistsArray must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeStarforge : public ItemOf<RecipeStarforge, ItemId::RecipeStarforge, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeStarforge;
    using Base = ItemOf<RecipeStarforge, ItemId::RecipeStarforge, Target::Passive>;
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
static_assert(sizeof(RecipeStarforge) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeStarforge), "RecipeStarforge must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeSwiftBlink : public ItemOf<RecipeSwiftBlink, ItemId::RecipeSwiftBlink, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeSwiftBlink;
    using Base = ItemOf<RecipeSwiftBlink, ItemId::RecipeSwiftBlink, Target::Passive>;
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
static_assert(sizeof(RecipeSwiftBlink) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeSwiftBlink), "RecipeSwiftBlink must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTheLeveller : public ItemOf<RecipeTheLeveller, ItemId::RecipeTheLeveller, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTheLeveller;
    using Base = ItemOf<RecipeTheLeveller, ItemId::RecipeTheLeveller, Target::Passive>;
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
static_assert(sizeof(RecipeTheLeveller) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTheLeveller), "RecipeTheLeveller must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTranquilBoots2 : public ItemOf<RecipeTranquilBoots2, ItemId::RecipeTranquilBoots2, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTranquilBoots2;
    using Base = ItemOf<RecipeTranquilBoots2, ItemId::RecipeTranquilBoots2, Target::Passive>;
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
static_assert(sizeof(RecipeTranquilBoots2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTranquilBoots2), "RecipeTranquilBoots2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTrident : public ItemOf<RecipeTrident, ItemId::RecipeTrident, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTrident;
    using Base = ItemOf<RecipeTrident, ItemId::RecipeTrident, Target::Passive>;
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
static_assert(sizeof(RecipeTrident) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTrident), "RecipeTrident must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeTrustyShovel : public ItemOf<RecipeTrustyShovel, ItemId::RecipeTrustyShovel, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeTrustyShovel;
    using Base = ItemOf<RecipeTrustyShovel, ItemId::RecipeTrustyShovel, Target::Passive>;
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
static_assert(sizeof(RecipeTrustyShovel) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeTrustyShovel), "RecipeTrustyShovel must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeVermillionRobe : public ItemOf<RecipeVermillionRobe, ItemId::RecipeVermillionRobe, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeVermillionRobe;
    using Base = ItemOf<RecipeVermillionRobe, ItemId::RecipeVermillionRobe, Target::Passive>;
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
static_assert(sizeof(RecipeVermillionRobe) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeVermillionRobe), "RecipeVermillionRobe must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeWardDispenser : public ItemOf<RecipeWardDispenser, ItemId::RecipeWardDispenser, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeWardDispenser;
    using Base = ItemOf<RecipeWardDispenser, ItemId::RecipeWardDispenser, Target::Passive>;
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
static_assert(sizeof(RecipeWardDispenser) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeWardDispenser), "RecipeWardDispenser must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeWoodlandStriders : public ItemOf<RecipeWoodlandStriders, ItemId::RecipeWoodlandStriders, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RecipeWoodlandStriders;
    using Base = ItemOf<RecipeWoodlandStriders, ItemId::RecipeWoodlandStriders, Target::Passive>;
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
static_assert(sizeof(RecipeWoodlandStriders) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeWoodlandStriders), "RecipeWoodlandStriders must stay a CPassiveItem-sized trivially copyable wrapper");

class RefresherOrbShard : public ItemOf<RefresherOrbShard, ItemId::RefresherOrbShard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::RefresherOrbShard;
    using Base = ItemOf<RefresherOrbShard, ItemId::RefresherOrbShard, Target::Passive>;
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
static_assert(sizeof(RefresherOrbShard) == sizeof(CPassiveItem) && __is_trivially_copyable(RefresherOrbShard), "RefresherOrbShard must stay a CPassiveItem-sized trivially copyable wrapper");

class RiftshadowPrism : public ItemOf<RiftshadowPrism, ItemId::RiftshadowPrism, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::RiftshadowPrism;
    using Base = ItemOf<RiftshadowPrism, ItemId::RiftshadowPrism, Target::NoTarget>;
    using Base::Base;
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Health HealthCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthCost, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCost, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RiftshadowPrism) == sizeof(CNoTargetItem) && __is_trivially_copyable(RiftshadowPrism), "RiftshadowPrism must stay a CNoTargetItem-sized trivially copyable wrapper");

class SentryWard : public ItemOf<SentryWard, ItemId::SentryWard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SentryWard;
    using Base = ItemOf<SentryWard, ItemId::SentryWard, Target::Passive>;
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
static_assert(sizeof(SentryWard) == sizeof(CPassiveItem) && __is_trivially_copyable(SentryWard), "SentryWard must stay a CPassiveItem-sized trivially copyable wrapper");

class Spellslinger : public ItemOf<Spellslinger, ItemId::Spellslinger, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Spellslinger;
    using Base = ItemOf<Spellslinger, ItemId::Spellslinger, Target::Passive>;
    using Base::Base;
    float ManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float RestoreTickrate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestoreTickrate, lvl); }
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
static_assert(sizeof(Spellslinger) == sizeof(CPassiveItem) && __is_trivially_copyable(Spellslinger), "Spellslinger must stay a CPassiveItem-sized trivially copyable wrapper");

class SuperArcaneBlink : public ItemOf<SuperArcaneBlink, ItemId::SuperArcaneBlink, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SuperArcaneBlink;
    using Base = ItemOf<SuperArcaneBlink, ItemId::SuperArcaneBlink, Target::Passive>;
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
static_assert(sizeof(SuperArcaneBlink) == sizeof(CPassiveItem) && __is_trivially_copyable(SuperArcaneBlink), "SuperArcaneBlink must stay a CPassiveItem-sized trivially copyable wrapper");

class SuperBlinkDagger : public ItemOf<SuperBlinkDagger, ItemId::SuperBlinkDagger, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SuperBlinkDagger;
    using Base = ItemOf<SuperBlinkDagger, ItemId::SuperBlinkDagger, Target::Passive>;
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
static_assert(sizeof(SuperBlinkDagger) == sizeof(CPassiveItem) && __is_trivially_copyable(SuperBlinkDagger), "SuperBlinkDagger must stay a CPassiveItem-sized trivially copyable wrapper");

class SuperOverwhelmingBlink : public ItemOf<SuperOverwhelmingBlink, ItemId::SuperOverwhelmingBlink, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SuperOverwhelmingBlink;
    using Base = ItemOf<SuperOverwhelmingBlink, ItemId::SuperOverwhelmingBlink, Target::Passive>;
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
static_assert(sizeof(SuperOverwhelmingBlink) == sizeof(CPassiveItem) && __is_trivially_copyable(SuperOverwhelmingBlink), "SuperOverwhelmingBlink must stay a CPassiveItem-sized trivially copyable wrapper");

class SuperSwiftBlink : public ItemOf<SuperSwiftBlink, ItemId::SuperSwiftBlink, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::SuperSwiftBlink;
    using Base = ItemOf<SuperSwiftBlink, ItemId::SuperSwiftBlink, Target::Passive>;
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
static_assert(sizeof(SuperSwiftBlink) == sizeof(CPassiveItem) && __is_trivially_copyable(SuperSwiftBlink), "SuperSwiftBlink must stay a CPassiveItem-sized trivially copyable wrapper");

class TidehunterFish : public ItemOf<TidehunterFish, ItemId::TidehunterFish, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::TidehunterFish;
    using Base = ItemOf<TidehunterFish, ItemId::TidehunterFish, Target::NoTarget>;
    using Base::Base;
    Handle PickupOwner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPickupOwner); } // m_hPickupOwner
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
static_assert(sizeof(TidehunterFish) == sizeof(CNoTargetItem) && __is_trivially_copyable(TidehunterFish), "TidehunterFish must stay a CNoTargetItem-sized trivially copyable wrapper");

class TombstoneDrop : public ItemOf<TombstoneDrop, ItemId::TombstoneDrop, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::TombstoneDrop;
    using Base = ItemOf<TombstoneDrop, ItemId::TombstoneDrop, Target::Passive>;
    using Base::Base;
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTempViewer); } // m_iTempViewer
    int32_t Team() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTeam); } // m_iTeam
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
static_assert(sizeof(TombstoneDrop) == sizeof(CPassiveItem) && __is_trivially_copyable(TombstoneDrop), "TombstoneDrop must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
