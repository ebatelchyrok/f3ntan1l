#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/item_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

class BlinkDagger : public ItemOf<BlinkDagger, ItemId::Blink, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Blink;
    using Base = ItemOf<BlinkDagger, ItemId::Blink, Target::Point>;
    using Base::Base;
    Distance MaxBlinkRange() const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange); }
    Distance ClampRange() const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp); }
    Duration DamageCooldown() const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown); }

    bool BlinkTowards(WorldPos target) const noexcept {
        if (!CanCast()) return false;
        CNPC owner = Owner();
        if (!owner) return false;
        WorldPos cur = owner.Pos().ValueOr(Vector{});
        float max_r = MaxBlinkRange().units;
        if (max_r <= 0.0f) max_r = 1200.0f;
        float clamp_r = ClampRange().units;
        if (clamp_r <= 0.0f) clamp_r = 960.0f;
        float dist = cur.Dist2D(target);
        WorldPos dest = target;
        if (dist > max_r && dist > 1.0f) {
            float k = clamp_r / dist;
            dest = WorldPos{cur.x + (target.x - cur.x) * k, cur.y + (target.y - cur.y) * k, target.z};
        }
        CastAt(dest);
        return true;
    }
    [[deprecated("Use MaxBlinkRange()")]] Distance BlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    [[deprecated("Use DamageCooldown()")]] Duration BlinkDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }
    [[deprecated("Use ClampRange()")]] Distance BlinkRangeClamp(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BlinkDagger) == sizeof(CTargetedPointItem) && __is_trivially_copyable(BlinkDagger), "BlinkDagger must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Sheepstick : public ItemOf<Sheepstick, ItemId::Sheepstick, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Sheepstick;
    using Base = ItemOf<Sheepstick, ItemId::Sheepstick, Target::Unit>;
    using Base::Base;
    Duration HexDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::SheepDuration); }
    float TargetMoveSpeed() const noexcept { return ReadSpecial<float>(SpecialKey::SheepMovementSpeed); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    [[deprecated("Use HexDuration()")]] Duration SheepDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SheepDuration, lvl); }
    [[deprecated("Use TargetMoveSpeed()")]] float SheepMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SheepMovementSpeed, lvl); }
    Distance UpgradeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::UpgradeRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::UpgradeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SheepDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Sheepstick) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Sheepstick), "Sheepstick must stay a CTargetedUnitItem-sized trivially copyable wrapper");

using ScytheOfVyse = Sheepstick;

class Bottle : public ItemOf<Bottle, ItemId::Bottle, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Bottle;
    using Base = ItemOf<Bottle, ItemId::Bottle, Target::NoTarget>;
    using Base::Base;
    Mana ManaPerCharge() const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore); }
    Health HealthPerCharge() const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore); }

    Enum::RuneType StoredRune() const noexcept {
        int32_t r = ReadField<int32_t>(schema::FieldId::m_iStoredRuneType, -1);
        return r >= 0 ? static_cast<Enum::RuneType>(r) : Enum::RuneType::Invalid;
    }
    bool HasRune() const noexcept { return StoredRune() != Enum::RuneType::Invalid; }
    int32_t StoredRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStoredRuneType); } // m_iStoredRuneType
    float StoredRuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneTime); } // m_fStoredRuneTime
    float StoredRuneSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneSpawnTime); } // m_fStoredRuneSpawnTime
    [[deprecated("Use HealthPerCharge()")]] Health HealthRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore, lvl); }
    Duration RuneExpireTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RuneExpireTime, lvl); }
    Duration RestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RestoreTime, lvl); }
    [[deprecated("Use ManaPerCharge()")]] Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    float HealthRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestorePct, lvl); }
    float ManaRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRestorePct, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Damage BreakOnHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BreakOnHeroDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakOnHeroDamage, lvl); }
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
static_assert(sizeof(Bottle) == sizeof(CNoTargetItem) && __is_trivially_copyable(Bottle), "Bottle must stay a CNoTargetItem-sized trivially copyable wrapper");

class PowerTreads : public ItemOf<PowerTreads, ItemId::PowerTreads, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::PowerTreads;
    using Base = ItemOf<PowerTreads, ItemId::PowerTreads, Target::NoTarget>;
    using Base::Base;

    Enum::Attribute ActiveAttribute() const noexcept {
        int32_t s = ReadField<int32_t>(schema::FieldId::m_iStat, 0);
        return static_cast<Enum::Attribute>(s);
    }
    Task<void> SwitchTo(Enum::Attribute desired) const noexcept {
        for (int i = 0; i < 3 && ActiveAttribute() != desired; ++i) {
            if (CanTrigger()) Trigger();
            co_await WaitTicks{1};
        }
    }
    int32_t Stat() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStat); } // m_iStat
    float BonusMovementSpeedRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedRanged, lvl); }
    float BonusMovementSpeedMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedMelee, lvl); }
    float BonusStat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStat, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(PowerTreads) == sizeof(CNoTargetItem) && __is_trivially_copyable(PowerTreads), "PowerTreads must stay a CNoTargetItem-sized trivially copyable wrapper");

class SoulRing : public ItemOf<SoulRing, ItemId::SoulRing, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::SoulRing;
    using Base = ItemOf<SoulRing, ItemId::SoulRing, Target::NoTarget>;
    using Base::Base;
    Health HealthSacrifice(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthSacrifice, lvl); }
    Mana ManaGain(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaGain, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthSacrifice, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SoulRing) == sizeof(CNoTargetItem) && __is_trivially_copyable(SoulRing), "SoulRing must stay a CNoTargetItem-sized trivially copyable wrapper");

