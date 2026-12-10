#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// BlinkDagger — `item_blink`.
    /// Target: CTargetedPointItem
class BlinkDagger : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Blink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    Distance MaxBlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRange, lvl); }
    Distance ClampRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlinkRangeClamp, lvl); }
    Duration DamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlinkDamageCooldown, lvl); }

    bool BlinkTowards(WorldPos target) const noexcept {
        if (!CanCast()) return false;
        CNPC owner = Owner();
        if (!owner) return false;
        WorldPos cur = owner.Pos().ValueOr(Vector{});
        float max_r = Distance{MaxBlinkRange()}.units;
        if (max_r <= 0.0f) max_r = 1200.0f;
        float clamp_r = Distance{ClampRange()}.units;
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
};

    /// Sheepstick — `item_sheepstick`.
    /// Target: CTargetedUnitItem · Disables: Hex|Silence|Disarm · Applies: Modifier_SheepstickDebuff
class Sheepstick : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Sheepstick;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables = Disable::Hex | Disable::Silence | Disable::Disarm;
    static constexpr BuffId kAppliesList[] = {BuffId::Modifier_SheepstickDebuff};
    static constexpr fn::Span<const BuffId> kApplies{kAppliesList};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration HexDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SheepDuration, lvl); }
    float TargetMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SheepMovementSpeed, lvl); }
    /// bonus_intellect: 30.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_mana_regen: 8.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// upgrade_radius: 200.0
    Special<dota::Distance> UpgradeRadius() const noexcept { return Special<dota::Distance>{h_, &kUpgradeRadiusData}; }

    [[deprecated("Use HexDuration()")]] Duration SheepDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SheepDuration, lvl); }
    [[deprecated("Use TargetMoveSpeed()")]] float SheepMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SheepMovementSpeed, lvl); }
    // kData bonus_intellect: 30.0f
    static constexpr float kBonusIntellectLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 8.5f
    static constexpr float kBonusManaRegenLevels[] = {8.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData upgrade_radius: 200.0f
    static constexpr float kUpgradeRadiusLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kUpgradeRadiusData = \
             {0xCB1E020Eu, 0x00000000u, { kUpgradeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

using ScytheOfVyse = Sheepstick;

    /// Bottle — `item_bottle`.
    /// Target: CNoTargetItem · Traits: HealthRestore|ManaRestore · Applies: Modifier_BottleRegeneration
class Bottle : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Bottle;
    static constexpr AbilityTraits kTraits = AbilityTrait::HealthRestore | AbilityTrait::ManaRestore;
    static constexpr DisableSet kDisables{};
    static constexpr BuffId kAppliesList[] = {BuffId::Modifier_BottleRegeneration};
    static constexpr fn::Span<const BuffId> kApplies{kAppliesList};
    using Base = CNoTargetItem;
    using Base::Base;
    int32_t r = ReadField<int32_t>(schema::FieldId::m_iStoredRuneType, -1);
    int32_t StoredRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStoredRuneType); } // m_iStoredRuneType
    float StoredRuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneTime); } // m_fStoredRuneTime
    float StoredRuneSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneSpawnTime); } // m_fStoredRuneSpawnTime
    Mana ManaPerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    Health HealthPerCharge(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore, lvl); }
    /// rune_expire_time: 90.0
    Special<dota::Duration> RuneExpireTime() const noexcept { return Special<dota::Duration>{h_, &kRuneExpireTimeData}; }
    /// restore_time: 2.7
    Special<dota::Duration> RestoreTime() const noexcept { return Special<dota::Duration>{h_, &kRestoreTimeData}; }
    /// health_restore_pct: 0.0
    Special<dota::Percent> HealthRestorePct() const noexcept { return Special<dota::Percent>{h_, &kHealthRestorePctData}; }
    /// mana_restore_pct: 0.0
    Special<dota::Percent> ManaRestorePct() const noexcept { return Special<dota::Percent>{h_, &kManaRestorePctData}; }
    /// max_charges: 3.0
    Special<float> MaxCharges() const noexcept { return Special<float>{h_, &kMaxChargesData}; }
    /// break_on_hero_damage: 1.0
    Special<dota::Damage> BreakOnHeroDamage() const noexcept { return Special<dota::Damage>{h_, &kBreakOnHeroDamageData}; }

    Enum::RuneType StoredRune() const noexcept {
        return r >= 0 ? static_cast<Enum::RuneType>(r) : Enum::RuneType::Invalid;
    }
    bool HasRune() const noexcept { return StoredRune() != Enum::RuneType::Invalid; }
    [[deprecated("Use HealthPerCharge()")]] Health HealthRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore, lvl); }
    [[deprecated("Use ManaPerCharge()")]] Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    // kData rune_expire_time: 90.0f
    static constexpr float kRuneExpireTimeLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kRuneExpireTimeData = \
             {0x543F1E13u, 0x00000000u, { kRuneExpireTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData restore_time: 2.7f
    static constexpr float kRestoreTimeLevels[] = {2.7f};
    static constexpr ::dota::SpecialData kRestoreTimeData = \
             {0x67DEC2EBu, 0x00000000u, { kRestoreTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_restore_pct: 0.0f
    static constexpr float kHealthRestorePctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHealthRestorePctData = \
             {0x96854FB2u, 0x00000000u, { kHealthRestorePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_restore_pct: 0.0f
    static constexpr float kManaRestorePctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kManaRestorePctData = \
             {0xE914312Fu, 0x00000000u, { kManaRestorePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_charges: 3.0f
    static constexpr float kMaxChargesLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kMaxChargesData = \
             {0x51CA0323u, 0x00000000u, { kMaxChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData break_on_hero_damage: 1.0f
    static constexpr float kBreakOnHeroDamageLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBreakOnHeroDamageData = \
             {0x0D663747u, 0x00000000u, { kBreakOnHeroDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PowerTreads — `item_power_treads`.
    /// Target: CNoTargetItem
class PowerTreads : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::PowerTreads;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    int32_t s = ReadField<int32_t>(schema::FieldId::m_iStat, 0);
    int32_t Stat() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStat); } // m_iStat
    /// bonus_movement_speed_ranged: 45.0
    Special<float> BonusMovementSpeedRanged() const noexcept { return Special<float>{h_, &kBonusMovementSpeedRangedData}; }
    /// bonus_movement_speed_melee: 55.0
    Special<float> BonusMovementSpeedMelee() const noexcept { return Special<float>{h_, &kBonusMovementSpeedMeleeData}; }
    /// bonus_stat: 10.0
    Special<float> BonusStat() const noexcept { return Special<float>{h_, &kBonusStatData}; }
    /// bonus_attack_speed: 25.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }

    Enum::Attribute ActiveAttribute() const noexcept {
        return static_cast<Enum::Attribute>(s);
    }
    Task<void> SwitchTo(Enum::Attribute desired) const noexcept {
        for (int i = 0; i < 3 && ActiveAttribute() != desired; ++i) {
            if (CanTrigger()) Trigger();
            co_await WaitTicks{1};
        }
    }
    // kData bonus_movement_speed_ranged: 45.0f
    static constexpr float kBonusMovementSpeedRangedLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedRangedData = \
             {0x3959CCB6u, 0x00000000u, { kBonusMovementSpeedRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed_melee: 55.0f
    static constexpr float kBonusMovementSpeedMeleeLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedMeleeData = \
             {0x9926DF5Fu, 0x00000000u, { kBonusMovementSpeedMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_stat: 10.0f
    static constexpr float kBonusStatLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStatData = \
             {0xDC16E923u, 0x00000000u, { kBonusStatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 25.0f
    static constexpr float kBonusAttackSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SoulRing — `item_soul_ring`.
    /// Target: CNoTargetItem
class SoulRing : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::SoulRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    Special<dota::Health> HealthSacrifice() const noexcept { return Special<dota::Health>{h_, &kHealthSacrificeData}; }
    /// mana_gain: 170.0
    Special<dota::Mana> ManaGain() const noexcept { return Special<dota::Mana>{h_, &kManaGainData}; }
    /// bonus_strength: 6.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// duration: 10.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    static constexpr ::dota::SpecialData kHealthSacrificeData = \
             {0x31462D69u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_gain: 170.0f
    static constexpr float kManaGainLevels[] = {170.0f};
    static constexpr ::dota::SpecialData kManaGainData = \
             {0x2B891308u, 0x00000000u, { kManaGainLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 6.0f
    static constexpr float kBonusStrengthLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 10.0f
    static constexpr float kDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ArcaneBoots — `item_arcane_boots`.
    /// Target: CNoTargetItem
class ArcaneBoots : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ArcaneBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    Mana ManaPerCast(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    /// replenish_amount: 150.0
    Special<float> ReplenishAmount() const noexcept { return Special<float>{h_, &kReplenishAmountData}; }
    /// replenish_radius: 1200.0
    Special<dota::Distance> ReplenishRadius() const noexcept { return Special<dota::Distance>{h_, &kReplenishRadiusData}; }
    /// bonus_movement: 50.0
    Special<float> BonusMovement() const noexcept { return Special<float>{h_, &kBonusMovementData}; }
    /// mana_regen: 0.25
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// bonus_mana: 150.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// aura_mana_regen: 1.0
    Special<float> AuraManaRegen() const noexcept { return Special<float>{h_, &kAuraManaRegenData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    // kData replenish_amount: 150.0f
    static constexpr float kReplenishAmountLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kReplenishAmountData = \
             {0x1CDC8E8Eu, 0x00000000u, { kReplenishAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData replenish_radius: 1200.0f
    static constexpr float kReplenishRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kReplenishRadiusData = \
             {0xC8D92790u, 0x00000000u, { kReplenishRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement: 50.0f
    static constexpr float kBonusMovementLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusMovementData = \
             {0x72904514u, 0x00000000u, { kBonusMovementLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 0.25f
    static constexpr float kManaRegenLevels[] = {0.25f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 150.0f
    static constexpr float kBonusManaLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_mana_regen: 1.0f
    static constexpr float kAuraManaRegenLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kAuraManaRegenData = \
             {0x2A63AF5Eu, 0x00000000u, { kAuraManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PhaseBoots — `item_phase_boots`.
    /// Target: CNoTargetItem
class PhaseBoots : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::PhaseBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_movement_speed_ranged: 45.0
    Special<float> BonusMovementSpeedRanged() const noexcept { return Special<float>{h_, &kBonusMovementSpeedRangedData}; }
    /// bonus_movement_speed_melee: 55.0
    Special<float> BonusMovementSpeedMelee() const noexcept { return Special<float>{h_, &kBonusMovementSpeedMeleeData}; }
    /// bonus_damage: 15.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// phase_movement_speed: 20.0
    Special<float> PhaseMovementSpeed() const noexcept { return Special<float>{h_, &kPhaseMovementSpeedData}; }
    /// phase_movement_speed_range: 10.0
    Special<float> PhaseMovementSpeedRange() const noexcept { return Special<float>{h_, &kPhaseMovementSpeedRangeData}; }
    /// phase_duration: 3.0
    Special<dota::Duration> PhaseDuration() const noexcept { return Special<dota::Duration>{h_, &kPhaseDurationData}; }
    /// bonus_attack_speed: 0.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData bonus_movement_speed_ranged: 45.0f
    static constexpr float kBonusMovementSpeedRangedLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedRangedData = \
             {0x3959CCB6u, 0x00000000u, { kBonusMovementSpeedRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed_melee: 55.0f
    static constexpr float kBonusMovementSpeedMeleeLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedMeleeData = \
             {0x9926DF5Fu, 0x00000000u, { kBonusMovementSpeedMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 15.0f
    static constexpr float kBonusDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData phase_movement_speed: 20.0f
    static constexpr float kPhaseMovementSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kPhaseMovementSpeedData = \
             {0x115441A0u, 0x00000000u, { kPhaseMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData phase_movement_speed_range: 10.0f
    static constexpr float kPhaseMovementSpeedRangeLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kPhaseMovementSpeedRangeData = \
             {0xFA12F6BAu, 0x00000000u, { kPhaseMovementSpeedRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData phase_duration: 3.0f
    static constexpr float kPhaseDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kPhaseDurationData = \
             {0xA49E552Du, 0x00000000u, { kPhaseDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 0.0f
    static constexpr float kBonusAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BlackKingBar — `item_black_king_bar`.
    /// Target: CNoTargetItem · Applies: Modifier_BlackKingBarImmune
class BlackKingBar : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::BlackKingBar;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr BuffId kAppliesList[] = {BuffId::Modifier_BlackKingBarImmune};
    static constexpr fn::Span<const BuffId> kApplies{kAppliesList};
    using Base = CNoTargetItem;
    using Base::Base;
    bool Active() const noexcept { return ReadField<bool>(schema::FieldId::m_bActive); } // m_bActive
    Duration AvatarDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// bonus_strength: 10.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_damage: 24.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// max_level: 3.0
    Special<float> MaxLevel() const noexcept { return Special<float>{h_, &kMaxLevelData}; }
    /// model_scale: 30.0
    Special<float> ModelScale() const noexcept { return Special<float>{h_, &kModelScaleData}; }
    /// spell_reduce: 60.0
    Special<float> SpellReduce() const noexcept { return Special<float>{h_, &kSpellReduceData}; }
    // kData bonus_strength: 10.0f
    static constexpr float kBonusStrengthLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 24.0f
    static constexpr float kBonusDamageLevels[] = {24.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_level: 3.0f
    static constexpr float kMaxLevelLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kMaxLevelData = \
             {0x82DC2AE0u, 0x00000000u, { kMaxLevelLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData model_scale: 30.0f
    static constexpr float kModelScaleLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kModelScaleData = \
             {0x2180145Fu, 0x00000000u, { kModelScaleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_reduce: 60.0f
    static constexpr float kSpellReduceLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSpellReduceData = \
             {0x42237FC8u, 0x00000000u, { kSpellReduceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ForceStaff — `item_force_staff`.
    /// Target: CTargetedUnitItem
class ForceStaff : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ForceStaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Distance PushDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_health: 175.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// enemy_cast_range: 850.0
    Special<dota::Distance> EnemyCastRange() const noexcept { return Special<dota::Distance>{h_, &kEnemyCastRangeData}; }
    /// push_time: 0.5
    Special<float> PushTime() const noexcept { return Special<float>{h_, &kPushTimeData}; }

    [[deprecated("Use PushDistance()")]] Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 175.0f
    static constexpr float kBonusHealthLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_cast_range: 850.0f
    static constexpr float kEnemyCastRangeLevels[] = {850.0f};
    static constexpr ::dota::SpecialData kEnemyCastRangeData = \
             {0xA85AC309u, 0x00000000u, { kEnemyCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_time: 0.5f
    static constexpr float kPushTimeLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kPushTimeData = \
             {0x3E278EFFu, 0x00000000u, { kPushTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HurricanePike — `item_hurricane_pike`.
    /// Target: CTargetedUnitItem
class HurricanePike : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HurricanePike;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Distance PushDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    /// bonus_intellect: 15.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_health: 200.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_agility: 20.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_strength: 15.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// base_attack_range: 130.0
    Special<dota::Distance> BaseAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBaseAttackRangeData}; }
    /// enemy_length: 425.0
    Special<dota::Distance> EnemyLength() const noexcept { return Special<dota::Distance>{h_, &kEnemyLengthData}; }
    /// range_duration: 5.0
    Special<dota::Duration> RangeDuration() const noexcept { return Special<dota::Duration>{h_, &kRangeDurationData}; }
    /// cast_range_enemy: 425.0
    Special<dota::Distance> CastRangeEnemy() const noexcept { return Special<dota::Distance>{h_, &kCastRangeEnemyData}; }
    /// max_attacks: 5.0
    Special<float> MaxAttacks() const noexcept { return Special<float>{h_, &kMaxAttacksData}; }
    /// bonus_attack_speed: 100.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// push_time: 0.5
    Special<float> PushTime() const noexcept { return Special<float>{h_, &kPushTimeData}; }
    /// dizzy_duration: 0.0
    Special<dota::Duration> DizzyDuration() const noexcept { return Special<dota::Duration>{h_, &kDizzyDurationData}; }
    /// dizzy_distance_pct: 0.0
    Special<dota::Percent> DizzyDistancePct() const noexcept { return Special<dota::Percent>{h_, &kDizzyDistancePctData}; }

    [[deprecated("Use PushDistance()")]] Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    // kData bonus_intellect: 15.0f
    static constexpr float kBonusIntellectLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 200.0f
    static constexpr float kBonusHealthLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 20.0f
    static constexpr float kBonusAgilityLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 15.0f
    static constexpr float kBonusStrengthLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_attack_range: 130.0f
    static constexpr float kBaseAttackRangeLevels[] = {130.0f};
    static constexpr ::dota::SpecialData kBaseAttackRangeData = \
             {0x94DC13F3u, 0x00000000u, { kBaseAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_length: 425.0f
    static constexpr float kEnemyLengthLevels[] = {425.0f};
    static constexpr ::dota::SpecialData kEnemyLengthData = \
             {0x46159D70u, 0x00000000u, { kEnemyLengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData range_duration: 5.0f
    static constexpr float kRangeDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kRangeDurationData = \
             {0x40B1A5A3u, 0x00000000u, { kRangeDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_enemy: 425.0f
    static constexpr float kCastRangeEnemyLevels[] = {425.0f};
    static constexpr ::dota::SpecialData kCastRangeEnemyData = \
             {0x8FE1BA2Bu, 0x00000000u, { kCastRangeEnemyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_attacks: 5.0f
    static constexpr float kMaxAttacksLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kMaxAttacksData = \
             {0x33486E77u, 0x00000000u, { kMaxAttacksLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 100.0f
    static constexpr float kBonusAttackSpeedLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_time: 0.5f
    static constexpr float kPushTimeLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kPushTimeData = \
             {0x3E278EFFu, 0x00000000u, { kPushTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData dizzy_duration: 0.0f
    static constexpr float kDizzyDurationLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDizzyDurationData = \
             {0xCF24A2F6u, 0x00000000u, { kDizzyDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData dizzy_distance_pct: 0.0f
    static constexpr float kDizzyDistancePctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDizzyDistancePctData = \
             {0x20EB77B9u, 0x00000000u, { kDizzyDistancePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EulsScepter — `euls_scepter`.
    /// Target: CTargetedUnitItem
class EulsScepter : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::EulsScepter;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration CycloneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// cyclone_duration: 2.5
    Special<dota::Duration> CycloneDuration() const noexcept { return Special<dota::Duration>{h_, &kCycloneDurationData}; }
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_mana_regen: 2.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_movement_speed: 20.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// tooltip_drop_damage: 50.0
    Special<float> TooltipDropDamage() const noexcept { return Special<float>{h_, &kTooltipDropDamageData}; }
    // kData cyclone_duration: 2.5f
    static constexpr float kCycloneDurationLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kCycloneDurationData = \
             {0xC567D6FFu, 0x00000000u, { kCycloneDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.5f
    static constexpr float kBonusManaRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 20.0f
    static constexpr float kBonusMovementSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_drop_damage: 50.0f
    static constexpr float kTooltipDropDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kTooltipDropDamageData = \
             {0xB59C4F7Cu, 0x00000000u, { kTooltipDropDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WindWaker — `item_wind_waker`.
    /// Target: CTargetedUnitItem
class WindWaker : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::WindWaker;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration CycloneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// bonus_movement_speed: 25.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// bonus_mana_regen: 3.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_intellect: 35.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// cyclone_duration: 2.5
    Special<dota::Duration> CycloneDuration() const noexcept { return Special<dota::Duration>{h_, &kCycloneDurationData}; }
    /// tooltip_drop_damage: 50.0
    Special<float> TooltipDropDamage() const noexcept { return Special<float>{h_, &kTooltipDropDamageData}; }
    /// tornado_speed: 300.0
    Special<float> TornadoSpeed() const noexcept { return Special<float>{h_, &kTornadoSpeedData}; }
    // kData bonus_movement_speed: 25.0f
    static constexpr float kBonusMovementSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 3.0f
    static constexpr float kBonusManaRegenLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 35.0f
    static constexpr float kBonusIntellectLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cyclone_duration: 2.5f
    static constexpr float kCycloneDurationLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kCycloneDurationData = \
             {0xC567D6FFu, 0x00000000u, { kCycloneDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_drop_damage: 50.0f
    static constexpr float kTooltipDropDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kTooltipDropDamageData = \
             {0xB59C4F7Cu, 0x00000000u, { kTooltipDropDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tornado_speed: 300.0f
    static constexpr float kTornadoSpeedLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kTornadoSpeedData = \
             {0x245CEC4Au, 0x00000000u, { kTornadoSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// LotusOrb — `item_lotus_orb`.
    /// Target: CTargetedUnitItem
class LotusOrb : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::LotusOrb;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration ShellDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// bonus_health_regen: 6.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 4.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_mana: 250.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// active_duration: 5.0
    Special<dota::Duration> ActiveDuration() const noexcept { return Special<dota::Duration>{h_, &kActiveDurationData}; }
    // kData bonus_health_regen: 6.5f
    static constexpr float kBonusHealthRegenLevels[] = {6.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 4.0f
    static constexpr float kBonusManaRegenLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 250.0f
    static constexpr float kBonusManaLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_duration: 5.0f
    static constexpr float kActiveDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kActiveDurationData = \
             {0x6CBE4210u, 0x00000000u, { kActiveDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Orchid — `item_orchid`.
    /// Target: CTargetedUnitItem
class Orchid : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Orchid;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// bonus_attack_speed: 35.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_damage: 20.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_mana_regen: 2.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_intellect: 12.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// silence_damage_percent: 30.0
    Special<dota::Percent> SilenceDamagePercent() const noexcept { return Special<dota::Percent>{h_, &kSilenceDamagePercentData}; }
    /// silence_duration: 5.0
    Special<dota::Duration> SilenceDuration() const noexcept { return Special<dota::Duration>{h_, &kSilenceDurationData}; }
    // kData bonus_attack_speed: 35.0f
    static constexpr float kBonusAttackSpeedLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 20.0f
    static constexpr float kBonusDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.5f
    static constexpr float kBonusManaRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 12.0f
    static constexpr float kBonusIntellectLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData silence_damage_percent: 30.0f
    static constexpr float kSilenceDamagePercentLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kSilenceDamagePercentData = \
             {0xA80E810Eu, 0x00000000u, { kSilenceDamagePercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData silence_duration: 5.0f
    static constexpr float kSilenceDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kSilenceDurationData = \
             {0xDA532669u, 0x00000000u, { kSilenceDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Bloodthorn — `item_bloodthorn`.
    /// Target: CTargetedUnitItem
class Bloodthorn : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Bloodthorn;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// bonus_intellect: 25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_attack_speed: 70.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_mana_regen: 4.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// silence_duration: 5.0
    Special<dota::Duration> SilenceDuration() const noexcept { return Special<dota::Duration>{h_, &kSilenceDurationData}; }
    /// silence_damage_percent: 60.0
    Special<dota::Percent> SilenceDamagePercent() const noexcept { return Special<dota::Percent>{h_, &kSilenceDamagePercentData}; }
    /// bonus_damage: 20.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// spell_amp_debuff: 35.0
    Special<float> SpellAmpDebuff() const noexcept { return Special<float>{h_, &kSpellAmpDebuffData}; }
    /// proc_damage_heroes: 50.0
    Special<dota::Damage> ProcDamageHeroes() const noexcept { return Special<dota::Damage>{h_, &kProcDamageHeroesData}; }
    /// proc_damage_creeps: 20.0
    Special<dota::Damage> ProcDamageCreeps() const noexcept { return Special<dota::Damage>{h_, &kProcDamageCreepsData}; }
    // kData bonus_intellect: 25.0f
    static constexpr float kBonusIntellectLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 70.0f
    static constexpr float kBonusAttackSpeedLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 4.0f
    static constexpr float kBonusManaRegenLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData silence_duration: 5.0f
    static constexpr float kSilenceDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kSilenceDurationData = \
             {0xDA532669u, 0x00000000u, { kSilenceDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData silence_damage_percent: 60.0f
    static constexpr float kSilenceDamagePercentLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSilenceDamagePercentData = \
             {0xA80E810Eu, 0x00000000u, { kSilenceDamagePercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 20.0f
    static constexpr float kBonusDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp_debuff: 35.0f
    static constexpr float kSpellAmpDebuffLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kSpellAmpDebuffData = \
             {0xEE856D7Bu, 0x00000000u, { kSpellAmpDebuffLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_damage_heroes: 50.0f
    static constexpr float kProcDamageHeroesLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kProcDamageHeroesData = \
             {0x97FF513Cu, 0x00000000u, { kProcDamageHeroesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_damage_creeps: 20.0f
    static constexpr float kProcDamageCreepsLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kProcDamageCreepsData = \
             {0xF22C4C7Eu, 0x00000000u, { kProcDamageCreepsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AbyssalBlade — `item_abyssal_blade`.
    /// Target: CTargetedUnitItem
class AbyssalBlade : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::AbyssalBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_damage: 35.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_strength: 30.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 15.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// base_attack_range_melee: 25.0
    Special<dota::Distance> BaseAttackRangeMelee() const noexcept { return Special<dota::Distance>{h_, &kBaseAttackRangeMeleeData}; }
    /// bash_chance_melee: 25.0
    Special<float> BashChanceMelee() const noexcept { return Special<float>{h_, &kBashChanceMeleeData}; }
    /// bash_chance_ranged: 10.0
    Special<float> BashChanceRanged() const noexcept { return Special<float>{h_, &kBashChanceRangedData}; }
    /// bash_duration: 1.2
    Special<dota::Duration> BashDuration() const noexcept { return Special<dota::Duration>{h_, &kBashDurationData}; }
    /// bash_cooldown: 2.3
    Special<dota::Duration> BashCooldown() const noexcept { return Special<dota::Duration>{h_, &kBashCooldownData}; }
    /// bonus_chance_damage: 120.0
    Special<float> BonusChanceDamage() const noexcept { return Special<float>{h_, &kBonusChanceDamageData}; }
    // kData bonus_damage: 35.0f
    static constexpr float kBonusDamageLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 30.0f
    static constexpr float kBonusStrengthLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 15.0f
    static constexpr float kBonusAgilityLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_attack_range_melee: 25.0f
    static constexpr float kBaseAttackRangeMeleeLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBaseAttackRangeMeleeData = \
             {0x813496B0u, 0x00000000u, { kBaseAttackRangeMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_chance_melee: 25.0f
    static constexpr float kBashChanceMeleeLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBashChanceMeleeData = \
             {0x71B43E3Fu, 0x00000000u, { kBashChanceMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_chance_ranged: 10.0f
    static constexpr float kBashChanceRangedLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBashChanceRangedData = \
             {0x3FE68C16u, 0x00000000u, { kBashChanceRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_duration: 1.2f
    static constexpr float kBashDurationLevels[] = {1.2f};
    static constexpr ::dota::SpecialData kBashDurationData = \
             {0x69816020u, 0x00000000u, { kBashDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_cooldown: 2.3f
    static constexpr float kBashCooldownLevels[] = {2.3f};
    static constexpr ::dota::SpecialData kBashCooldownData = \
             {0xD3C4FD11u, 0x00000000u, { kBashCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_chance_damage: 120.0f
    static constexpr float kBonusChanceDamageLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kBonusChanceDamageData = \
             {0x0A0A1563u, 0x00000000u, { kBonusChanceDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ShivasGuard — `item_shivas_guard`.
    /// Target: CNoTargetItem
class ShivasGuard : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ShivasGuard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    Distance BlastRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    /// blast_damage: 225.0
    Special<dota::Damage> BlastDamage() const noexcept { return Special<dota::Damage>{h_, &kBlastDamageData}; }
    /// blast_radius: 840.0
    Special<dota::Distance> BlastRadius() const noexcept { return Special<dota::Distance>{h_, &kBlastRadiusData}; }
    /// blast_speed: 400.0
    Special<float> BlastSpeed() const noexcept { return Special<float>{h_, &kBlastSpeedData}; }
    /// bonus_hp_regen: 0.0
    Special<float> BonusHpRegen() const noexcept { return Special<float>{h_, &kBonusHpRegenData}; }
    /// bonus_aoe: 60.0
    Special<dota::Distance> BonusAoe() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// aura_attack_speed: -40.0
    Special<float> AuraAttackSpeed() const noexcept { return Special<float>{h_, &kAuraAttackSpeedData}; }
    /// blast_movement_speed: -30.0
    Special<float> BlastMovementSpeed() const noexcept { return Special<float>{h_, &kBlastMovementSpeedData}; }
    /// blast_debuff_duration: 4.0
    Special<dota::Duration> BlastDebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kBlastDebuffDurationData}; }
    // kData blast_damage: 225.0f
    static constexpr float kBlastDamageLevels[] = {225.0f};
    static constexpr ::dota::SpecialData kBlastDamageData = \
             {0x4D7BD9DFu, 0x00000000u, { kBlastDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_radius: 840.0f
    static constexpr float kBlastRadiusLevels[] = {840.0f};
    static constexpr ::dota::SpecialData kBlastRadiusData = \
             {0x5D427A60u, 0x00000000u, { kBlastRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_speed: 400.0f
    static constexpr float kBlastSpeedLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kBlastSpeedData = \
             {0xA84BBC85u, 0x00000000u, { kBlastSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp_regen: 0.0f
    static constexpr float kBonusHpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHpRegenData = \
             {0x49954543u, 0x00000000u, { kBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe: 60.0f
    static constexpr float kBonusAoeLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBonusAoeData = \
             {0x297B5BA8u, 0x00000000u, { kBonusAoeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_attack_speed: -40.0f
    static constexpr float kAuraAttackSpeedLevels[] = {-40.0f};
    static constexpr ::dota::SpecialData kAuraAttackSpeedData = \
             {0x21838B37u, 0x00000000u, { kAuraAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_movement_speed: -30.0f
    static constexpr float kBlastMovementSpeedLevels[] = {-30.0f};
    static constexpr ::dota::SpecialData kBlastMovementSpeedData = \
             {0xD9F4A4EFu, 0x00000000u, { kBlastMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_debuff_duration: 4.0f
    static constexpr float kBlastDebuffDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBlastDebuffDurationData = \
             {0x15E49389u, 0x00000000u, { kBlastDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Dagon — `item_dagon`.
    /// Target: CTargetedUnitItem
class Dagon : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Damage BurstDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    /// bonus_all_stats: 6.0/7.0/8.0/9.0/10.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 200.0/210.0/220.0/230.0/240.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 350.0/375.0/400.0/425.0/450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// damage_delay: 0.0
    Special<dota::Duration> DamageDelay() const noexcept { return Special<dota::Duration>{h_, &kDamageDelayData}; }
    /// mana_cost_tooltip: 120.0/140.0/160.0/180.0/200.0
    Special<float> ManaCostTooltip() const noexcept { return Special<float>{h_, &kManaCostTooltipData}; }
    /// cast_range_bonus: 60.0/90.0/120.0/150.0/180.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    // kData bonus_all_stats: 6.0f/7.0f/8.0f/9.0f/10.0f
    static constexpr float kBonusAllStatsLevels[] = {6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 200.0f/210.0f/220.0f/230.0f/240.0f
    static constexpr float kBonusHealthLevels[] = {200.0f, 210.0f, 220.0f, 230.0f, 240.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 350.0f/375.0f/400.0f/425.0f/450.0f
    static constexpr float kBonusManaLevels[] = {350.0f, 375.0f, 400.0f, 425.0f, 450.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_delay: 0.0f
    static constexpr float kDamageDelayLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDamageDelayData = \
             {0x56CBE070u, 0x00000000u, { kDamageDelayLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_cost_tooltip: 120.0f/140.0f/160.0f/180.0f/200.0f
    static constexpr float kManaCostTooltipLevels[] = {120.0f, 140.0f, 160.0f, 180.0f, 200.0f};
    static constexpr ::dota::SpecialData kManaCostTooltipData = \
             {0xBFC166EAu, 0x00000000u, { kManaCostTooltipLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_bonus: 60.0f/90.0f/120.0f/150.0f/180.0f
    static constexpr float kCastRangeBonusLevels[] = {60.0f, 90.0f, 120.0f, 150.0f, 180.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Dagon5 — `dagon5`.
    /// Target: CTargetedUnitItem
class Dagon5 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon5;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Damage BurstDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    /// bonus_all_stats: 6.0/7.0/8.0/9.0/10.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 200.0/210.0/220.0/230.0/240.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 350.0/375.0/400.0/425.0/450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// damage_delay: 0.0
    Special<dota::Duration> DamageDelay() const noexcept { return Special<dota::Duration>{h_, &kDamageDelayData}; }
    /// mana_cost_tooltip: 120.0/140.0/160.0/180.0/200.0
    Special<float> ManaCostTooltip() const noexcept { return Special<float>{h_, &kManaCostTooltipData}; }
    /// cast_range_bonus: 60.0/90.0/120.0/150.0/180.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    // kData bonus_all_stats: 6.0f/7.0f/8.0f/9.0f/10.0f
    static constexpr float kBonusAllStatsLevels[] = {6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 200.0f/210.0f/220.0f/230.0f/240.0f
    static constexpr float kBonusHealthLevels[] = {200.0f, 210.0f, 220.0f, 230.0f, 240.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 350.0f/375.0f/400.0f/425.0f/450.0f
    static constexpr float kBonusManaLevels[] = {350.0f, 375.0f, 400.0f, 425.0f, 450.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_delay: 0.0f
    static constexpr float kDamageDelayLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDamageDelayData = \
             {0x56CBE070u, 0x00000000u, { kDamageDelayLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_cost_tooltip: 120.0f/140.0f/160.0f/180.0f/200.0f
    static constexpr float kManaCostTooltipLevels[] = {120.0f, 140.0f, 160.0f, 180.0f, 200.0f};
    static constexpr ::dota::SpecialData kManaCostTooltipData = \
             {0xBFC166EAu, 0x00000000u, { kManaCostTooltipLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_bonus: 60.0f/90.0f/120.0f/150.0f/180.0f
    static constexpr float kCastRangeBonusLevels[] = {60.0f, 90.0f, 120.0f, 150.0f, 180.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EtherealBlade — `item_ethereal_blade`.
    /// Target: CTargetedUnitItem
class EtherealBlade : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::EtherealBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Duration EtherDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    /// projectile_speed: 1400.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    /// blast_damage_base: 50.0
    Special<dota::Damage> BlastDamageBase() const noexcept { return Special<dota::Damage>{h_, &kBlastDamageBaseData}; }
    /// bonus_agility: 25.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_strength: 25.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// blast_movement_slow: -80.0
    Special<float> BlastMovementSlow() const noexcept { return Special<float>{h_, &kBlastMovementSlowData}; }
    /// blast_stat_multiplier: 1.0
    Special<float> BlastStatMultiplier() const noexcept { return Special<float>{h_, &kBlastStatMultiplierData}; }
    /// duration_ally: 4.0
    Special<dota::Duration> DurationAlly() const noexcept { return Special<dota::Duration>{h_, &kDurationAllyData}; }
    /// ethereal_damage_bonus: -30.0
    Special<dota::Damage> EtherealDamageBonus() const noexcept { return Special<dota::Damage>{h_, &kEtherealDamageBonusData}; }
    // kData projectile_speed: 1400.0f
    static constexpr float kProjectileSpeedLevels[] = {1400.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_damage_base: 50.0f
    static constexpr float kBlastDamageBaseLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBlastDamageBaseData = \
             {0xBE660EC5u, 0x00000000u, { kBlastDamageBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 25.0f
    static constexpr float kBonusAgilityLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 25.0f
    static constexpr float kBonusStrengthLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 25.0f
    static constexpr float kBonusIntellectLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_movement_slow: -80.0f
    static constexpr float kBlastMovementSlowLevels[] = {-80.0f};
    static constexpr ::dota::SpecialData kBlastMovementSlowData = \
             {0x7F944FD1u, 0x00000000u, { kBlastMovementSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blast_stat_multiplier: 1.0f
    static constexpr float kBlastStatMultiplierLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBlastStatMultiplierData = \
             {0x31B0F996u, 0x00000000u, { kBlastStatMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration_ally: 4.0f
    static constexpr float kDurationAllyLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationAllyData = \
             {0xD92DBAE4u, 0x00000000u, { kDurationAllyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ethereal_damage_bonus: -30.0f
    static constexpr float kEtherealDamageBonusLevels[] = {-30.0f};
    static constexpr ::dota::SpecialData kEtherealDamageBonusData = \
             {0x470707C5u, 0x00000000u, { kEtherealDamageBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GlimmerCape — `item_glimmer_cape`.
    /// Target: CTargetedUnitItem
class GlimmerCape : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::GlimmerCape;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Damage BarrierAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb, lvl); }
    /// initial_fade_delay: 0.5
    Special<dota::Duration> InitialFadeDelay() const noexcept { return Special<dota::Duration>{h_, &kInitialFadeDelayData}; }
    /// secondary_fade_delay: 0.5
    Special<dota::Duration> SecondaryFadeDelay() const noexcept { return Special<dota::Duration>{h_, &kSecondaryFadeDelayData}; }
    /// active_movement_speed: 20.0
    Special<float> ActiveMovementSpeed() const noexcept { return Special<float>{h_, &kActiveMovementSpeedData}; }
    /// duration: 5.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_magical_armor: 20.0
    Special<float> BonusMagicalArmor() const noexcept { return Special<float>{h_, &kBonusMagicalArmorData}; }
    /// barrier_block: 375.0
    Special<float> BarrierBlock() const noexcept { return Special<float>{h_, &kBarrierBlockData}; }
    // kData initial_fade_delay: 0.5f
    static constexpr float kInitialFadeDelayLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kInitialFadeDelayData = \
             {0x7F617E06u, 0x00000000u, { kInitialFadeDelayLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData secondary_fade_delay: 0.5f
    static constexpr float kSecondaryFadeDelayLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kSecondaryFadeDelayData = \
             {0x7AA135ACu, 0x00000000u, { kSecondaryFadeDelayLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_movement_speed: 20.0f
    static constexpr float kActiveMovementSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kActiveMovementSpeedData = \
             {0x4803E4F1u, 0x00000000u, { kActiveMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 5.0f
    static constexpr float kDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_magical_armor: 20.0f
    static constexpr float kBonusMagicalArmorLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusMagicalArmorData = \
             {0x684FBC75u, 0x00000000u, { kBonusMagicalArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_block: 375.0f
    static constexpr float kBarrierBlockLevels[] = {375.0f};
    static constexpr ::dota::SpecialData kBarrierBlockData = \
             {0x2294DEAAu, 0x00000000u, { kBarrierBlockLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MantaStyle — `manta_style`.
    /// Target: CNoTargetItem
class MantaStyle : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MantaStyle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_strength: 10.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 26.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_attack_speed: 15.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_movement_speed: 6.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// images_count: 2.0
    Special<float> ImagesCount() const noexcept { return Special<float>{h_, &kImagesCountData}; }
    /// illusion_effectiveness: 35.0
    Special<float> IllusionEffectiveness() const noexcept { return Special<float>{h_, &kIllusionEffectivenessData}; }
    /// illusion_duration: 18.0
    Special<dota::Duration> IllusionDuration() const noexcept { return Special<dota::Duration>{h_, &kIllusionDurationData}; }
    /// images_do_damage_percent_melee: -67.0
    Special<float> ImagesDoDamagePercentMelee() const noexcept { return Special<float>{h_, &kImagesDoDamagePercentMeleeData}; }
    /// tooltip_damage_outgoing_melee: 33.0
    Special<float> TooltipDamageOutgoingMelee() const noexcept { return Special<float>{h_, &kTooltipDamageOutgoingMeleeData}; }
    /// images_take_damage_percent: 200.0
    Special<dota::Percent> ImagesTakeDamagePercent() const noexcept { return Special<dota::Percent>{h_, &kImagesTakeDamagePercentData}; }
    /// tooltip_damage_incoming_total_pct: 300.0
    Special<dota::Percent> TooltipDamageIncomingTotalPct() const noexcept { return Special<dota::Percent>{h_, &kTooltipDamageIncomingTotalPctData}; }
    /// images_do_damage_percent_ranged: -75.0
    Special<float> ImagesDoDamagePercentRanged() const noexcept { return Special<float>{h_, &kImagesDoDamagePercentRangedData}; }
    /// tooltip_damage_outgoing_ranged: 25.0
    Special<float> TooltipDamageOutgoingRanged() const noexcept { return Special<float>{h_, &kTooltipDamageOutgoingRangedData}; }
    /// invuln_duration: 0.1
    Special<dota::Duration> InvulnDuration() const noexcept { return Special<dota::Duration>{h_, &kInvulnDurationData}; }
    /// vision_radius: 1000.0
    Special<dota::Distance> VisionRadius() const noexcept { return Special<dota::Distance>{h_, &kVisionRadiusData}; }
    // kData bonus_strength: 10.0f
    static constexpr float kBonusStrengthLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 26.0f
    static constexpr float kBonusAgilityLevels[] = {26.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 15.0f
    static constexpr float kBonusAttackSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 6.0f
    static constexpr float kBonusMovementSpeedLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData images_count: 2.0f
    static constexpr float kImagesCountLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kImagesCountData = \
             {0xCDE790A3u, 0x00000000u, { kImagesCountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_effectiveness: 35.0f
    static constexpr float kIllusionEffectivenessLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kIllusionEffectivenessData = \
             {0x3427A567u, 0x00000000u, { kIllusionEffectivenessLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_duration: 18.0f
    static constexpr float kIllusionDurationLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kIllusionDurationData = \
             {0xA4262D97u, 0x00000000u, { kIllusionDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData images_do_damage_percent_melee: -67.0f
    static constexpr float kImagesDoDamagePercentMeleeLevels[] = {-67.0f};
    static constexpr ::dota::SpecialData kImagesDoDamagePercentMeleeData = \
             {0x110E5A66u, 0x00000000u, { kImagesDoDamagePercentMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_damage_outgoing_melee: 33.0f
    static constexpr float kTooltipDamageOutgoingMeleeLevels[] = {33.0f};
    static constexpr ::dota::SpecialData kTooltipDamageOutgoingMeleeData = \
             {0xCABBA998u, 0x00000000u, { kTooltipDamageOutgoingMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData images_take_damage_percent: 200.0f
    static constexpr float kImagesTakeDamagePercentLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kImagesTakeDamagePercentData = \
             {0xA163424Bu, 0x00000000u, { kImagesTakeDamagePercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_damage_incoming_total_pct: 300.0f
    static constexpr float kTooltipDamageIncomingTotalPctLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kTooltipDamageIncomingTotalPctData = \
             {0x28781FE4u, 0x00000000u, { kTooltipDamageIncomingTotalPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData images_do_damage_percent_ranged: -75.0f
    static constexpr float kImagesDoDamagePercentRangedLevels[] = {-75.0f};
    static constexpr ::dota::SpecialData kImagesDoDamagePercentRangedData = \
             {0xD416F05Du, 0x00000000u, { kImagesDoDamagePercentRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_damage_outgoing_ranged: 25.0f
    static constexpr float kTooltipDamageOutgoingRangedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kTooltipDamageOutgoingRangedData = \
             {0xAB59DA9Fu, 0x00000000u, { kTooltipDamageOutgoingRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData invuln_duration: 0.1f
    static constexpr float kInvulnDurationLevels[] = {0.1f};
    static constexpr ::dota::SpecialData kInvulnDurationData = \
             {0x7E35BFEAu, 0x00000000u, { kInvulnDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_radius: 1000.0f
    static constexpr float kVisionRadiusLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kVisionRadiusData = \
             {0xFB1F2C30u, 0x00000000u, { kVisionRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// LinkensSphere — `linkens_sphere`.
    /// Target: CTargetedUnitItem
class LinkensSphere : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::LinkensSphere;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_all_stats: 17.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health_regen: 6.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 4.25
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// block_cooldown: 14.0
    Special<dota::Duration> BlockCooldown() const noexcept { return Special<dota::Duration>{h_, &kBlockCooldownData}; }
    /// upgrade_absorb_duration: 10.0
    Special<dota::Duration> UpgradeAbsorbDuration() const noexcept { return Special<dota::Duration>{h_, &kUpgradeAbsorbDurationData}; }
    /// damage_absorb: 300.0
    Special<dota::Damage> DamageAbsorb() const noexcept { return Special<dota::Damage>{h_, &kDamageAbsorbData}; }
    // kData bonus_all_stats: 17.0f
    static constexpr float kBonusAllStatsLevels[] = {17.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 6.5f
    static constexpr float kBonusHealthRegenLevels[] = {6.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 4.25f
    static constexpr float kBonusManaRegenLevels[] = {4.25f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_cooldown: 14.0f
    static constexpr float kBlockCooldownLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBlockCooldownData = \
             {0x85B5FAE2u, 0x00000000u, { kBlockCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData upgrade_absorb_duration: 10.0f
    static constexpr float kUpgradeAbsorbDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kUpgradeAbsorbDurationData = \
             {0x0AB41AE2u, 0x00000000u, { kUpgradeAbsorbDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_absorb: 300.0f
    static constexpr float kDamageAbsorbLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kDamageAbsorbData = \
             {0x94A12F50u, 0x00000000u, { kDamageAbsorbLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MagicWand — `item_magic_wand`.
    /// Target: CNoTargetItem
class MagicWand : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MagicWand;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// max_charges: 20.0
    Special<float> MaxCharges() const noexcept { return Special<float>{h_, &kMaxChargesData}; }
    /// charge_radius: 1200.0
    Special<dota::Distance> ChargeRadius() const noexcept { return Special<dota::Distance>{h_, &kChargeRadiusData}; }
    /// bonus_all_stats: 3.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// restore_per_charge: 15.0
    Special<float> RestorePerCharge() const noexcept { return Special<float>{h_, &kRestorePerChargeData}; }
    // kData max_charges: 20.0f
    static constexpr float kMaxChargesLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kMaxChargesData = \
             {0x51CA0323u, 0x00000000u, { kMaxChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData charge_radius: 1200.0f
    static constexpr float kChargeRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kChargeRadiusData = \
             {0xE2725AC8u, 0x00000000u, { kChargeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 3.0f
    static constexpr float kBonusAllStatsLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData restore_per_charge: 15.0f
    static constexpr float kRestorePerChargeLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kRestorePerChargeData = \
             {0xBCF4E9A2u, 0x00000000u, { kRestorePerChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MagicStick — `item_magic_stick`.
    /// Target: CNoTargetItem
class MagicStick : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MagicStick;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// restore_per_charge: 15.0
    Special<float> RestorePerCharge() const noexcept { return Special<float>{h_, &kRestorePerChargeData}; }
    /// charge_radius: 1200.0
    Special<dota::Distance> ChargeRadius() const noexcept { return Special<dota::Distance>{h_, &kChargeRadiusData}; }
    /// max_charges: 10.0
    Special<float> MaxCharges() const noexcept { return Special<float>{h_, &kMaxChargesData}; }
    // kData restore_per_charge: 15.0f
    static constexpr float kRestorePerChargeLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kRestorePerChargeData = \
             {0xBCF4E9A2u, 0x00000000u, { kRestorePerChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData charge_radius: 1200.0f
    static constexpr float kChargeRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kChargeRadiusData = \
             {0xE2725AC8u, 0x00000000u, { kChargeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_charges: 10.0f
    static constexpr float kMaxChargesLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMaxChargesData = \
             {0x51CA0323u, 0x00000000u, { kMaxChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Pipe — `item_pipe`.
    /// Target: CNoTargetItem
class Pipe : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Pipe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// health_regen: 14.0
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// magic_resistance: 20.0
    Special<float> MagicResistance() const noexcept { return Special<float>{h_, &kMagicResistanceData}; }
    /// add_nostack_debuff: 1.0
    Special<float> AddNostackDebuff() const noexcept { return Special<float>{h_, &kAddNostackDebuffData}; }
    /// aura_health_regen: 0.0
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// magic_resistance_aura: 8.0
    Special<float> MagicResistanceAura() const noexcept { return Special<float>{h_, &kMagicResistanceAuraData}; }
    /// barrier_block: 425.0
    Special<float> BarrierBlock() const noexcept { return Special<float>{h_, &kBarrierBlockData}; }
    /// barrier_duration: 8.0
    Special<dota::Duration> BarrierDuration() const noexcept { return Special<dota::Duration>{h_, &kBarrierDurationData}; }
    /// barrier_radius: 1200.0
    Special<dota::Distance> BarrierRadius() const noexcept { return Special<dota::Distance>{h_, &kBarrierRadiusData}; }
    /// bonus_all_stats: 0.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// barrier_block_creep: 425.0
    Special<float> BarrierBlockCreep() const noexcept { return Special<float>{h_, &kBarrierBlockCreepData}; }
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_regen: 14.0f
    static constexpr float kHealthRegenLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance: 20.0f
    static constexpr float kMagicResistanceLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kMagicResistanceData = \
             {0x8ECB9A34u, 0x00000000u, { kMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData add_nostack_debuff: 1.0f
    static constexpr float kAddNostackDebuffLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kAddNostackDebuffData = \
             {0x328FA909u, 0x00000000u, { kAddNostackDebuffLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 0.0f
    static constexpr float kAuraHealthRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance_aura: 8.0f
    static constexpr float kMagicResistanceAuraLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kMagicResistanceAuraData = \
             {0xF6A1FDC2u, 0x00000000u, { kMagicResistanceAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_block: 425.0f
    static constexpr float kBarrierBlockLevels[] = {425.0f};
    static constexpr ::dota::SpecialData kBarrierBlockData = \
             {0x2294DEAAu, 0x00000000u, { kBarrierBlockLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_duration: 8.0f
    static constexpr float kBarrierDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBarrierDurationData = \
             {0x4A45A125u, 0x00000000u, { kBarrierDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_radius: 1200.0f
    static constexpr float kBarrierRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kBarrierRadiusData = \
             {0x91F8792Bu, 0x00000000u, { kBarrierRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 0.0f
    static constexpr float kBonusAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_block_creep: 425.0f
    static constexpr float kBarrierBlockCreepLevels[] = {425.0f};
    static constexpr ::dota::SpecialData kBarrierBlockCreepData = \
             {0x79BBC4F0u, 0x00000000u, { kBarrierBlockCreepLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// CrimsonGuard — `item_crimson_guard`.
    /// Target: CNoTargetItem
class CrimsonGuard : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::CrimsonGuard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_health_regen: 9.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// block_damage_melee: 75.0
    Special<float> BlockDamageMelee() const noexcept { return Special<float>{h_, &kBlockDamageMeleeData}; }
    /// block_damage_ranged: 50.0
    Special<float> BlockDamageRanged() const noexcept { return Special<float>{h_, &kBlockDamageRangedData}; }
    /// block_chance: 60.0
    Special<float> BlockChance() const noexcept { return Special<float>{h_, &kBlockChanceData}; }
    /// duration: 7.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_aoe_radius: 1200.0
    Special<dota::Distance> BonusAoeRadius() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeRadiusData}; }
    /// block_damage_active: 70.0
    Special<float> BlockDamageActive() const noexcept { return Special<float>{h_, &kBlockDamageActiveData}; }
    /// block_chance_active: 100.0
    Special<float> BlockChanceActive() const noexcept { return Special<float>{h_, &kBlockChanceActiveData}; }
    /// block_penalty_ranged: 25.0
    Special<float> BlockPenaltyRanged() const noexcept { return Special<float>{h_, &kBlockPenaltyRangedData}; }
    /// max_hp_pct: 2.0
    Special<dota::Percent> MaxHpPct() const noexcept { return Special<dota::Percent>{h_, &kMaxHpPctData}; }
    /// add_nostack_debuff: 1.0
    Special<float> AddNostackDebuff() const noexcept { return Special<float>{h_, &kAddNostackDebuffData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// bonus_aoe_armor: 2.0
    Special<float> BonusAoeArmor() const noexcept { return Special<float>{h_, &kBonusAoeArmorData}; }
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 9.0f
    static constexpr float kBonusHealthRegenLevels[] = {9.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_damage_melee: 75.0f
    static constexpr float kBlockDamageMeleeLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kBlockDamageMeleeData = \
             {0x06A0323Du, 0x00000000u, { kBlockDamageMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_damage_ranged: 50.0f
    static constexpr float kBlockDamageRangedLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBlockDamageRangedData = \
             {0x9405829Cu, 0x00000000u, { kBlockDamageRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_chance: 60.0f
    static constexpr float kBlockChanceLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBlockChanceData = \
             {0xD8EA3C17u, 0x00000000u, { kBlockChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 7.0f
    static constexpr float kDurationLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe_radius: 1200.0f
    static constexpr float kBonusAoeRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kBonusAoeRadiusData = \
             {0x8503A563u, 0x00000000u, { kBonusAoeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_damage_active: 70.0f
    static constexpr float kBlockDamageActiveLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kBlockDamageActiveData = \
             {0xF5953D95u, 0x00000000u, { kBlockDamageActiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_chance_active: 100.0f
    static constexpr float kBlockChanceActiveLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBlockChanceActiveData = \
             {0x76EF1252u, 0x00000000u, { kBlockChanceActiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_penalty_ranged: 25.0f
    static constexpr float kBlockPenaltyRangedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBlockPenaltyRangedData = \
             {0x8BB8B2DAu, 0x00000000u, { kBlockPenaltyRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_hp_pct: 2.0f
    static constexpr float kMaxHpPctLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kMaxHpPctData = \
             {0x5ADA26AAu, 0x00000000u, { kMaxHpPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData add_nostack_debuff: 1.0f
    static constexpr float kAddNostackDebuffLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kAddNostackDebuffData = \
             {0x328FA909u, 0x00000000u, { kAddNostackDebuffLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe_armor: 2.0f
    static constexpr float kBonusAoeArmorLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusAoeArmorData = \
             {0x01F9D5C4u, 0x00000000u, { kBonusAoeArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Mekansm — `item_mekansm`.
    /// Target: CNoTargetItem
class Mekansm : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Mekansm;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// heal_radius: 1200.0
    Special<dota::Distance> HealRadius() const noexcept { return Special<dota::Distance>{h_, &kHealRadiusData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// aura_health_regen: 2.5
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// add_nostack_debuff: 1.0
    Special<float> AddNostackDebuff() const noexcept { return Special<float>{h_, &kAddNostackDebuffData}; }
    // kData heal_radius: 1200.0f
    static constexpr float kHealRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kHealRadiusData = \
             {0x78726712u, 0x00000000u, { kHealRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 2.5f
    static constexpr float kAuraHealthRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData add_nostack_debuff: 1.0f
    static constexpr float kAddNostackDebuffLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kAddNostackDebuffData = \
             {0x328FA909u, 0x00000000u, { kAddNostackDebuffLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GuardianGreaves — `item_guardian_greaves`.
    /// Target: CNoTargetItem
class GuardianGreaves : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GuardianGreaves;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// replenish_mana: 200.0
    Special<dota::Mana> ReplenishMana() const noexcept { return Special<dota::Mana>{h_, &kReplenishManaData}; }
    /// replenish_health: 325.0
    Special<dota::Health> ReplenishHealth() const noexcept { return Special<dota::Health>{h_, &kReplenishHealthData}; }
    /// replenish_radius: 1200.0
    Special<dota::Distance> ReplenishRadius() const noexcept { return Special<dota::Distance>{h_, &kReplenishRadiusData}; }
    /// bonus_movement: 55.0
    Special<float> BonusMovement() const noexcept { return Special<float>{h_, &kBonusMovementData}; }
    /// bonus_mana: 150.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// mana_regen: 1.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// aura_health_regen: 2.5
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// aura_mana_regen: 1.5
    Special<float> AuraManaRegen() const noexcept { return Special<float>{h_, &kAuraManaRegenData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// max_health_pct_heal_amount: 0.0
    Special<float> MaxHealthPctHealAmount() const noexcept { return Special<float>{h_, &kMaxHealthPctHealAmountData}; }
    /// add_nostack_debuff: 1.0
    Special<float> AddNostackDebuff() const noexcept { return Special<float>{h_, &kAddNostackDebuffData}; }
    // kData replenish_mana: 200.0f
    static constexpr float kReplenishManaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kReplenishManaData = \
             {0x345DEF1Du, 0x00000000u, { kReplenishManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData replenish_health: 325.0f
    static constexpr float kReplenishHealthLevels[] = {325.0f};
    static constexpr ::dota::SpecialData kReplenishHealthData = \
             {0x8D8FF948u, 0x00000000u, { kReplenishHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData replenish_radius: 1200.0f
    static constexpr float kReplenishRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kReplenishRadiusData = \
             {0xC8D92790u, 0x00000000u, { kReplenishRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement: 55.0f
    static constexpr float kBonusMovementLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusMovementData = \
             {0x72904514u, 0x00000000u, { kBonusMovementLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 150.0f
    static constexpr float kBonusManaLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 1.0f
    static constexpr float kManaRegenLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 2.5f
    static constexpr float kAuraHealthRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_mana_regen: 1.5f
    static constexpr float kAuraManaRegenLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kAuraManaRegenData = \
             {0x2A63AF5Eu, 0x00000000u, { kAuraManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_health_pct_heal_amount: 0.0f
    static constexpr float kMaxHealthPctHealAmountLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMaxHealthPctHealAmountData = \
             {0x2170D608u, 0x00000000u, { kMaxHealthPctHealAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData add_nostack_debuff: 1.0f
    static constexpr float kAddNostackDebuffLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kAddNostackDebuffData = \
             {0x328FA909u, 0x00000000u, { kAddNostackDebuffLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RodOfAtos — `item_rod_of_atos`.
    /// Target: CTargetedUnitItem
class RodOfAtos : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::RodOfAtos;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_intellect: 15.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_hp: 275.0
    Special<dota::Health> BonusHp() const noexcept { return Special<dota::Health>{h_, &kBonusHpData}; }
    /// duration: 2.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData bonus_intellect: 15.0f
    static constexpr float kBonusIntellectLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp: 275.0f
    static constexpr float kBonusHpLevels[] = {275.0f};
    static constexpr ::dota::SpecialData kBonusHpData = \
             {0x9B7F0961u, 0x00000000u, { kBonusHpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 2.0f
    static constexpr float kDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Gleipnir — `gleipnir`.
    /// Target: CTargetedPointItem
class Gleipnir : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Gleipnir;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    Distance RootRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Special<dota::Distance> ChainRadius() const noexcept { return Special<dota::Distance>{h_, &kChainRadiusData}; }
    /// bonus_hp: 450.0
    Special<dota::Health> BonusHp() const noexcept { return Special<dota::Health>{h_, &kBonusHpData}; }
    /// bonus_mana: 200.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_intellect: 20.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_aoe: 60.0
    Special<dota::Distance> BonusAoe() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeData}; }
    /// radius_tooltip: 400.0
    Special<float> RadiusTooltip() const noexcept { return Special<float>{h_, &kRadiusTooltipData}; }
    /// duration: 2.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }

    [[deprecated("Use RootRadius()")]] Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    static constexpr ::dota::SpecialData kChainRadiusData = \
             {0xFC604A29u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp: 450.0f
    static constexpr float kBonusHpLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusHpData = \
             {0x9B7F0961u, 0x00000000u, { kBonusHpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 200.0f
    static constexpr float kBonusManaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 20.0f
    static constexpr float kBonusIntellectLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe: 60.0f
    static constexpr float kBonusAoeLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBonusAoeData = \
             {0x297B5BA8u, 0x00000000u, { kBonusAoeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius_tooltip: 400.0f
    static constexpr float kRadiusTooltipLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kRadiusTooltipData = \
             {0xCEECBA1Fu, 0x00000000u, { kRadiusTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 2.0f
    static constexpr float kDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Nullifier — `item_nullifier`.
    /// Target: CTargetedUnitItem
class Nullifier : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Nullifier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// projectile_speed: 1800.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    /// bonus_damage: 75.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_regen: 0.0
    Special<float> BonusRegen() const noexcept { return Special<float>{h_, &kBonusRegenData}; }
    /// mute_duration: 4.0
    Special<dota::Duration> MuteDuration() const noexcept { return Special<dota::Duration>{h_, &kMuteDurationData}; }
    /// knockback_reduction: 60.0
    Special<float> KnockbackReduction() const noexcept { return Special<float>{h_, &kKnockbackReductionData}; }
    // kData projectile_speed: 1800.0f
    static constexpr float kProjectileSpeedLevels[] = {1800.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 75.0f
    static constexpr float kBonusDamageLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_regen: 0.0f
    static constexpr float kBonusRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusRegenData = \
             {0xC2A9D1EEu, 0x00000000u, { kBonusRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mute_duration: 4.0f
    static constexpr float kMuteDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kMuteDurationData = \
             {0x02A6E241u, 0x00000000u, { kMuteDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData knockback_reduction: 60.0f
    static constexpr float kKnockbackReductionLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kKnockbackReductionData = \
             {0xCEFB9E72u, 0x00000000u, { kKnockbackReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ShadowBlade — `shadow_blade`.
    /// Target: CNoTargetItem
class ShadowBlade : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ShadowBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_damage: 25.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 35.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// windwalk_duration: 17.0
    Special<dota::Duration> WindwalkDuration() const noexcept { return Special<dota::Duration>{h_, &kWindwalkDurationData}; }
    /// windwalk_movement_speed: 16.0
    Special<float> WindwalkMovementSpeed() const noexcept { return Special<float>{h_, &kWindwalkMovementSpeedData}; }
    /// windwalk_fade_time: 0.3
    Special<dota::Duration> WindwalkFadeTime() const noexcept { return Special<dota::Duration>{h_, &kWindwalkFadeTimeData}; }
    /// windwalk_bonus_damage: 175.0
    Special<dota::Damage> WindwalkBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kWindwalkBonusDamageData}; }
    // kData bonus_damage: 25.0f
    static constexpr float kBonusDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 35.0f
    static constexpr float kBonusAttackSpeedLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_duration: 17.0f
    static constexpr float kWindwalkDurationLevels[] = {17.0f};
    static constexpr ::dota::SpecialData kWindwalkDurationData = \
             {0x88E933B3u, 0x00000000u, { kWindwalkDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_movement_speed: 16.0f
    static constexpr float kWindwalkMovementSpeedLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kWindwalkMovementSpeedData = \
             {0x0D63AC2Eu, 0x00000000u, { kWindwalkMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_fade_time: 0.3f
    static constexpr float kWindwalkFadeTimeLevels[] = {0.3f};
    static constexpr ::dota::SpecialData kWindwalkFadeTimeData = \
             {0x670D00C3u, 0x00000000u, { kWindwalkFadeTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_bonus_damage: 175.0f
    static constexpr float kWindwalkBonusDamageLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kWindwalkBonusDamageData = \
             {0x3CA7BD1Eu, 0x00000000u, { kWindwalkBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SilverEdge — `item_silver_edge`.
    /// Target: CNoTargetItem
class SilverEdge : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::SilverEdge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_damage: 70.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 35.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 0.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_mana_regen: 0.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// windwalk_duration: 17.0
    Special<dota::Duration> WindwalkDuration() const noexcept { return Special<dota::Duration>{h_, &kWindwalkDurationData}; }
    /// windwalk_movement_speed: 18.0
    Special<float> WindwalkMovementSpeed() const noexcept { return Special<float>{h_, &kWindwalkMovementSpeedData}; }
    /// windwalk_fade_time: 0.3
    Special<dota::Duration> WindwalkFadeTime() const noexcept { return Special<dota::Duration>{h_, &kWindwalkFadeTimeData}; }
    /// windwalk_bonus_damage: 300.0
    Special<dota::Damage> WindwalkBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kWindwalkBonusDamageData}; }
    /// backstab_duration: 5.0
    Special<dota::Duration> BackstabDuration() const noexcept { return Special<dota::Duration>{h_, &kBackstabDurationData}; }
    /// max_movement_speed: 200.0
    Special<float> MaxMovementSpeed() const noexcept { return Special<float>{h_, &kMaxMovementSpeedData}; }
    /// visibility_radius: 1025.0
    Special<dota::Distance> VisibilityRadius() const noexcept { return Special<dota::Distance>{h_, &kVisibilityRadiusData}; }
    // kData bonus_damage: 70.0f
    static constexpr float kBonusDamageLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 35.0f
    static constexpr float kBonusAttackSpeedLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 0.0f
    static constexpr float kBonusIntellectLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 0.0f
    static constexpr float kBonusManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_duration: 17.0f
    static constexpr float kWindwalkDurationLevels[] = {17.0f};
    static constexpr ::dota::SpecialData kWindwalkDurationData = \
             {0x88E933B3u, 0x00000000u, { kWindwalkDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_movement_speed: 18.0f
    static constexpr float kWindwalkMovementSpeedLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kWindwalkMovementSpeedData = \
             {0x0D63AC2Eu, 0x00000000u, { kWindwalkMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_fade_time: 0.3f
    static constexpr float kWindwalkFadeTimeLevels[] = {0.3f};
    static constexpr ::dota::SpecialData kWindwalkFadeTimeData = \
             {0x670D00C3u, 0x00000000u, { kWindwalkFadeTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData windwalk_bonus_damage: 300.0f
    static constexpr float kWindwalkBonusDamageLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kWindwalkBonusDamageData = \
             {0x3CA7BD1Eu, 0x00000000u, { kWindwalkBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData backstab_duration: 5.0f
    static constexpr float kBackstabDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBackstabDurationData = \
             {0x7746A73Bu, 0x00000000u, { kBackstabDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_movement_speed: 200.0f
    static constexpr float kMaxMovementSpeedLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kMaxMovementSpeedData = \
             {0xAF1742CFu, 0x00000000u, { kMaxMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData visibility_radius: 1025.0f
    static constexpr float kVisibilityRadiusLevels[] = {1025.0f};
    static constexpr ::dota::SpecialData kVisibilityRadiusData = \
             {0xFD67729Cu, 0x00000000u, { kVisibilityRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Aegis — `item_aegis`.
    /// Target: CPassiveItem
class Aegis : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Aegis;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t KillerTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iKillerTeam); } // m_iKillerTeam
    float EquipTime() const noexcept { return ReadField<float>(schema::FieldId::m_fEquipTime); } // m_fEquipTime
    /// reincarnate_time: 5.0
    Special<dota::Duration> ReincarnateTime() const noexcept { return Special<dota::Duration>{h_, &kReincarnateTimeData}; }
    /// disappear_time: 300.0
    Special<float> DisappearTime() const noexcept { return Special<float>{h_, &kDisappearTimeData}; }
    /// disappear_time_minutes_tooltip: 5.0
    Special<float> DisappearTimeMinutesTooltip() const noexcept { return Special<float>{h_, &kDisappearTimeMinutesTooltipData}; }
    /// disappear_time_turbo: 240.0
    Special<float> DisappearTimeTurbo() const noexcept { return Special<float>{h_, &kDisappearTimeTurboData}; }
    // kData reincarnate_time: 5.0f
    static constexpr float kReincarnateTimeLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kReincarnateTimeData = \
             {0x02B3E0CBu, 0x00000000u, { kReincarnateTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData disappear_time: 300.0f
    static constexpr float kDisappearTimeLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kDisappearTimeData = \
             {0x8CD327CEu, 0x00000000u, { kDisappearTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData disappear_time_minutes_tooltip: 5.0f
    static constexpr float kDisappearTimeMinutesTooltipLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDisappearTimeMinutesTooltipData = \
             {0x0FAF9EB0u, 0x00000000u, { kDisappearTimeMinutesTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData disappear_time_turbo: 240.0f
    static constexpr float kDisappearTimeTurboLevels[] = {240.0f};
    static constexpr ::dota::SpecialData kDisappearTimeTurboData = \
             {0x55CB0009u, 0x00000000u, { kDisappearTimeTurboLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AeonDisk — `item_aeon_disk`.
    /// Target: CPassiveItem
class AeonDisk : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AeonDisk;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t Uses() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nUses); } // m_nUses
    /// max_level: 4.0
    Special<float> MaxLevel() const noexcept { return Special<float>{h_, &kMaxLevelData}; }
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 300.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// health_threshold_pct: 70.0
    Special<dota::Percent> HealthThresholdPct() const noexcept { return Special<dota::Percent>{h_, &kHealthThresholdPctData}; }
    /// status_resistance: 75.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    /// buff_duration: 2.5
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    /// cooldown_duration: 105.0/125.0/145.0/165.0
    Special<dota::Duration> CooldownDuration() const noexcept { return Special<dota::Duration>{h_, &kCooldownDurationData}; }
    /// initial_cooldown: 6.0
    Special<dota::Duration> InitialCooldown() const noexcept { return Special<dota::Duration>{h_, &kInitialCooldownData}; }
    // kData max_level: 4.0f
    static constexpr float kMaxLevelLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kMaxLevelData = \
             {0x82DC2AE0u, 0x00000000u, { kMaxLevelLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 300.0f
    static constexpr float kBonusManaLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_threshold_pct: 70.0f
    static constexpr float kHealthThresholdPctLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kHealthThresholdPctData = \
             {0xD6A127ABu, 0x00000000u, { kHealthThresholdPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 75.0f
    static constexpr float kStatusResistanceLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 2.5f
    static constexpr float kShieldDurationLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cooldown_duration: 105.0f/125.0f/145.0f/165.0f
    static constexpr float kCooldownDurationLevels[] = {105.0f, 125.0f, 145.0f, 165.0f};
    static constexpr ::dota::SpecialData kCooldownDurationData = \
             {0x82B8507Du, 0x00000000u, { kCooldownDurationLevels, 4 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData initial_cooldown: 6.0f
    static constexpr float kInitialCooldownLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kInitialCooldownData = \
             {0xDA89079Du, 0x00000000u, { kInitialCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AetherLens — `item_aether_lens`.
    /// Target: CPassiveItem
class AetherLens : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AetherLens;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 300.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_mana_regen: 2.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// cast_range_bonus: 200.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    // kData bonus_mana: 300.0f
    static constexpr float kBonusManaLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.5f
    static constexpr float kBonusManaRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_bonus: 200.0f
    static constexpr float kCastRangeBonusLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AetherialHalo — `item_aetherial_halo`.
    /// Target: CPassiveItem
class AetherialHalo : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AetherialHalo;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// AghanimsShard — `item_aghanims_shard`.
    /// Target: CPassiveItem
class AghanimsShard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AghanimsShard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    bool HasMultipleOptions() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasMultipleOptions); } // m_bHasMultipleOptions
};

    /// AghanimsShardRoshan — `item_aghanims_shard_roshan`.
    /// Target: CNoTargetItem
class AghanimsShardRoshan : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::AghanimsShardRoshan;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// AncientGuardian — `item_ancient_guardian`.
    /// Target: CPassiveItem
class AncientGuardian : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AncientGuardian;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// radius: 2000.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// extra_bonus_damage: 50.0
    Special<dota::Damage> ExtraBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kExtraBonusDamageData}; }
    /// bonus_damage: 50.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData radius: 2000.0f
    static constexpr float kRadiusLevels[] = {2000.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData extra_bonus_damage: 50.0f
    static constexpr float kExtraBonusDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kExtraBonusDamageData = \
             {0xFEFE60FBu, 0x00000000u, { kExtraBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 50.0f
    static constexpr float kBonusDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AncientJanggo — `item_ancient_janggo`.
    /// Target: CNoTargetItem
class AncientJanggo : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::AncientJanggo;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// radius: 1200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// aura_movement_speed: 15.0
    Special<float> AuraMovementSpeed() const noexcept { return Special<float>{h_, &kAuraMovementSpeedData}; }
    /// aura_health_regen: 2.5
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// bonus_str: 8.0
    Special<float> BonusStr() const noexcept { return Special<float>{h_, &kBonusStrData}; }
    /// bonus_int: 0.0
    Special<float> BonusInt() const noexcept { return Special<float>{h_, &kBonusIntData}; }
    /// bonus_attack_speed_pct: 35.0
    Special<dota::Percent> BonusAttackSpeedPct() const noexcept { return Special<dota::Percent>{h_, &kBonusAttackSpeedPctData}; }
    /// bonus_movement_speed_pct: 13.0
    Special<dota::Percent> BonusMovementSpeedPct() const noexcept { return Special<dota::Percent>{h_, &kBonusMovementSpeedPctData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// charges_tooltip: 8.0
    Special<float> ChargesTooltip() const noexcept { return Special<float>{h_, &kChargesTooltipData}; }
    // kData radius: 1200.0f
    static constexpr float kRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_movement_speed: 15.0f
    static constexpr float kAuraMovementSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kAuraMovementSpeedData = \
             {0x3EE1892Au, 0x00000000u, { kAuraMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 2.5f
    static constexpr float kAuraHealthRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_str: 8.0f
    static constexpr float kBonusStrLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusStrData = \
             {0xB52088BCu, 0x00000000u, { kBonusStrLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_int: 0.0f
    static constexpr float kBonusIntLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntData = \
             {0x738697A2u, 0x00000000u, { kBonusIntLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed_pct: 35.0f
    static constexpr float kBonusAttackSpeedPctLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedPctData = \
             {0x54D2479Du, 0x00000000u, { kBonusAttackSpeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed_pct: 13.0f
    static constexpr float kBonusMovementSpeedPctLevels[] = {13.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedPctData = \
             {0xF1D05BF4u, 0x00000000u, { kBonusMovementSpeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData charges_tooltip: 8.0f
    static constexpr float kChargesTooltipLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kChargesTooltipData = \
             {0x65AAE9FAu, 0x00000000u, { kChargesTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AncientPerseverance — `item_ancient_perseverance`.
    /// Target: CPassiveItem
class AncientPerseverance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AncientPerseverance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AngelsDemise — `item_angels_demise`.
    /// Target: CPassiveItem
class AngelsDemise : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AngelsDemise;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 450.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_all_stats: 8.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health_regen: 7.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 3.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// slow: 30.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// slow_duration: 4.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// bonus_spell_damage: 250.0
    Special<dota::Damage> BonusSpellDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusSpellDamageData}; }
    // kData bonus_health: 450.0f
    static constexpr float kBonusHealthLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 450.0f
    static constexpr float kBonusManaLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 8.0f
    static constexpr float kBonusAllStatsLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 7.0f
    static constexpr float kBonusHealthRegenLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 3.0f
    static constexpr float kBonusManaRegenLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 30.0f
    static constexpr float kSlowLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 4.0f
    static constexpr float kSlowDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_damage: 250.0f
    static constexpr float kBonusSpellDamageLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusSpellDamageData = \
             {0x5C53430Bu, 0x00000000u, { kBonusSpellDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Apex — `item_apex`.
    /// Target: CPassiveItem
class Apex : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Apex;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// primary_stat: 40.0
    Special<float> PrimaryStat() const noexcept { return Special<float>{h_, &kPrimaryStatData}; }
    /// primary_stat_universal: 24.0
    Special<float> PrimaryStatUniversal() const noexcept { return Special<float>{h_, &kPrimaryStatUniversalData}; }
    // kData primary_stat: 40.0f
    static constexpr float kPrimaryStatLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kPrimaryStatData = \
             {0xC8B367E8u, 0x00000000u, { kPrimaryStatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData primary_stat_universal: 24.0f
    static constexpr float kPrimaryStatUniversalLevels[] = {24.0f};
    static constexpr ::dota::SpecialData kPrimaryStatUniversalData = \
             {0xEF3B931Au, 0x00000000u, { kPrimaryStatUniversalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ArcaneBlink — `item_arcane_blink`.
    /// Target: CTargetedPointItem
class ArcaneBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::ArcaneBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// mana_amount: 100.0
    Special<dota::Mana> ManaAmount() const noexcept { return Special<dota::Mana>{h_, &kManaAmountData}; }
    /// blink_range: 1400.0
    Special<dota::Distance> BlinkRange() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeData}; }
    /// blink_damage_cooldown: 3.0
    Special<dota::Duration> BlinkDamageCooldown() const noexcept { return Special<dota::Duration>{h_, &kBlinkDamageCooldownData}; }
    /// blink_range_clamp: 1120.0
    Special<dota::Distance> BlinkRangeClamp() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeClampData}; }
    /// bonus_intellect: 25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// debuff_amp: 0.0
    Special<float> DebuffAmp() const noexcept { return Special<float>{h_, &kDebuffAmpData}; }
    /// duration: 0.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData mana_amount: 100.0f
    static constexpr float kManaAmountLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kManaAmountData = \
             {0x2A256B7Bu, 0x00000000u, { kManaAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_range: 1400.0f
    static constexpr float kBlinkRangeLevels[] = {1400.0f};
    static constexpr ::dota::SpecialData kBlinkRangeData = \
             {0xDA0CDCEFu, 0x00000000u, { kBlinkRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_damage_cooldown: 3.0f
    static constexpr float kBlinkDamageCooldownLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBlinkDamageCooldownData = \
             {0x3A857681u, 0x00000000u, { kBlinkDamageCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_range_clamp: 1120.0f
    static constexpr float kBlinkRangeClampLevels[] = {1120.0f};
    static constexpr ::dota::SpecialData kBlinkRangeClampData = \
             {0x31551FDFu, 0x00000000u, { kBlinkRangeClampLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 25.0f
    static constexpr float kBonusIntellectLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_amp: 0.0f
    static constexpr float kDebuffAmpLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDebuffAmpData = \
             {0x26923BB6u, 0x00000000u, { kDebuffAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 0.0f
    static constexpr float kDurationLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ArcaneRing — `item_arcane_ring`.
    /// Target: CNoTargetItem
class ArcaneRing : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ArcaneRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// mana_restore: 30.0
    Special<dota::Mana> ManaRestore() const noexcept { return Special<dota::Mana>{h_, &kManaRestoreData}; }
    /// radius: 1200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// bonus_intelligence: 0.0
    Special<float> BonusIntelligence() const noexcept { return Special<float>{h_, &kBonusIntelligenceData}; }
    /// mana_restore_pct: 3.0
    Special<dota::Percent> ManaRestorePct() const noexcept { return Special<dota::Percent>{h_, &kManaRestorePctData}; }
    // kData mana_restore: 30.0f
    static constexpr float kManaRestoreLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kManaRestoreData = \
             {0xF1149417u, 0x00000000u, { kManaRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius: 1200.0f
    static constexpr float kRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intelligence: 0.0f
    static constexpr float kBonusIntelligenceLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntelligenceData = \
             {0xEEB54EF6u, 0x00000000u, { kBonusIntelligenceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_restore_pct: 3.0f
    static constexpr float kManaRestorePctLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kManaRestorePctData = \
             {0xE914312Fu, 0x00000000u, { kManaRestorePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ArcaneScout — `item_arcane_scout`.
    /// Target: CPassiveItem
class ArcaneScout : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ArcaneScout;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Armlet — `item_armlet`.
    /// Target: CToggleItem
class Armlet : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Armlet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CToggleItem;
    using Base::Base;
    float LastActivateTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastActivateTime); } // m_flLastActivateTime
    float LastDeactivateTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastDeactivateTime); } // m_flLastDeactivateTime
    /// toggle_cooldown: 0.036
    Special<dota::Duration> ToggleCooldown() const noexcept { return Special<dota::Duration>{h_, &kToggleCooldownData}; }
    /// bonus_damage: 15.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 25.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_health_regen: 5.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// unholy_bonus_damage: 35.0
    Special<dota::Damage> UnholyBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kUnholyBonusDamageData}; }
    /// unholy_bonus_strength: 25.0
    Special<float> UnholyBonusStrength() const noexcept { return Special<float>{h_, &kUnholyBonusStrengthData}; }
    /// unholy_bonus_armor: 4.0
    Special<float> UnholyBonusArmor() const noexcept { return Special<float>{h_, &kUnholyBonusArmorData}; }
    /// unholy_bonus_slow_resistance: 0.0
    Special<float> UnholyBonusSlowResistance() const noexcept { return Special<float>{h_, &kUnholyBonusSlowResistanceData}; }
    /// unholy_health_drain_per_second: 45.0
    Special<float> UnholyHealthDrainPerSecond() const noexcept { return Special<float>{h_, &kUnholyHealthDrainPerSecondData}; }
    // kData toggle_cooldown: 0.036f
    static constexpr float kToggleCooldownLevels[] = {0.036f};
    static constexpr ::dota::SpecialData kToggleCooldownData = \
             {0xF3260C47u, 0x00000000u, { kToggleCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 15.0f
    static constexpr float kBonusDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 25.0f
    static constexpr float kBonusAttackSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 5.0f
    static constexpr float kBonusHealthRegenLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_damage: 35.0f
    static constexpr float kUnholyBonusDamageLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kUnholyBonusDamageData = \
             {0x4E75C428u, 0x00000000u, { kUnholyBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_strength: 25.0f
    static constexpr float kUnholyBonusStrengthLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kUnholyBonusStrengthData = \
             {0x0B242AC8u, 0x00000000u, { kUnholyBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_armor: 4.0f
    static constexpr float kUnholyBonusArmorLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kUnholyBonusArmorData = \
             {0x432BBC7Cu, 0x00000000u, { kUnholyBonusArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_slow_resistance: 0.0f
    static constexpr float kUnholyBonusSlowResistanceLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kUnholyBonusSlowResistanceData = \
             {0x9E05C558u, 0x00000000u, { kUnholyBonusSlowResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_health_drain_per_second: 45.0f
    static constexpr float kUnholyHealthDrainPerSecondLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kUnholyHealthDrainPerSecondData = \
             {0x7F73CA6Fu, 0x00000000u, { kUnholyHealthDrainPerSecondLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AsceticCap — `item_ascetic_cap`.
    /// Target: CPassiveItem
class AsceticCap : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AsceticCap;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// hp_regen: 0.0
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen: 0.0f
    static constexpr float kHpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AshLegionShield — `item_ash_legion_shield`.
    /// Target: CNoTargetItem
class AshLegionShield : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::AshLegionShield;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// slow: 20.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// block_amount: 180.0
    Special<float> BlockAmount() const noexcept { return Special<float>{h_, &kBlockAmountData}; }
    /// block_radius: 800.0
    Special<dota::Distance> BlockRadius() const noexcept { return Special<dota::Distance>{h_, &kBlockRadiusData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData slow: 20.0f
    static constexpr float kSlowLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_amount: 180.0f
    static constexpr float kBlockAmountLevels[] = {180.0f};
    static constexpr ::dota::SpecialData kBlockAmountData = \
             {0xE83A6B23u, 0x00000000u, { kBlockAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_radius: 800.0f
    static constexpr float kBlockRadiusLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kBlockRadiusData = \
             {0x2F791175u, 0x00000000u, { kBlockRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AssassinsDagger — `item_assassins_dagger`.
    /// Target: CPassiveItem
class AssassinsDagger : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AssassinsDagger;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Assault — `item_assault`.
    /// Target: CPassiveItem
class Assault : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Assault;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 30.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// aura_attack_speed: 30.0
    Special<float> AuraAttackSpeed() const noexcept { return Special<float>{h_, &kAuraAttackSpeedData}; }
    /// aura_positive_armor: 5.0
    Special<float> AuraPositiveArmor() const noexcept { return Special<float>{h_, &kAuraPositiveArmorData}; }
    /// aura_negative_armor: -5.0
    Special<float> AuraNegativeArmor() const noexcept { return Special<float>{h_, &kAuraNegativeArmorData}; }
    // kData bonus_attack_speed: 30.0f
    static constexpr float kBonusAttackSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_attack_speed: 30.0f
    static constexpr float kAuraAttackSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kAuraAttackSpeedData = \
             {0x21838B37u, 0x00000000u, { kAuraAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_positive_armor: 5.0f
    static constexpr float kAuraPositiveArmorLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kAuraPositiveArmorData = \
             {0x98241798u, 0x00000000u, { kAuraPositiveArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_negative_armor: -5.0f
    static constexpr float kAuraNegativeArmorLevels[] = {-5.0f};
    static constexpr ::dota::SpecialData kAuraNegativeArmorData = \
             {0x9CAB3E90u, 0x00000000u, { kAuraNegativeArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AvianasFeather — `item_avianas_feather`.
    /// Target: CPassiveItem
class AvianasFeather : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AvianasFeather;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// evasion: 25.0
    Special<float> Evasion() const noexcept { return Special<float>{h_, &kEvasionData}; }
    /// move_speed: 30.0
    Special<float> MoveSpeed() const noexcept { return Special<float>{h_, &kMoveSpeedData}; }
    /// flight_threshold: 30.0
    Special<float> FlightThreshold() const noexcept { return Special<float>{h_, &kFlightThresholdData}; }
    // kData evasion: 25.0f
    static constexpr float kEvasionLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kEvasionData = \
             {0x51009780u, 0x00000000u, { kEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData move_speed: 30.0f
    static constexpr float kMoveSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kMoveSpeedData = \
             {0xFA93E32Cu, 0x00000000u, { kMoveSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData flight_threshold: 30.0f
    static constexpr float kFlightThresholdLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kFlightThresholdData = \
             {0x2B8969E7u, 0x00000000u, { kFlightThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Ballista — `item_ballista`.
    /// Target: CPassiveItem
class Ballista : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Ballista;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_range_bonus: 250.0
    Special<dota::Distance> AttackRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kAttackRangeBonusData}; }
    /// knockback_distance: 50.0
    Special<dota::Distance> KnockbackDistance() const noexcept { return Special<dota::Distance>{h_, &kKnockbackDistanceData}; }
    /// knockback_duration: 0.2
    Special<dota::Duration> KnockbackDuration() const noexcept { return Special<dota::Duration>{h_, &kKnockbackDurationData}; }
    /// bonus_damage: 50.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData attack_range_bonus: 250.0f
    static constexpr float kAttackRangeBonusLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kAttackRangeBonusData = \
             {0xBB9F2F0Bu, 0x00000000u, { kAttackRangeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData knockback_distance: 50.0f
    static constexpr float kKnockbackDistanceLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kKnockbackDistanceData = \
             {0x4E115542u, 0x00000000u, { kKnockbackDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData knockback_duration: 0.2f
    static constexpr float kKnockbackDurationLevels[] = {0.2f};
    static constexpr ::dota::SpecialData kKnockbackDurationData = \
             {0xAA31E3EDu, 0x00000000u, { kKnockbackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 50.0f
    static constexpr float kBonusDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Barricade — `item_barricade`.
    /// Target: CPassiveItem
class Barricade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Barricade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Basher — `item_basher`.
    /// Target: CPassiveItem
class Basher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Basher;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 30.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_strength: 10.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bash_chance_melee: 25.0
    Special<float> BashChanceMelee() const noexcept { return Special<float>{h_, &kBashChanceMeleeData}; }
    /// bash_chance_ranged: 10.0
    Special<float> BashChanceRanged() const noexcept { return Special<float>{h_, &kBashChanceRangedData}; }
    /// bash_duration: 1.2
    Special<dota::Duration> BashDuration() const noexcept { return Special<dota::Duration>{h_, &kBashDurationData}; }
    /// bash_cooldown: 2.3
    Special<dota::Duration> BashCooldown() const noexcept { return Special<dota::Duration>{h_, &kBashCooldownData}; }
    /// bonus_chance_damage: 100.0
    Special<float> BonusChanceDamage() const noexcept { return Special<float>{h_, &kBonusChanceDamageData}; }
    // kData bonus_damage: 30.0f
    static constexpr float kBonusDamageLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 10.0f
    static constexpr float kBonusStrengthLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_chance_melee: 25.0f
    static constexpr float kBashChanceMeleeLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBashChanceMeleeData = \
             {0x71B43E3Fu, 0x00000000u, { kBashChanceMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_chance_ranged: 10.0f
    static constexpr float kBashChanceRangedLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBashChanceRangedData = \
             {0x3FE68C16u, 0x00000000u, { kBashChanceRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_duration: 1.2f
    static constexpr float kBashDurationLevels[] = {1.2f};
    static constexpr ::dota::SpecialData kBashDurationData = \
             {0x69816020u, 0x00000000u, { kBashDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bash_cooldown: 2.3f
    static constexpr float kBashCooldownLevels[] = {2.3f};
    static constexpr ::dota::SpecialData kBashCooldownData = \
             {0xD3C4FD11u, 0x00000000u, { kBashCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_chance_damage: 100.0f
    static constexpr float kBonusChanceDamageLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusChanceDamageData = \
             {0x0A0A1563u, 0x00000000u, { kBonusChanceDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BeltOfStrength — `item_belt_of_strength`.
    /// Target: CPassiveItem
class BeltOfStrength : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BeltOfStrength;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 6.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    // kData bonus_strength: 6.0f
    static constexpr float kBonusStrengthLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Bfury — `item_bfury`.
    /// Target: CTargetedUnitItem
class Bfury : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Bfury;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_damage: 50.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_health_regen: 7.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 2.75
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// cleave_damage_percent: 60.0
    Special<dota::Percent> CleaveDamagePercent() const noexcept { return Special<dota::Percent>{h_, &kCleaveDamagePercentData}; }
    /// cleave_damage_percent_creep: 40.0
    Special<float> CleaveDamagePercentCreep() const noexcept { return Special<float>{h_, &kCleaveDamagePercentCreepData}; }
    /// quelling_bonus: 10.0
    Special<float> QuellingBonus() const noexcept { return Special<float>{h_, &kQuellingBonusData}; }
    /// quelling_bonus_ranged: 5.0
    Special<float> QuellingBonusRanged() const noexcept { return Special<float>{h_, &kQuellingBonusRangedData}; }
    /// cleave_starting_width: 150.0
    Special<dota::Distance> CleaveStartingWidth() const noexcept { return Special<dota::Distance>{h_, &kCleaveStartingWidthData}; }
    /// cleave_ending_width: 360.0
    Special<dota::Distance> CleaveEndingWidth() const noexcept { return Special<dota::Distance>{h_, &kCleaveEndingWidthData}; }
    /// cleave_distance: 650.0
    Special<dota::Distance> CleaveDistance() const noexcept { return Special<dota::Distance>{h_, &kCleaveDistanceData}; }
    /// upgraded_cleave_bonus: 25.0
    Special<float> UpgradedCleaveBonus() const noexcept { return Special<float>{h_, &kUpgradedCleaveBonusData}; }
    /// upgraded_damage_bonus: 15.0
    Special<dota::Damage> UpgradedDamageBonus() const noexcept { return Special<dota::Damage>{h_, &kUpgradedDamageBonusData}; }
    // kData bonus_damage: 50.0f
    static constexpr float kBonusDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 7.5f
    static constexpr float kBonusHealthRegenLevels[] = {7.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.75f
    static constexpr float kBonusManaRegenLevels[] = {2.75f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cleave_damage_percent: 60.0f
    static constexpr float kCleaveDamagePercentLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kCleaveDamagePercentData = \
             {0x40784AA1u, 0x00000000u, { kCleaveDamagePercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cleave_damage_percent_creep: 40.0f
    static constexpr float kCleaveDamagePercentCreepLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kCleaveDamagePercentCreepData = \
             {0x2FB87837u, 0x00000000u, { kCleaveDamagePercentCreepLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData quelling_bonus: 10.0f
    static constexpr float kQuellingBonusLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kQuellingBonusData = \
             {0xBC79769Eu, 0x00000000u, { kQuellingBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData quelling_bonus_ranged: 5.0f
    static constexpr float kQuellingBonusRangedLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kQuellingBonusRangedData = \
             {0xDB479FA4u, 0x00000000u, { kQuellingBonusRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cleave_starting_width: 150.0f
    static constexpr float kCleaveStartingWidthLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kCleaveStartingWidthData = \
             {0x9D5B407Du, 0x00000000u, { kCleaveStartingWidthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cleave_ending_width: 360.0f
    static constexpr float kCleaveEndingWidthLevels[] = {360.0f};
    static constexpr ::dota::SpecialData kCleaveEndingWidthData = \
             {0x2819577Eu, 0x00000000u, { kCleaveEndingWidthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cleave_distance: 650.0f
    static constexpr float kCleaveDistanceLevels[] = {650.0f};
    static constexpr ::dota::SpecialData kCleaveDistanceData = \
             {0x2D392B49u, 0x00000000u, { kCleaveDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData upgraded_cleave_bonus: 25.0f
    static constexpr float kUpgradedCleaveBonusLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kUpgradedCleaveBonusData = \
             {0x0BB9496Eu, 0x00000000u, { kUpgradedCleaveBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData upgraded_damage_bonus: 15.0f
    static constexpr float kUpgradedDamageBonusLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kUpgradedDamageBonusData = \
             {0xB7CB9747u, 0x00000000u, { kUpgradedDamageBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BlackGrimoire — `item_black_grimoire`.
    /// Target: CPassiveItem
class BlackGrimoire : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BlackGrimoire;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// xp_per_charge: 200.0
    Special<float> XpPerCharge() const noexcept { return Special<float>{h_, &kXpPerChargeData}; }
    // kData xp_per_charge: 200.0f
    static constexpr float kXpPerChargeLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kXpPerChargeData = \
             {0x1C457196u, 0x00000000u, { kXpPerChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BlackPowderBag — `item_black_powder_bag`.
    /// Target: CPassiveItem
class BlackPowderBag : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BlackPowderBag;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// radius: 400.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// damage: 250.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// blind_duration: 2.0
    Special<dota::Duration> BlindDuration() const noexcept { return Special<dota::Duration>{h_, &kBlindDurationData}; }
    /// blind_pct: 100.0
    Special<dota::Percent> BlindPct() const noexcept { return Special<dota::Percent>{h_, &kBlindPctData}; }
    // kData radius: 400.0f
    static constexpr float kRadiusLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 250.0f
    static constexpr float kDamageLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blind_duration: 2.0f
    static constexpr float kBlindDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBlindDurationData = \
             {0xCD0AF3E1u, 0x00000000u, { kBlindDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blind_pct: 100.0f
    static constexpr float kBlindPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBlindPctData = \
             {0x504C59ACu, 0x00000000u, { kBlindPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BladeMail — `item_blade_mail`.
    /// Target: CNoTargetItem
class BladeMail : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::BladeMail;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_damage: 15.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_intellect: 0.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// duration: 5.5
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// passive_reflection_constant: 10.0
    Special<float> PassiveReflectionConstant() const noexcept { return Special<float>{h_, &kPassiveReflectionConstantData}; }
    /// passive_reflection_pct: 15.0
    Special<dota::Percent> PassiveReflectionPct() const noexcept { return Special<dota::Percent>{h_, &kPassiveReflectionPctData}; }
    /// active_reflection_pct: 85.0
    Special<dota::Percent> ActiveReflectionPct() const noexcept { return Special<dota::Percent>{h_, &kActiveReflectionPctData}; }
    // kData bonus_damage: 15.0f
    static constexpr float kBonusDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 0.0f
    static constexpr float kBonusIntellectLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 5.5f
    static constexpr float kDurationLevels[] = {5.5f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData passive_reflection_constant: 10.0f
    static constexpr float kPassiveReflectionConstantLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kPassiveReflectionConstantData = \
             {0xF9D94C2Fu, 0x00000000u, { kPassiveReflectionConstantLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData passive_reflection_pct: 15.0f
    static constexpr float kPassiveReflectionPctLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kPassiveReflectionPctData = \
             {0xC0562F26u, 0x00000000u, { kPassiveReflectionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_reflection_pct: 85.0f
    static constexpr float kActiveReflectionPctLevels[] = {85.0f};
    static constexpr ::dota::SpecialData kActiveReflectionPctData = \
             {0x7914AD35u, 0x00000000u, { kActiveReflectionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BladeOfAlacrity — `item_blade_of_alacrity`.
    /// Target: CPassiveItem
class BladeOfAlacrity : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BladeOfAlacrity;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 10.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    // kData bonus_agility: 10.0f
    static constexpr float kBonusAgilityLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BladesOfAttack — `item_blades_of_attack`.
    /// Target: CPassiveItem
class BladesOfAttack : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BladesOfAttack;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 9.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_damage: 9.0f
    static constexpr float kBonusDamageLevels[] = {9.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BlightStone — `item_blight_stone`.
    /// Target: CPassiveItem
class BlightStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BlightStone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// corruption_armor: -2.0
    Special<float> CorruptionArmor() const noexcept { return Special<float>{h_, &kCorruptionArmorData}; }
    /// corruption_duration: 3.0
    Special<dota::Duration> CorruptionDuration() const noexcept { return Special<dota::Duration>{h_, &kCorruptionDurationData}; }
    // kData corruption_armor: -2.0f
    static constexpr float kCorruptionArmorLevels[] = {-2.0f};
    static constexpr ::dota::SpecialData kCorruptionArmorData = \
             {0x91F88DC0u, 0x00000000u, { kCorruptionArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData corruption_duration: 3.0f
    static constexpr float kCorruptionDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kCorruptionDurationData = \
             {0xF80E5109u, 0x00000000u, { kCorruptionDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BlightedSpirit — `item_blighted_spirit`.
    /// Target: CPassiveItem
class BlightedSpirit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BlightedSpirit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Blink — `item_blink`.
    /// Target: CTargetedPointItem
class Blink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Blink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// blink_range: 1200.0
    Special<dota::Distance> BlinkRange() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeData}; }
    /// blink_damage_cooldown: 3.0
    Special<dota::Duration> BlinkDamageCooldown() const noexcept { return Special<dota::Duration>{h_, &kBlinkDamageCooldownData}; }
    /// blink_range_clamp: 960.0
    Special<dota::Distance> BlinkRangeClamp() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeClampData}; }
    // kData blink_range: 1200.0f
    static constexpr float kBlinkRangeLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kBlinkRangeData = \
             {0xDA0CDCEFu, 0x00000000u, { kBlinkRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_damage_cooldown: 3.0f
    static constexpr float kBlinkDamageCooldownLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBlinkDamageCooldownData = \
             {0x3A857681u, 0x00000000u, { kBlinkDamageCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_range_clamp: 960.0f
    static constexpr float kBlinkRangeClampLevels[] = {960.0f};
    static constexpr ::dota::SpecialData kBlinkRangeClampData = \
             {0x31551FDFu, 0x00000000u, { kBlinkRangeClampLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BlitzKnuckles — `item_blitz_knuckles`.
    /// Target: CPassiveItem
class BlitzKnuckles : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BlitzKnuckles;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 35.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData bonus_attack_speed: 35.0f
    static constexpr float kBonusAttackSpeedLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BloodGrenade — `item_blood_grenade`.
    /// Target: CTargetedPointItem
class BloodGrenade : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::BloodGrenade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 300.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// speed: 1100.0
    Special<float> Speed() const noexcept { return Special<float>{h_, &kSpeedData}; }
    /// impact_damage: 50.0
    Special<dota::Damage> ImpactDamage() const noexcept { return Special<dota::Damage>{h_, &kImpactDamageData}; }
    /// movespeed_slow: -15.0
    Special<float> MovespeedSlow() const noexcept { return Special<float>{h_, &kMovespeedSlowData}; }
    /// bonus_health: 50.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// damage_over_time: 15.0
    Special<float> DamageOverTime() const noexcept { return Special<float>{h_, &kDamageOverTimeData}; }
    /// tick_rate: 1.0
    Special<float> TickRate() const noexcept { return Special<float>{h_, &kTickRateData}; }
    /// debuff_duration: 5.0
    Special<dota::Duration> DebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kDebuffDurationData}; }
    // kData radius: 300.0f
    static constexpr float kRadiusLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData speed: 1100.0f
    static constexpr float kSpeedLevels[] = {1100.0f};
    static constexpr ::dota::SpecialData kSpeedData = \
             {0x7B80C780u, 0x00000000u, { kSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_damage: 50.0f
    static constexpr float kImpactDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kImpactDamageData = \
             {0xAB1AFCF9u, 0x00000000u, { kImpactDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed_slow: -15.0f
    static constexpr float kMovespeedSlowLevels[] = {-15.0f};
    static constexpr ::dota::SpecialData kMovespeedSlowData = \
             {0xD4750E85u, 0x00000000u, { kMovespeedSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 50.0f
    static constexpr float kBonusHealthLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_over_time: 15.0f
    static constexpr float kDamageOverTimeLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kDamageOverTimeData = \
             {0x3463B721u, 0x00000000u, { kDamageOverTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tick_rate: 1.0f
    static constexpr float kTickRateLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kTickRateData = \
             {0xAB20B273u, 0x00000000u, { kTickRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_duration: 5.0f
    static constexpr float kDebuffDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDebuffDurationData = \
             {0xD61DFD08u, 0x00000000u, { kDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Bloodstone — `item_bloodstone`.
    /// Target: CNoTargetItem
class Bloodstone : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Bloodstone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_health: 625.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_mp_regen: 0.0
    Special<float> BonusMpRegen() const noexcept { return Special<float>{h_, &kBonusMpRegenData}; }
    /// bonus_hp_regen: 0.0
    Special<float> BonusHpRegen() const noexcept { return Special<float>{h_, &kBonusHpRegenData}; }
    /// bonus_intellect: 15.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// spell_lifesteal: 20.0
    Special<float> SpellLifesteal() const noexcept { return Special<float>{h_, &kSpellLifestealData}; }
    /// buff_duration: 5.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    /// spell_lifesteal_while_active: 70.0
    Special<float> SpellLifestealWhileActive() const noexcept { return Special<float>{h_, &kSpellLifestealWhileActiveData}; }
    /// hp_cost: 0.0
    Special<dota::Health> HpCost() const noexcept { return Special<dota::Health>{h_, &kHpCostData}; }
    /// aura_spell_vulnerability: 8.0
    Special<float> AuraSpellVulnerability() const noexcept { return Special<float>{h_, &kAuraSpellVulnerabilityData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    // kData bonus_health: 625.0f
    static constexpr float kBonusHealthLevels[] = {625.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 450.0f
    static constexpr float kBonusManaLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mp_regen: 0.0f
    static constexpr float kBonusMpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusMpRegenData = \
             {0x98354686u, 0x00000000u, { kBonusMpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp_regen: 0.0f
    static constexpr float kBonusHpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHpRegenData = \
             {0x49954543u, 0x00000000u, { kBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 15.0f
    static constexpr float kBonusIntellectLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_lifesteal: 20.0f
    static constexpr float kSpellLifestealLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kSpellLifestealData = \
             {0xADFEBF43u, 0x00000000u, { kSpellLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 5.0f
    static constexpr float kShieldDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_lifesteal_while_active: 70.0f
    static constexpr float kSpellLifestealWhileActiveLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kSpellLifestealWhileActiveData = \
             {0xDE4FF804u, 0x00000000u, { kSpellLifestealWhileActiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_cost: 0.0f
    static constexpr float kHpCostLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHpCostData = \
             {0xC2CCB0EFu, 0x00000000u, { kHpCostLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_spell_vulnerability: 8.0f
    static constexpr float kAuraSpellVulnerabilityLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kAuraSpellVulnerabilityData = \
             {0xD82F7512u, 0x00000000u, { kAuraSpellVulnerabilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BookOfShadows — `item_book_of_shadows`.
    /// Target: CTargetedUnitItem
class BookOfShadows : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::BookOfShadows;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_all_stats: 0.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// night_vision: 400.0
    Special<float> NightVision() const noexcept { return Special<float>{h_, &kNightVisionData}; }
    /// duration: 4.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData bonus_all_stats: 0.0f
    static constexpr float kBonusAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData night_vision: 400.0f
    static constexpr float kNightVisionLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kNightVisionData = \
             {0xE5454F5Au, 0x00000000u, { kNightVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.0f
    static constexpr float kDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Boots — `item_boots`.
    /// Target: CPassiveItem
class Boots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Boots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_movement_speed: 45.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    // kData bonus_movement_speed: 45.0f
    static constexpr float kBonusMovementSpeedLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BootsOfBearing — `item_boots_of_bearing`.
    /// Target: CNoTargetItem
class BootsOfBearing : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfBearing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// radius: 1200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// aura_movement_speed: 15.0
    Special<float> AuraMovementSpeed() const noexcept { return Special<float>{h_, &kAuraMovementSpeedData}; }
    /// aura_health_regen: 2.5
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// bonus_str: 8.0
    Special<float> BonusStr() const noexcept { return Special<float>{h_, &kBonusStrData}; }
    /// bonus_int: 0.0
    Special<float> BonusInt() const noexcept { return Special<float>{h_, &kBonusIntData}; }
    /// bonus_attack_speed_pct: 50.0
    Special<dota::Percent> BonusAttackSpeedPct() const noexcept { return Special<dota::Percent>{h_, &kBonusAttackSpeedPctData}; }
    /// bonus_movement_speed_pct: 15.0
    Special<dota::Percent> BonusMovementSpeedPct() const noexcept { return Special<dota::Percent>{h_, &kBonusMovementSpeedPctData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_movement_speed: 65.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// bonus_health_regen: 18.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_ms_duration: 1.5
    Special<dota::Duration> BonusMsDuration() const noexcept { return Special<dota::Duration>{h_, &kBonusMsDurationData}; }
    // kData radius: 1200.0f
    static constexpr float kRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_movement_speed: 15.0f
    static constexpr float kAuraMovementSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kAuraMovementSpeedData = \
             {0x3EE1892Au, 0x00000000u, { kAuraMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 2.5f
    static constexpr float kAuraHealthRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_str: 8.0f
    static constexpr float kBonusStrLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusStrData = \
             {0xB52088BCu, 0x00000000u, { kBonusStrLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_int: 0.0f
    static constexpr float kBonusIntLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntData = \
             {0x738697A2u, 0x00000000u, { kBonusIntLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed_pct: 50.0f
    static constexpr float kBonusAttackSpeedPctLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedPctData = \
             {0x54D2479Du, 0x00000000u, { kBonusAttackSpeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed_pct: 15.0f
    static constexpr float kBonusMovementSpeedPctLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedPctData = \
             {0xF1D05BF4u, 0x00000000u, { kBonusMovementSpeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 65.0f
    static constexpr float kBonusMovementSpeedLevels[] = {65.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 18.0f
    static constexpr float kBonusHealthRegenLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_ms_duration: 1.5f
    static constexpr float kBonusMsDurationLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kBonusMsDurationData = \
             {0x578638D2u, 0x00000000u, { kBonusMsDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BootsOfElves — `item_boots_of_elves`.
    /// Target: CPassiveItem
class BootsOfElves : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfElves;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 6.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    // kData bonus_agility: 6.0f
    static constexpr float kBonusAgilityLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BottomlessChalice — `item_bottomless_chalice`.
    /// Target: CNoTargetItem
class BottomlessChalice : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::BottomlessChalice;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    int32_t StoredRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStoredRuneType); } // m_iStoredRuneType
    float StoredRuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneTime); } // m_fStoredRuneTime
    float StoredRuneSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneSpawnTime); } // m_fStoredRuneSpawnTime
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// stored_rune_duration: 90.0
    Special<dota::Duration> StoredRuneDuration() const noexcept { return Special<dota::Duration>{h_, &kStoredRuneDurationData}; }
    /// health: 200.0
    Special<dota::Health> Health() const noexcept { return Special<dota::Health>{h_, &kHealthData}; }
    /// mana: 70.0
    Special<dota::Mana> Mana() const noexcept { return Special<dota::Mana>{h_, &kManaData}; }
    /// max_charges_per_kill: 1.0
    Special<float> MaxChargesPerKill() const noexcept { return Special<float>{h_, &kMaxChargesPerKillData}; }
    /// recharge_time: 10.0
    Special<float> RechargeTime() const noexcept { return Special<float>{h_, &kRechargeTimeData}; }
    /// movement_speed: 30.0
    Special<float> MovementSpeed() const noexcept { return Special<float>{h_, &kMovementSpeedData}; }
    /// bonus_intellect: 40.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stored_rune_duration: 90.0f
    static constexpr float kStoredRuneDurationLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kStoredRuneDurationData = \
             {0x5BCBA41Cu, 0x00000000u, { kStoredRuneDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health: 200.0f
    static constexpr float kHealthLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kHealthData = \
             {0x6B98ED8Fu, 0x00000000u, { kHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana: 70.0f
    static constexpr float kManaLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kManaData = \
             {0xD997830Au, 0x00000000u, { kManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_charges_per_kill: 1.0f
    static constexpr float kMaxChargesPerKillLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kMaxChargesPerKillData = \
             {0x2A6B553Cu, 0x00000000u, { kMaxChargesPerKillLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData recharge_time: 10.0f
    static constexpr float kRechargeTimeLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kRechargeTimeData = \
             {0x207D3B30u, 0x00000000u, { kRechargeTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed: 30.0f
    static constexpr float kMovementSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kMovementSpeedData = \
             {0x1F1A79C0u, 0x00000000u, { kMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 40.0f
    static constexpr float kBonusIntellectLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Bracer — `item_bracer`.
    /// Target: CPassiveItem
class Bracer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Bracer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 5.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 2.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 2.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_health_regen: 0.75
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_health: 50.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    // kData bonus_strength: 5.0f
    static constexpr float kBonusStrengthLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 2.0f
    static constexpr float kBonusAgilityLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 2.0f
    static constexpr float kBonusIntellectLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 0.75f
    static constexpr float kBonusHealthRegenLevels[] = {0.75f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 50.0f
    static constexpr float kBonusHealthLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Branches — `item_branches`.
    /// Target: CTargetedPointItem
class Branches : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Branches;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// bonus_all_stats: 1.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// tree_duration: 20.0
    Special<dota::Duration> TreeDuration() const noexcept { return Special<dota::Duration>{h_, &kTreeDurationData}; }
    // kData bonus_all_stats: 1.0f
    static constexpr float kBonusAllStatsLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tree_duration: 20.0f
    static constexpr float kTreeDurationLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kTreeDurationData = \
             {0x04C122D2u, 0x00000000u, { kTreeDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Broadsword — `item_broadsword`.
    /// Target: CPassiveItem
class Broadsword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Broadsword;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 15.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_damage: 15.0f
    static constexpr float kBonusDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BroomHandle — `item_broom_handle`.
    /// Target: CPassiveItem
class BroomHandle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BroomHandle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// melee_attack_range: 50.0
    Special<dota::Distance> MeleeAttackRange() const noexcept { return Special<dota::Distance>{h_, &kMeleeAttackRangeData}; }
    /// bonus_damage: 8.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData melee_attack_range: 50.0f
    static constexpr float kMeleeAttackRangeLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kMeleeAttackRangeData = \
             {0x495FB062u, 0x00000000u, { kMeleeAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 8.0f
    static constexpr float kBonusDamageLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Buckler — `item_buckler`.
    /// Target: CPassiveItem
class Buckler : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Buckler;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// armor: 2.0
    Special<float> Armor() const noexcept { return Special<float>{h_, &kArmorData}; }
    /// bonus_aoe_armor: 1.0
    Special<float> BonusAoeArmor() const noexcept { return Special<float>{h_, &kBonusAoeArmorData}; }
    /// bonus_aoe_radius: 1200.0
    Special<dota::Distance> BonusAoeRadius() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeRadiusData}; }
    // kData armor: 2.0f
    static constexpr float kArmorLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kArmorData = \
             {0xF84984D4u, 0x00000000u, { kArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe_armor: 1.0f
    static constexpr float kBonusAoeArmorLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBonusAoeArmorData = \
             {0x01F9D5C4u, 0x00000000u, { kBonusAoeArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe_radius: 1200.0f
    static constexpr float kBonusAoeRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kBonusAoeRadiusData = \
             {0x8503A563u, 0x00000000u, { kBonusAoeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Bullwhip — `item_bullwhip`.
    /// Target: CTargetedUnitItem
class Bullwhip : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Bullwhip;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// speed: 25.0
    Special<float> Speed() const noexcept { return Special<float>{h_, &kSpeedData}; }
    /// bonus_health_regen: 0.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 0.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// duration: 4.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bullwhip_delay_time: 0.3
    Special<dota::Duration> BullwhipDelayTime() const noexcept { return Special<dota::Duration>{h_, &kBullwhipDelayTimeData}; }
    // kData speed: 25.0f
    static constexpr float kSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSpeedData = \
             {0x7B80C780u, 0x00000000u, { kSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 0.0f
    static constexpr float kBonusHealthRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 0.0f
    static constexpr float kBonusManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.0f
    static constexpr float kDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bullwhip_delay_time: 0.3f
    static constexpr float kBullwhipDelayTimeLevels[] = {0.3f};
    static constexpr ::dota::SpecialData kBullwhipDelayTimeData = \
             {0x6D57C61Eu, 0x00000000u, { kBullwhipDelayTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Butterfly — `item_butterfly`.
    /// Target: CPassiveItem
class Butterfly : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Butterfly;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 30.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_evasion: 30.0
    Special<float> BonusEvasion() const noexcept { return Special<float>{h_, &kBonusEvasionData}; }
    /// bonus_attack_speed: 30.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_damage: 30.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_agility: 30.0f
    static constexpr float kBonusAgilityLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_evasion: 30.0f
    static constexpr float kBonusEvasionLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusEvasionData = \
             {0xFF4F0DA4u, 0x00000000u, { kBonusEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 30.0f
    static constexpr float kBonusAttackSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 30.0f
    static constexpr float kBonusDamageLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};


} // namespace dota::items