class ArcaneBoots : public ItemOf<ArcaneBoots, ItemId::ArcaneBoots, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::ArcaneBoots;
    using Base = ItemOf<ArcaneBoots, ItemId::ArcaneBoots, Target::NoTarget>;
    using Base::Base;
    Mana ManaPerCast() const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore); }
    float ReplenishAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplenishAmount, lvl); }
    Distance ReplenishRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ReplenishRadius, lvl); }
    float BonusMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovement, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float AuraManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraManaRegen, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ReplenishRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ArcaneBoots) == sizeof(CNoTargetItem) && __is_trivially_copyable(ArcaneBoots), "ArcaneBoots must stay a CNoTargetItem-sized trivially copyable wrapper");

class PhaseBoots : public ItemOf<PhaseBoots, ItemId::PhaseBoots, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::PhaseBoots;
    using Base = ItemOf<PhaseBoots, ItemId::PhaseBoots, Target::NoTarget>;
    using Base::Base;
    float BonusMovementSpeedRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedRanged, lvl); }
    float BonusMovementSpeedMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedMelee, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float PhaseMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhaseMovementSpeed, lvl); }
    float PhaseMovementSpeedRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhaseMovementSpeedRange, lvl); }
    Duration PhaseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PhaseDuration, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PhaseDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhaseBoots) == sizeof(CNoTargetItem) && __is_trivially_copyable(PhaseBoots), "PhaseBoots must stay a CNoTargetItem-sized trivially copyable wrapper");

class BlackKingBar : public ItemOf<BlackKingBar, ItemId::BlackKingBar, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::BlackKingBar;
    using Base = ItemOf<BlackKingBar, ItemId::BlackKingBar, Target::NoTarget>;
    using Base::Base;
    Duration AvatarDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    bool Active() const noexcept { return ReadField<bool>(schema::FieldId::m_bActive); } // m_bActive
    [[deprecated("Use AvatarDuration()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float SpellReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellReduce, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(BlackKingBar) == sizeof(CNoTargetItem) && __is_trivially_copyable(BlackKingBar), "BlackKingBar must stay a CNoTargetItem-sized trivially copyable wrapper");

class ForceStaff : public ItemOf<ForceStaff, ItemId::ForceStaff, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::ForceStaff;
    using Base = ItemOf<ForceStaff, ItemId::ForceStaff, Target::Unit>;
    using Base::Base;
    Distance PushDistance() const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength); }
    [[deprecated("Use PushDistance()")]] Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Distance EnemyCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EnemyCastRange, lvl); }
    float PushTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PushTime, lvl); }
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
static_assert(sizeof(ForceStaff) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(ForceStaff), "ForceStaff must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HurricanePike : public ItemOf<HurricanePike, ItemId::HurricanePike, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::HurricanePike;
    using Base = ItemOf<HurricanePike, ItemId::HurricanePike, Target::Unit>;
    using Base::Base;
    Distance PushDistance() const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength); }
    [[deprecated("Use PushDistance()")]] Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    Distance BaseAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAttackRange, lvl); }
    Distance EnemyLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EnemyLength, lvl); }
    Duration RangeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RangeDuration, lvl); }
    Distance CastRangeEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeEnemy, lvl); }
    float MaxAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttacks, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float PushTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PushTime, lvl); }
    Duration DizzyDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DizzyDuration, lvl); }
    float DizzyDistancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DizzyDistancePct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RangeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HurricanePike) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HurricanePike), "HurricanePike must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class EulsScepter : public ItemOf<EulsScepter, ItemId::EulsScepter, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::EulsScepter;
    using Base = ItemOf<EulsScepter, ItemId::EulsScepter, Target::Unit>;
    using Base::Base;
    Duration CycloneDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    Duration CycloneDurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CycloneDuration, lvl); }
    [[deprecated("Use CycloneDurationValue()")]] Duration Special_CycloneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CycloneDuration, lvl); }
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
static_assert(sizeof(EulsScepter) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(EulsScepter), "EulsScepter must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class WindWaker : public ItemOf<WindWaker, ItemId::WindWaker, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::WindWaker;
    using Base = ItemOf<WindWaker, ItemId::WindWaker, Target::Unit>;
    using Base::Base;
    Duration CycloneDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Duration CycloneDurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CycloneDuration, lvl); }
    [[deprecated("Use CycloneDurationValue()")]] Duration Special_CycloneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CycloneDuration, lvl); }
    float TooltipDropDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDropDamage, lvl); }
    float TornadoSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TornadoSpeed, lvl); }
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
static_assert(sizeof(WindWaker) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(WindWaker), "WindWaker must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class LotusOrb : public ItemOf<LotusOrb, ItemId::LotusOrb, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::LotusOrb;
    using Base = ItemOf<LotusOrb, ItemId::LotusOrb, Target::Unit>;
    using Base::Base;
    Duration ShellDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    Duration ActiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LotusOrb) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(LotusOrb), "LotusOrb must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Orchid : public ItemOf<Orchid, ItemId::Orchid, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Orchid;
    using Base = ItemOf<Orchid, ItemId::Orchid, Target::Unit>;
    using Base::Base;
    Duration SilenceDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SilenceDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SilenceDamagePercent, lvl); }
    Duration SilenceDurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    [[deprecated("Use SilenceDurationValue()")]] Duration Special_SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Orchid) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Orchid), "Orchid must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Bloodthorn : public ItemOf<Bloodthorn, ItemId::Bloodthorn, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Bloodthorn;
    using Base = ItemOf<Bloodthorn, ItemId::Bloodthorn, Target::Unit>;
    using Base::Base;
    Duration SilenceDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Duration SilenceDurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    [[deprecated("Use SilenceDurationValue()")]] Duration Special_SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    float SilenceDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SilenceDamagePercent, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    [[deprecated("Use SilenceDuration()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SpellAmpDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDebuff, lvl); }
    Damage ProcDamageHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ProcDamageHeroes, lvl); }
    Damage ProcDamageCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ProcDamageCreeps, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SilenceDamagePercent, lvl); }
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
static_assert(sizeof(Bloodthorn) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Bloodthorn), "Bloodthorn must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class AbyssalBlade : public ItemOf<AbyssalBlade, ItemId::AbyssalBlade, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::AbyssalBlade;
    using Base = ItemOf<AbyssalBlade, ItemId::AbyssalBlade, Target::Unit>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    Distance BaseAttackRangeMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAttackRangeMelee, lvl); }
    float BashChanceMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashChanceMelee, lvl); }
    float BashChanceRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashChanceRanged, lvl); }
    Duration BashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    Duration BashCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashCooldown, lvl); }
    float BonusChanceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChanceDamage, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalBlade) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(AbyssalBlade), "AbyssalBlade must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ShivasGuard : public ItemOf<ShivasGuard, ItemId::ShivasGuard, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::ShivasGuard;
    using Base = ItemOf<ShivasGuard, ItemId::ShivasGuard, Target::NoTarget>;
    using Base::Base;
    Distance BlastRadius() const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }
    Damage BlastDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BlastDamage, lvl); }
    Distance BlastRadiusValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastRadius, lvl); }
    [[deprecated("Use BlastRadiusValue()")]] Distance Special_BlastRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastRadius, lvl); }
    float BlastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastSpeed, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Distance BonusAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoe, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float AuraAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraAttackSpeed, lvl); }
    float BlastMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastMovementSpeed, lvl); }
    Duration BlastDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlastDebuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlastDebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShivasGuard) == sizeof(CNoTargetItem) && __is_trivially_copyable(ShivasGuard), "ShivasGuard must stay a CNoTargetItem-sized trivially copyable wrapper");

class Dagon : public ItemOf<Dagon, ItemId::Dagon, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Dagon;
    using Base = ItemOf<Dagon, ItemId::Dagon, Target::Unit>;
    using Base::Base;
    Damage BurstDamage() const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage); }
    [[deprecated("Use BurstDamage()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(Dagon) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Dagon), "Dagon must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Dagon5 : public ItemOf<Dagon5, ItemId::Dagon5, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Dagon5;
    using Base = ItemOf<Dagon5, ItemId::Dagon5, Target::Unit>;
    using Base::Base;
    Damage BurstDamage() const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    [[deprecated("Use BurstDamage()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(Dagon5) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Dagon5), "Dagon5 must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class EtherealBlade : public ItemOf<EtherealBlade, ItemId::EtherealBlade, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::EtherealBlade;
    using Base = ItemOf<EtherealBlade, ItemId::EtherealBlade, Target::Unit>;
    using Base::Base;
    Duration EtherDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage BlastDamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BlastDamageBase, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BlastMovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastMovementSlow, lvl); }
    [[deprecated("Use EtherDuration()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BlastStatMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastStatMultiplier, lvl); }
    Duration DurationAlly(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationAlly, lvl); }
    Damage EtherealDamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EtherealDamageBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastDamageBase, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastMovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EtherealBlade) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(EtherealBlade), "EtherealBlade must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class GlimmerCape : public ItemOf<GlimmerCape, ItemId::GlimmerCape, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::GlimmerCape;
    using Base = ItemOf<GlimmerCape, ItemId::GlimmerCape, Target::Unit>;
    using Base::Base;
    Damage BarrierAmount() const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb); }
    Duration InitialFadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialFadeDelay, lvl); }
    Duration SecondaryFadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondaryFadeDelay, lvl); }
    float ActiveMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveMovementSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMagicalArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicalArmor, lvl); }
    float BarrierBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierBlock, lvl); }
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
static_assert(sizeof(GlimmerCape) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(GlimmerCape), "GlimmerCape must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class MantaStyle : public ItemOf<MantaStyle, ItemId::MantaStyle, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MantaStyle;
    using Base = ItemOf<MantaStyle, ItemId::MantaStyle, Target::NoTarget>;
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
static_assert(sizeof(MantaStyle) == sizeof(CNoTargetItem) && __is_trivially_copyable(MantaStyle), "MantaStyle must stay a CNoTargetItem-sized trivially copyable wrapper");

class LinkensSphere : public ItemOf<LinkensSphere, ItemId::LinkensSphere, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::LinkensSphere;
    using Base = ItemOf<LinkensSphere, ItemId::LinkensSphere, Target::Unit>;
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
static_assert(sizeof(LinkensSphere) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(LinkensSphere), "LinkensSphere must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class MagicWand : public ItemOf<MagicWand, ItemId::MagicWand, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MagicWand;
    using Base = ItemOf<MagicWand, ItemId::MagicWand, Target::NoTarget>;
    using Base::Base;
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Distance ChargeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChargeRadius, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float RestorePerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorePerCharge, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChargeRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagicWand) == sizeof(CNoTargetItem) && __is_trivially_copyable(MagicWand), "MagicWand must stay a CNoTargetItem-sized trivially copyable wrapper");

class MagicStick : public ItemOf<MagicStick, ItemId::MagicStick, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::MagicStick;
    using Base = ItemOf<MagicStick, ItemId::MagicStick, Target::NoTarget>;
    using Base::Base;
    float RestorePerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorePerCharge, lvl); }
    Distance ChargeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChargeRadius, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChargeRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagicStick) == sizeof(CNoTargetItem) && __is_trivially_copyable(MagicStick), "MagicStick must stay a CNoTargetItem-sized trivially copyable wrapper");

class Pipe : public ItemOf<Pipe, ItemId::Pipe, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Pipe;
    using Base = ItemOf<Pipe, ItemId::Pipe, Target::NoTarget>;
    using Base::Base;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    float AddNostackDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AddNostackDebuff, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    float MagicResistanceAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistanceAura, lvl); }
    float BarrierBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierBlock, lvl); }
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Distance BarrierRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BarrierRadius, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BarrierBlockCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierBlockCreep, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Pipe) == sizeof(CNoTargetItem) && __is_trivially_copyable(Pipe), "Pipe must stay a CNoTargetItem-sized trivially copyable wrapper");

class CrimsonGuard : public ItemOf<CrimsonGuard, ItemId::CrimsonGuard, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::CrimsonGuard;
    using Base = ItemOf<CrimsonGuard, ItemId::CrimsonGuard, Target::NoTarget>;
    using Base::Base;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BlockDamageMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageMelee, lvl); }
    float BlockDamageRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageRanged, lvl); }
    float BlockChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockChance, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance BonusAoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoeRadius, lvl); }
    float BlockDamageActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageActive, lvl); }
    float BlockChanceActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockChanceActive, lvl); }
    float BlockPenaltyRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockPenaltyRanged, lvl); }
    float MaxHpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHpPct, lvl); }
    float AddNostackDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AddNostackDebuff, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float BonusAoeArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAoeArmor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockDamageMelee, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrimsonGuard) == sizeof(CNoTargetItem) && __is_trivially_copyable(CrimsonGuard), "CrimsonGuard must stay a CNoTargetItem-sized trivially copyable wrapper");

class Mekansm : public ItemOf<Mekansm, ItemId::Mekansm, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Mekansm;
    using Base = ItemOf<Mekansm, ItemId::Mekansm, Target::NoTarget>;
    using Base::Base;
    Health HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAmount, lvl); }
    Distance HealRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealRadius, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    float AddNostackDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AddNostackDebuff, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Mekansm) == sizeof(CNoTargetItem) && __is_trivially_copyable(Mekansm), "Mekansm must stay a CNoTargetItem-sized trivially copyable wrapper");

class GuardianGreaves : public ItemOf<GuardianGreaves, ItemId::GuardianGreaves, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::GuardianGreaves;
    using Base = ItemOf<GuardianGreaves, ItemId::GuardianGreaves, Target::NoTarget>;
    using Base::Base;
    Mana ReplenishMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ReplenishMana, lvl); }
    Health ReplenishHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::ReplenishHealth, lvl); }
    Distance ReplenishRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ReplenishRadius, lvl); }
    float BonusMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovement, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    float AuraManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraManaRegen, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float MaxHealthPctHealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthPctHealAmount, lvl); }
    float AddNostackDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AddNostackDebuff, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplenishHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ReplenishRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GuardianGreaves) == sizeof(CNoTargetItem) && __is_trivially_copyable(GuardianGreaves), "GuardianGreaves must stay a CNoTargetItem-sized trivially copyable wrapper");

class RodOfAtos : public ItemOf<RodOfAtos, ItemId::RodOfAtos, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::RodOfAtos;
    using Base = ItemOf<RodOfAtos, ItemId::RodOfAtos, Target::Unit>;
    using Base::Base;
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Health BonusHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHp, lvl); }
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
static_assert(sizeof(RodOfAtos) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(RodOfAtos), "RodOfAtos must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Gleipnir : public ItemOf<Gleipnir, ItemId::Gleipnir, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Gleipnir;
    using Base = ItemOf<Gleipnir, ItemId::Gleipnir, Target::Point>;
    using Base::Base;
    Distance RootRadius() const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }
    Distance ChainRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainRadius, lvl); }
    Health BonusHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHp, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Distance BonusAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoe, lvl); }
    [[deprecated("Use RootRadius()")]] Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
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
static_assert(sizeof(Gleipnir) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Gleipnir), "Gleipnir must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Nullifier : public ItemOf<Nullifier, ItemId::Nullifier, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Nullifier;
    using Base = ItemOf<Nullifier, ItemId::Nullifier, Target::Unit>;
    using Base::Base;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    Duration MuteDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MuteDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    float KnockbackReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackReduction, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MuteDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Nullifier) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Nullifier), "Nullifier must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class ShadowBlade : public ItemOf<ShadowBlade, ItemId::ShadowBlade, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::ShadowBlade;
    using Base = ItemOf<ShadowBlade, ItemId::ShadowBlade, Target::NoTarget>;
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
static_assert(sizeof(ShadowBlade) == sizeof(CNoTargetItem) && __is_trivially_copyable(ShadowBlade), "ShadowBlade must stay a CNoTargetItem-sized trivially copyable wrapper");

class SilverEdge : public ItemOf<SilverEdge, ItemId::SilverEdge, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::SilverEdge;
    using Base = ItemOf<SilverEdge, ItemId::SilverEdge, Target::NoTarget>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Duration WindwalkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WindwalkDuration, lvl); }
    float WindwalkMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WindwalkMovementSpeed, lvl); }
    Duration WindwalkFadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WindwalkFadeTime, lvl); }
    Damage WindwalkBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WindwalkBonusDamage, lvl); }
    Duration BackstabDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BackstabDuration, lvl); }
    float MaxMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMovementSpeed, lvl); }
    Distance VisibilityRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisibilityRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisibilityRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WindwalkDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SilverEdge) == sizeof(CNoTargetItem) && __is_trivially_copyable(SilverEdge), "SilverEdge must stay a CNoTargetItem-sized trivially copyable wrapper");

class Aegis : public ItemOf<Aegis, ItemId::Aegis, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Aegis;
    using Base = ItemOf<Aegis, ItemId::Aegis, Target::Passive>;
    using Base::Base;
    int32_t KillerTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iKillerTeam); } // m_iKillerTeam
    float EquipTime() const noexcept { return ReadField<float>(schema::FieldId::m_fEquipTime); } // m_fEquipTime
    Duration ReincarnateTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReincarnateTime, lvl); }
    float DisappearTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DisappearTime, lvl); }
    float DisappearTimeMinutesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DisappearTimeMinutesTooltip, lvl); }
    float DisappearTimeTurbo(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DisappearTimeTurbo, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Aegis) == sizeof(CPassiveItem) && __is_trivially_copyable(Aegis), "Aegis must stay a CPassiveItem-sized trivially copyable wrapper");

class AeonDisk : public ItemOf<AeonDisk, ItemId::AeonDisk, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AeonDisk;
    using Base = ItemOf<AeonDisk, ItemId::AeonDisk, Target::Passive>;
    using Base::Base;
    int32_t Uses() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nUses); } // m_nUses
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float HealthThresholdPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThresholdPct, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration CooldownDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownDuration, lvl); }
    Duration InitialCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AeonDisk) == sizeof(CPassiveItem) && __is_trivially_copyable(AeonDisk), "AeonDisk must stay a CPassiveItem-sized trivially copyable wrapper");

class AetherLens : public ItemOf<AetherLens, ItemId::AetherLens, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AetherLens;
    using Base = ItemOf<AetherLens, ItemId::AetherLens, Target::Passive>;
    using Base::Base;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AetherLens) == sizeof(CPassiveItem) && __is_trivially_copyable(AetherLens), "AetherLens must stay a CPassiveItem-sized trivially copyable wrapper");

class AetherialHalo : public ItemOf<AetherialHalo, ItemId::AetherialHalo, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AetherialHalo;
    using Base = ItemOf<AetherialHalo, ItemId::AetherialHalo, Target::Passive>;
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
static_assert(sizeof(AetherialHalo) == sizeof(CPassiveItem) && __is_trivially_copyable(AetherialHalo), "AetherialHalo must stay a CPassiveItem-sized trivially copyable wrapper");

class AghanimsShard : public ItemOf<AghanimsShard, ItemId::AghanimsShard, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AghanimsShard;
    using Base = ItemOf<AghanimsShard, ItemId::AghanimsShard, Target::Passive>;
    using Base::Base;
    bool HasMultipleOptions() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasMultipleOptions); } // m_bHasMultipleOptions
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AghanimsShard) == sizeof(CPassiveItem) && __is_trivially_copyable(AghanimsShard), "AghanimsShard must stay a CPassiveItem-sized trivially copyable wrapper");

class AghanimsShardRoshan : public ItemOf<AghanimsShardRoshan, ItemId::AghanimsShardRoshan, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::AghanimsShardRoshan;
    using Base = ItemOf<AghanimsShardRoshan, ItemId::AghanimsShardRoshan, Target::NoTarget>;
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
static_assert(sizeof(AghanimsShardRoshan) == sizeof(CNoTargetItem) && __is_trivially_copyable(AghanimsShardRoshan), "AghanimsShardRoshan must stay a CNoTargetItem-sized trivially copyable wrapper");

class AncientGuardian : public ItemOf<AncientGuardian, ItemId::AncientGuardian, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AncientGuardian;
    using Base = ItemOf<AncientGuardian, ItemId::AncientGuardian, Target::Passive>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage ExtraBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExtraBonusDamage, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraBonusDamage, lvl); }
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
static_assert(sizeof(AncientGuardian) == sizeof(CPassiveItem) && __is_trivially_copyable(AncientGuardian), "AncientGuardian must stay a CPassiveItem-sized trivially copyable wrapper");

class AncientJanggo : public ItemOf<AncientJanggo, ItemId::AncientJanggo, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::AncientJanggo;
    using Base = ItemOf<AncientJanggo, ItemId::AncientJanggo, Target::NoTarget>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float AuraMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraMovementSpeed, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    float BonusStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStr, lvl); }
    float BonusInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusInt, lvl); }
    float BonusAttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeedPct, lvl); }
    float BonusMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ChargesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargesTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientJanggo) == sizeof(CNoTargetItem) && __is_trivially_copyable(AncientJanggo), "AncientJanggo must stay a CNoTargetItem-sized trivially copyable wrapper");

class AncientPerseverance : public ItemOf<AncientPerseverance, ItemId::AncientPerseverance, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AncientPerseverance;
    using Base = ItemOf<AncientPerseverance, ItemId::AncientPerseverance, Target::Passive>;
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
static_assert(sizeof(AncientPerseverance) == sizeof(CPassiveItem) && __is_trivially_copyable(AncientPerseverance), "AncientPerseverance must stay a CPassiveItem-sized trivially copyable wrapper");

class AngelsDemise : public ItemOf<AngelsDemise, ItemId::AngelsDemise, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AngelsDemise;
    using Base = ItemOf<AngelsDemise, ItemId::AngelsDemise, Target::Passive>;
    using Base::Base;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Damage BonusSpellDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusSpellDamage, lvl); }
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
static_assert(sizeof(AngelsDemise) == sizeof(CPassiveItem) && __is_trivially_copyable(AngelsDemise), "AngelsDemise must stay a CPassiveItem-sized trivially copyable wrapper");

class Apex : public ItemOf<Apex, ItemId::Apex, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Apex;
    using Base = ItemOf<Apex, ItemId::Apex, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(Apex) == sizeof(CPassiveItem) && __is_trivially_copyable(Apex), "Apex must stay a CPassiveItem-sized trivially copyable wrapper");

class ArcaneBlink : public ItemOf<ArcaneBlink, ItemId::ArcaneBlink, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::ArcaneBlink;
    using Base = ItemOf<ArcaneBlink, ItemId::ArcaneBlink, Target::Point>;
    using Base::Base;
    Mana ManaAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaAmount, lvl); }
    Health HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAmount, lvl); }
    Distance BlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    Duration BlinkDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }
    Distance BlinkRangeClamp(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float DebuffAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffAmp, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ArcaneBlink) == sizeof(CTargetedPointItem) && __is_trivially_copyable(ArcaneBlink), "ArcaneBlink must stay a CTargetedPointItem-sized trivially copyable wrapper");

class ArcaneRing : public ItemOf<ArcaneRing, ItemId::ArcaneRing, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::ArcaneRing;
    using Base = ItemOf<ArcaneRing, ItemId::ArcaneRing, Target::NoTarget>;
    using Base::Base;
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusIntelligence(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntelligence, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float ManaRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRestorePct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ArcaneRing) == sizeof(CNoTargetItem) && __is_trivially_copyable(ArcaneRing), "ArcaneRing must stay a CNoTargetItem-sized trivially copyable wrapper");

class ArcaneScout : public ItemOf<ArcaneScout, ItemId::ArcaneScout, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::ArcaneScout;
    using Base = ItemOf<ArcaneScout, ItemId::ArcaneScout, Target::Passive>;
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
static_assert(sizeof(ArcaneScout) == sizeof(CPassiveItem) && __is_trivially_copyable(ArcaneScout), "ArcaneScout must stay a CPassiveItem-sized trivially copyable wrapper");

class Armlet : public ItemOf<Armlet, ItemId::Armlet, Target::Toggle> {
public:
    static constexpr ItemId kId = ItemId::Armlet;
    using Base = ItemOf<Armlet, ItemId::Armlet, Target::Toggle>;
    using Base::Base;
    float LastActivateTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastActivateTime); } // m_flLastActivateTime
    float LastDeactivateTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastDeactivateTime); } // m_flLastDeactivateTime
    Duration ToggleCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ToggleCooldown, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Damage UnholyBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::UnholyBonusDamage, lvl); }
    float UnholyBonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusStrength, lvl); }
    float UnholyBonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusArmor, lvl); }
    float UnholyBonusSlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyBonusSlowResistance, lvl); }
    float UnholyHealthDrainPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnholyHealthDrainPerSecond, lvl); }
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
static_assert(sizeof(Armlet) == sizeof(CToggleItem) && __is_trivially_copyable(Armlet), "Armlet must stay a CToggleItem-sized trivially copyable wrapper");

class AsceticCap : public ItemOf<AsceticCap, ItemId::AsceticCap, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AsceticCap;
    using Base = ItemOf<AsceticCap, ItemId::AsceticCap, Target::Passive>;
    using Base::Base;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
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
static_assert(sizeof(AsceticCap) == sizeof(CPassiveItem) && __is_trivially_copyable(AsceticCap), "AsceticCap must stay a CPassiveItem-sized trivially copyable wrapper");

class AshLegionShield : public ItemOf<AshLegionShield, ItemId::AshLegionShield, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::AshLegionShield;
    using Base = ItemOf<AshLegionShield, ItemId::AshLegionShield, Target::NoTarget>;
    using Base::Base;
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BlockAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockAmount, lvl); }
    Distance BlockRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlockRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlockRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AshLegionShield) == sizeof(CNoTargetItem) && __is_trivially_copyable(AshLegionShield), "AshLegionShield must stay a CNoTargetItem-sized trivially copyable wrapper");

class AssassinsDagger : public ItemOf<AssassinsDagger, ItemId::AssassinsDagger, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AssassinsDagger;
    using Base = ItemOf<AssassinsDagger, ItemId::AssassinsDagger, Target::Passive>;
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
static_assert(sizeof(AssassinsDagger) == sizeof(CPassiveItem) && __is_trivially_copyable(AssassinsDagger), "AssassinsDagger must stay a CPassiveItem-sized trivially copyable wrapper");

class Assault : public ItemOf<Assault, ItemId::Assault, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Assault;
    using Base = ItemOf<Assault, ItemId::Assault, Target::Passive>;
    using Base::Base;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float AuraAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraAttackSpeed, lvl); }
    float AuraPositiveArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraPositiveArmor, lvl); }
    float AuraNegativeArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraNegativeArmor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Assault) == sizeof(CPassiveItem) && __is_trivially_copyable(Assault), "Assault must stay a CPassiveItem-sized trivially copyable wrapper");

class AvianasFeather : public ItemOf<AvianasFeather, ItemId::AvianasFeather, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::AvianasFeather;
    using Base = ItemOf<AvianasFeather, ItemId::AvianasFeather, Target::Passive>;
    using Base::Base;
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    float FlightThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlightThreshold, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AvianasFeather) == sizeof(CPassiveItem) && __is_trivially_copyable(AvianasFeather), "AvianasFeather must stay a CPassiveItem-sized trivially copyable wrapper");

class Ballista : public ItemOf<Ballista, ItemId::Ballista, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Ballista;
    using Base = ItemOf<Ballista, ItemId::Ballista, Target::Passive>;
    using Base::Base;
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(Ballista) == sizeof(CPassiveItem) && __is_trivially_copyable(Ballista), "Ballista must stay a CPassiveItem-sized trivially copyable wrapper");

class Barricade : public ItemOf<Barricade, ItemId::Barricade, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Barricade;
    using Base = ItemOf<Barricade, ItemId::Barricade, Target::Passive>;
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
static_assert(sizeof(Barricade) == sizeof(CPassiveItem) && __is_trivially_copyable(Barricade), "Barricade must stay a CPassiveItem-sized trivially copyable wrapper");

class Basher : public ItemOf<Basher, ItemId::Basher, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Basher;
    using Base = ItemOf<Basher, ItemId::Basher, Target::Passive>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BashChanceMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashChanceMelee, lvl); }
    float BashChanceRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashChanceRanged, lvl); }
    Duration BashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    Duration BashCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashCooldown, lvl); }
    float BonusChanceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusChanceDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Basher) == sizeof(CPassiveItem) && __is_trivially_copyable(Basher), "Basher must stay a CPassiveItem-sized trivially copyable wrapper");

class BeltOfStrength : public ItemOf<BeltOfStrength, ItemId::BeltOfStrength, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BeltOfStrength;
    using Base = ItemOf<BeltOfStrength, ItemId::BeltOfStrength, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(BeltOfStrength) == sizeof(CPassiveItem) && __is_trivially_copyable(BeltOfStrength), "BeltOfStrength must stay a CPassiveItem-sized trivially copyable wrapper");

class Bfury : public ItemOf<Bfury, ItemId::Bfury, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Bfury;
    using Base = ItemOf<Bfury, ItemId::Bfury, Target::Unit>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float CleaveDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CleaveDamagePercent, lvl); }
    float CleaveDamagePercentCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CleaveDamagePercentCreep, lvl); }
    float QuellingBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuellingBonus, lvl); }
    float QuellingBonusRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuellingBonusRanged, lvl); }
    Distance CleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveStartingWidth, lvl); }
    Distance CleaveEndingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveEndingWidth, lvl); }
    Distance CleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveDistance, lvl); }
    float UpgradedCleaveBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradedCleaveBonus, lvl); }
    Damage UpgradedDamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::UpgradedDamageBonus, lvl); }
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
static_assert(sizeof(Bfury) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Bfury), "Bfury must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class BlackGrimoire : public ItemOf<BlackGrimoire, ItemId::BlackGrimoire, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BlackGrimoire;
    using Base = ItemOf<BlackGrimoire, ItemId::BlackGrimoire, Target::Passive>;
    using Base::Base;
    float XpPerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpPerCharge, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BlackGrimoire) == sizeof(CPassiveItem) && __is_trivially_copyable(BlackGrimoire), "BlackGrimoire must stay a CPassiveItem-sized trivially copyable wrapper");

class BlackPowderBag : public ItemOf<BlackPowderBag, ItemId::BlackPowderBag, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BlackPowderBag;
    using Base = ItemOf<BlackPowderBag, ItemId::BlackPowderBag, Target::Passive>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Duration BlindDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    float BlindPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlindPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BlackPowderBag) == sizeof(CPassiveItem) && __is_trivially_copyable(BlackPowderBag), "BlackPowderBag must stay a CPassiveItem-sized trivially copyable wrapper");

class BladeMail : public ItemOf<BladeMail, ItemId::BladeMail, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::BladeMail;
    using Base = ItemOf<BladeMail, ItemId::BladeMail, Target::NoTarget>;
    using Base::Base;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float PassiveReflectionConstant(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveReflectionConstant, lvl); }
    float PassiveReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveReflectionPct, lvl); }
    float ActiveReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveReflectionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BladeMail) == sizeof(CNoTargetItem) && __is_trivially_copyable(BladeMail), "BladeMail must stay a CNoTargetItem-sized trivially copyable wrapper");

class BladeOfAlacrity : public ItemOf<BladeOfAlacrity, ItemId::BladeOfAlacrity, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BladeOfAlacrity;
    using Base = ItemOf<BladeOfAlacrity, ItemId::BladeOfAlacrity, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(BladeOfAlacrity) == sizeof(CPassiveItem) && __is_trivially_copyable(BladeOfAlacrity), "BladeOfAlacrity must stay a CPassiveItem-sized trivially copyable wrapper");

class BladesOfAttack : public ItemOf<BladesOfAttack, ItemId::BladesOfAttack, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BladesOfAttack;
    using Base = ItemOf<BladesOfAttack, ItemId::BladesOfAttack, Target::Passive>;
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
static_assert(sizeof(BladesOfAttack) == sizeof(CPassiveItem) && __is_trivially_copyable(BladesOfAttack), "BladesOfAttack must stay a CPassiveItem-sized trivially copyable wrapper");

class BlightStone : public ItemOf<BlightStone, ItemId::BlightStone, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BlightStone;
    using Base = ItemOf<BlightStone, ItemId::BlightStone, Target::Passive>;
    using Base::Base;
    float CorruptionArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CorruptionArmor, lvl); }
    Duration CorruptionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CorruptionDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(BlightStone) == sizeof(CPassiveItem) && __is_trivially_copyable(BlightStone), "BlightStone must stay a CPassiveItem-sized trivially copyable wrapper");

class BlightedSpirit : public ItemOf<BlightedSpirit, ItemId::BlightedSpirit, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BlightedSpirit;
    using Base = ItemOf<BlightedSpirit, ItemId::BlightedSpirit, Target::Passive>;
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
static_assert(sizeof(BlightedSpirit) == sizeof(CPassiveItem) && __is_trivially_copyable(BlightedSpirit), "BlightedSpirit must stay a CPassiveItem-sized trivially copyable wrapper");

class Blink : public ItemOf<Blink, ItemId::Blink, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Blink;
    using Base = ItemOf<Blink, ItemId::Blink, Target::Point>;
    using Base::Base;
    Distance BlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    Duration BlinkDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }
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
static_assert(sizeof(Blink) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Blink), "Blink must stay a CTargetedPointItem-sized trivially copyable wrapper");

class BlitzKnuckles : public ItemOf<BlitzKnuckles, ItemId::BlitzKnuckles, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BlitzKnuckles;
    using Base = ItemOf<BlitzKnuckles, ItemId::BlitzKnuckles, Target::Passive>;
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
static_assert(sizeof(BlitzKnuckles) == sizeof(CPassiveItem) && __is_trivially_copyable(BlitzKnuckles), "BlitzKnuckles must stay a CPassiveItem-sized trivially copyable wrapper");

class BloodGrenade : public ItemOf<BloodGrenade, ItemId::BloodGrenade, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::BloodGrenade;
    using Base = ItemOf<BloodGrenade, ItemId::BloodGrenade, Target::Point>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float DamageOverTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageOverTime, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BloodGrenade) == sizeof(CTargetedPointItem) && __is_trivially_copyable(BloodGrenade), "BloodGrenade must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Bloodstone : public ItemOf<Bloodstone, ItemId::Bloodstone, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::Bloodstone;
    using Base = ItemOf<Bloodstone, ItemId::Bloodstone, Target::NoTarget>;
    using Base::Base;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusMpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMpRegen, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float SpellLifestealWhileActive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifestealWhileActive, lvl); }
    Health HpCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpCost, lvl); }
    float AuraSpellVulnerability(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraSpellVulnerability, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Bloodstone) == sizeof(CNoTargetItem) && __is_trivially_copyable(Bloodstone), "Bloodstone must stay a CNoTargetItem-sized trivially copyable wrapper");

class BookOfShadows : public ItemOf<BookOfShadows, ItemId::BookOfShadows, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::BookOfShadows;
    using Base = ItemOf<BookOfShadows, ItemId::BookOfShadows, Target::Unit>;
    using Base::Base;
    float BonusAllStats(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAllStats, lvl); }
    float NightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NightVision, lvl); }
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
static_assert(sizeof(BookOfShadows) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(BookOfShadows), "BookOfShadows must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Boots : public ItemOf<Boots, ItemId::Boots, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Boots;
    using Base = ItemOf<Boots, ItemId::Boots, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(Boots) == sizeof(CPassiveItem) && __is_trivially_copyable(Boots), "Boots must stay a CPassiveItem-sized trivially copyable wrapper");

class BootsOfBearing : public ItemOf<BootsOfBearing, ItemId::BootsOfBearing, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::BootsOfBearing;
    using Base = ItemOf<BootsOfBearing, ItemId::BootsOfBearing, Target::NoTarget>;
    using Base::Base;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float AuraMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraMovementSpeed, lvl); }
    float AuraHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    float BonusStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStr, lvl); }
    float BonusInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusInt, lvl); }
    float BonusAttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeedPct, lvl); }
    float BonusMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Duration BonusMsDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusMsDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BootsOfBearing) == sizeof(CNoTargetItem) && __is_trivially_copyable(BootsOfBearing), "BootsOfBearing must stay a CNoTargetItem-sized trivially copyable wrapper");

class BootsOfElves : public ItemOf<BootsOfElves, ItemId::BootsOfElves, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BootsOfElves;
    using Base = ItemOf<BootsOfElves, ItemId::BootsOfElves, Target::Passive>;
    using Base::Base;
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
static_assert(sizeof(BootsOfElves) == sizeof(CPassiveItem) && __is_trivially_copyable(BootsOfElves), "BootsOfElves must stay a CPassiveItem-sized trivially copyable wrapper");

class BottomlessChalice : public ItemOf<BottomlessChalice, ItemId::BottomlessChalice, Target::NoTarget> {
public:
    static constexpr ItemId kId = ItemId::BottomlessChalice;
    using Base = ItemOf<BottomlessChalice, ItemId::BottomlessChalice, Target::NoTarget>;
    using Base::Base;
    int32_t StoredRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStoredRuneType); } // m_iStoredRuneType
    float StoredRuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneTime); } // m_fStoredRuneTime
    float StoredRuneSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneSpawnTime); } // m_fStoredRuneSpawnTime
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StoredRuneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StoredRuneDuration, lvl); }
    Health HealthValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    [[deprecated("Use HealthValue()")]] Health Special_Health(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    Mana ManaValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::Mana, lvl); }
    [[deprecated("Use ManaValue()")]] Mana Special_Mana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::Mana, lvl); }
    float MaxChargesPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxChargesPerKill, lvl); }
    float RechargeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RechargeTime, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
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
static_assert(sizeof(BottomlessChalice) == sizeof(CNoTargetItem) && __is_trivially_copyable(BottomlessChalice), "BottomlessChalice must stay a CNoTargetItem-sized trivially copyable wrapper");

class Bracer : public ItemOf<Bracer, ItemId::Bracer, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Bracer;
    using Base = ItemOf<Bracer, ItemId::Bracer, Target::Passive>;
    using Base::Base;
    float BonusStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStrength, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusIntellect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntellect, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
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
static_assert(sizeof(Bracer) == sizeof(CPassiveItem) && __is_trivially_copyable(Bracer), "Bracer must stay a CPassiveItem-sized trivially copyable wrapper");

class Branches : public ItemOf<Branches, ItemId::Branches, Target::Point> {
public:
    static constexpr ItemId kId = ItemId::Branches;
    using Base = ItemOf<Branches, ItemId::Branches, Target::Point>;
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
static_assert(sizeof(Branches) == sizeof(CTargetedPointItem) && __is_trivially_copyable(Branches), "Branches must stay a CTargetedPointItem-sized trivially copyable wrapper");

class Broadsword : public ItemOf<Broadsword, ItemId::Broadsword, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Broadsword;
    using Base = ItemOf<Broadsword, ItemId::Broadsword, Target::Passive>;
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
static_assert(sizeof(Broadsword) == sizeof(CPassiveItem) && __is_trivially_copyable(Broadsword), "Broadsword must stay a CPassiveItem-sized trivially copyable wrapper");

class BroomHandle : public ItemOf<BroomHandle, ItemId::BroomHandle, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::BroomHandle;
    using Base = ItemOf<BroomHandle, ItemId::BroomHandle, Target::Passive>;
    using Base::Base;
    Distance MeleeAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MeleeAttackRange, lvl); }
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
static_assert(sizeof(BroomHandle) == sizeof(CPassiveItem) && __is_trivially_copyable(BroomHandle), "BroomHandle must stay a CPassiveItem-sized trivially copyable wrapper");

class Buckler : public ItemOf<Buckler, ItemId::Buckler, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Buckler;
    using Base = ItemOf<Buckler, ItemId::Buckler, Target::Passive>;
    using Base::Base;
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float BonusAoeArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAoeArmor, lvl); }
    Distance BonusAoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoeRadius, lvl); }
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
static_assert(sizeof(Buckler) == sizeof(CPassiveItem) && __is_trivially_copyable(Buckler), "Buckler must stay a CPassiveItem-sized trivially copyable wrapper");

class Bullwhip : public ItemOf<Bullwhip, ItemId::Bullwhip, Target::Unit> {
public:
    static constexpr ItemId kId = ItemId::Bullwhip;
    using Base = ItemOf<Bullwhip, ItemId::Bullwhip, Target::Unit>;
    using Base::Base;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration BullwhipDelayTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BullwhipDelayTime, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(Bullwhip) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(Bullwhip), "Bullwhip must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Butterfly : public ItemOf<Butterfly, ItemId::Butterfly, Target::Passive> {
public:
    static constexpr ItemId kId = ItemId::Butterfly;
    using Base = ItemOf<Butterfly, ItemId::Butterfly, Target::Passive>;
    using Base::Base;
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    float BonusEvasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusEvasion, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(Butterfly) == sizeof(CPassiveItem) && __is_trivially_copyable(Butterfly), "Butterfly must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
