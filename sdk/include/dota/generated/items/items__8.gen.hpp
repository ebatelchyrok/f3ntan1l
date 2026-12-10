#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// VilePhial — `item_vile_phial`.
    /// Target: CPassiveItem
class VilePhial : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VilePhial;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// required_hits: 4.0
    Special<float> RequiredHits() const noexcept { return Special<float>{h_, &kRequiredHitsData}; }
    /// counter_duration: 10.0
    Special<dota::Duration> CounterDuration() const noexcept { return Special<dota::Duration>{h_, &kCounterDurationData}; }
    /// poison_duration: 5.0
    Special<dota::Duration> PoisonDuration() const noexcept { return Special<dota::Duration>{h_, &kPoisonDurationData}; }
    /// damage_per_second: 40.0
    Special<dota::Damage> DamagePerSecond() const noexcept { return Special<dota::Damage>{h_, &kFluxDamagePerSecondData}; }
    /// heal_reduce: 35.0
    Special<float> HealReduce() const noexcept { return Special<float>{h_, &kHealReduceData}; }
    // kData required_hits: 4.0f
    static constexpr float kRequiredHitsLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kRequiredHitsData = \
             {0xEA63B2A3u, 0x00000000u, { kRequiredHitsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData counter_duration: 10.0f
    static constexpr float kCounterDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kCounterDurationData = \
             {0xD633677Cu, 0x00000000u, { kCounterDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData poison_duration: 5.0f
    static constexpr float kPoisonDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kPoisonDurationData = \
             {0xE090A316u, 0x00000000u, { kPoisonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_per_second: 40.0f
    static constexpr float kFluxDamagePerSecondLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kFluxDamagePerSecondData = \
             {0x112E6A81u, 0x00000000u, { kFluxDamagePerSecondLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_reduce: 35.0f
    static constexpr float kHealReduceLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kHealReduceData = \
             {0xF047021Au, 0x00000000u, { kHealReduceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VoidwalkerScythe — `item_voidwalker_scythe`.
    /// Target: CPassiveItem
class VoidwalkerScythe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VoidwalkerScythe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// AghsfortBootsOfTravel — `item_aghsfort_boots_of_travel`.
    /// Target: CPassiveItem
class AghsfortBootsOfTravel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AghsfortBootsOfTravel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// AghsfortBootsOfTravel2 — `aghsfort_boots_of_travel2`.
    /// Target: CPassiveItem
class AghsfortBootsOfTravel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AghsfortBootsOfTravel2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// AghsFortRefresherOrbShard — `item_aghs_fort_refresher_orb_shard`.
    /// Target: CPassiveItem
class AghsFortRefresherOrbShard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AghsFortRefresherOrbShard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Balmhook — `item_balmhook`.
    /// Target: CPassiveItem
class Balmhook : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Balmhook;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health_regen: 12.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// buff_duration: 12.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    // kData bonus_health_regen: 12.0f
    static constexpr float kBonusHealthRegenLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 12.0f
    static constexpr float kShieldDurationLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Battlefury — `item_battlefury`.
    /// Target: CPassiveItem
class Battlefury : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Battlefury;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BerserkersSabatons — `item_berserkers_sabatons`.
    /// Target: CToggleItem
class BerserkersSabatons : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::BerserkersSabatons;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CToggleItem;
    using Base::Base;
    /// bonus_movement_speed_ranged: 45.0
    Special<float> BonusMovementSpeedRanged() const noexcept { return Special<float>{h_, &kBonusMovementSpeedRangedData}; }
    /// bonus_movement_speed_melee: 55.0
    Special<float> BonusMovementSpeedMelee() const noexcept { return Special<float>{h_, &kBonusMovementSpeedMeleeData}; }
    /// bonus_damage: 40.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 30.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_health_regen: 5.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// phase_movement_speed: 20.0
    Special<float> PhaseMovementSpeed() const noexcept { return Special<float>{h_, &kPhaseMovementSpeedData}; }
    /// phase_movement_speed_range: 10.0
    Special<float> PhaseMovementSpeedRange() const noexcept { return Special<float>{h_, &kPhaseMovementSpeedRangeData}; }
    /// unholy_bonus_damage: 40.0
    Special<dota::Damage> UnholyBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kUnholyBonusDamageData}; }
    /// unholy_bonus_strength: 30.0
    Special<float> UnholyBonusStrength() const noexcept { return Special<float>{h_, &kUnholyBonusStrengthData}; }
    /// unholy_bonus_armor: 5.0
    Special<float> UnholyBonusArmor() const noexcept { return Special<float>{h_, &kUnholyBonusArmorData}; }
    /// unholy_bonus_slow_resistance: 40.0
    Special<float> UnholyBonusSlowResistance() const noexcept { return Special<float>{h_, &kUnholyBonusSlowResistanceData}; }
    /// unholy_health_drain_per_second: 45.0
    Special<float> UnholyHealthDrainPerSecond() const noexcept { return Special<float>{h_, &kUnholyHealthDrainPerSecondData}; }
    /// unholy_health_drain_pct_per_second: 0.0
    Special<float> UnholyHealthDrainPctPerSecond() const noexcept { return Special<float>{h_, &kUnholyHealthDrainPctPerSecondData}; }
    /// toggle_cooldown: 0.036
    Special<dota::Duration> ToggleCooldown() const noexcept { return Special<dota::Duration>{h_, &kToggleCooldownData}; }
    // kData bonus_movement_speed_ranged: 45.0f
    static constexpr float kBonusMovementSpeedRangedLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedRangedData = \
             {0x3959CCB6u, 0x00000000u, { kBonusMovementSpeedRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed_melee: 55.0f
    static constexpr float kBonusMovementSpeedMeleeLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedMeleeData = \
             {0x9926DF5Fu, 0x00000000u, { kBonusMovementSpeedMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 40.0f
    static constexpr float kBonusDamageLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 30.0f
    static constexpr float kBonusAttackSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 5.0f
    static constexpr float kBonusHealthRegenLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData phase_movement_speed: 20.0f
    static constexpr float kPhaseMovementSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kPhaseMovementSpeedData = \
             {0x115441A0u, 0x00000000u, { kPhaseMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData phase_movement_speed_range: 10.0f
    static constexpr float kPhaseMovementSpeedRangeLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kPhaseMovementSpeedRangeData = \
             {0xFA12F6BAu, 0x00000000u, { kPhaseMovementSpeedRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_damage: 40.0f
    static constexpr float kUnholyBonusDamageLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kUnholyBonusDamageData = \
             {0x4E75C428u, 0x00000000u, { kUnholyBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_strength: 30.0f
    static constexpr float kUnholyBonusStrengthLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kUnholyBonusStrengthData = \
             {0x0B242AC8u, 0x00000000u, { kUnholyBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_armor: 5.0f
    static constexpr float kUnholyBonusArmorLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kUnholyBonusArmorData = \
             {0x432BBC7Cu, 0x00000000u, { kUnholyBonusArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_bonus_slow_resistance: 40.0f
    static constexpr float kUnholyBonusSlowResistanceLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kUnholyBonusSlowResistanceData = \
             {0x9E05C558u, 0x00000000u, { kUnholyBonusSlowResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_health_drain_per_second: 45.0f
    static constexpr float kUnholyHealthDrainPerSecondLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kUnholyHealthDrainPerSecondData = \
             {0x7F73CA6Fu, 0x00000000u, { kUnholyHealthDrainPerSecondLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_health_drain_pct_per_second: 0.0f
    static constexpr float kUnholyHealthDrainPctPerSecondLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kUnholyHealthDrainPctPerSecondData = \
             {0xDC0825BFu, 0x00000000u, { kUnholyHealthDrainPctPerSecondLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData toggle_cooldown: 0.036f
    static constexpr float kToggleCooldownLevels[] = {0.036f};
    static constexpr ::dota::SpecialData kToggleCooldownData = \
             {0xF3260C47u, 0x00000000u, { kToggleCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Book — `item_book`.
    /// Target: CPassiveItem
class Book : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Book;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BookAgility — `item_book_agility`.
    /// Target: CPassiveItem
class BookAgility : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BookAgility;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BookIntelligence — `item_book_intelligence`.
    /// Target: CPassiveItem
class BookIntelligence : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BookIntelligence;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BookStrength — `item_book_strength`.
    /// Target: CPassiveItem
class BookStrength : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BookStrength;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BootsOfTravel2 — `boots_of_travel2`.
    /// Target: CPassiveItem
class BootsOfTravel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfTravel2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Brick — `item_brick`.
    /// Target: CTargetedUnitItem
class Brick : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Brick;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// barrier_damage: 200.0
    Special<dota::Damage> BarrierDamage() const noexcept { return Special<dota::Damage>{h_, &kBarrierDamageData}; }
    /// damage: 150.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// projectile_speed: 1400.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    // kData barrier_damage: 200.0f
    static constexpr float kBarrierDamageLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBarrierDamageData = \
             {0x9F9F8C18u, 0x00000000u, { kBarrierDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 150.0f
    static constexpr float kDamageLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_speed: 1400.0f
    static constexpr float kProjectileSpeedLevels[] = {1400.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ConjurersCatalyst — `item_conjurers_catalyst`.
    /// Target: CPassiveItem
class ConjurersCatalyst : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ConjurersCatalyst;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// damage_threshold: 150.0
    Special<float> DamageThreshold() const noexcept { return Special<float>{h_, &kDamageThresholdData}; }
    /// damage_aoe: 300.0
    Special<dota::Distance> DamageAoe() const noexcept { return Special<dota::Distance>{h_, &kDamageAoeData}; }
    /// damage: 80.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// damage_creep: 20.0
    Special<dota::Damage> DamageCreep() const noexcept { return Special<dota::Damage>{h_, &kDamageCreepData}; }
    /// cooldown: 0.1
    Special<dota::Duration> Cooldown() const noexcept { return Special<dota::Duration>{h_, &kCooldownData}; }
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_threshold: 150.0f
    static constexpr float kDamageThresholdLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kDamageThresholdData = \
             {0x9C00B610u, 0x00000000u, { kDamageThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_aoe: 300.0f
    static constexpr float kDamageAoeLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kDamageAoeData = \
             {0x7892D53Cu, 0x00000000u, { kDamageAoeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 80.0f
    static constexpr float kDamageLevels[] = {80.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_creep: 20.0f
    static constexpr float kDamageCreepLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDamageCreepData = \
             {0x09898E32u, 0x00000000u, { kDamageCreepLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cooldown: 0.1f
    static constexpr float kCooldownLevels[] = {0.1f};
    static constexpr ::dota::SpecialData kCooldownData = \
             {0x85D8A7E8u, 0x00000000u, { kCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnchantersBauble — `item_enchanters_bauble`.
    /// Target: CPassiveItem
class EnchantersBauble : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnchantersBauble;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// enchantment_bonus_base: 10.0
    Special<float> EnchantmentBonusBase() const noexcept { return Special<float>{h_, &kEnchantmentBonusBaseData}; }
    /// enchantment_bonus_growth: 35.0
    Special<float> EnchantmentBonusGrowth() const noexcept { return Special<float>{h_, &kEnchantmentBonusGrowthData}; }
    Special<float> CurrentBonus() const noexcept { return Special<float>{h_, &kCurrentBonusData}; }
    // kData enchantment_bonus_base: 10.0f
    static constexpr float kEnchantmentBonusBaseLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kEnchantmentBonusBaseData = \
             {0xA9CDF752u, 0x00000000u, { kEnchantmentBonusBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enchantment_bonus_growth: 35.0f
    static constexpr float kEnchantmentBonusGrowthLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kEnchantmentBonusGrowthData = \
             {0xEC278C50u, 0x00000000u, { kEnchantmentBonusGrowthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    static constexpr ::dota::SpecialData kCurrentBonusData = \
             {0x16E555B2u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementEvolved — `item_enhancement_evolved`.
    /// Target: CPassiveItem
class EnhancementEvolved : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementEvolved;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_potency: 20.0
    Special<float> BonusPotency() const noexcept { return Special<float>{h_, &kBonusPotencyData}; }
    /// primary_stat: 20.0
    Special<float> PrimaryStat() const noexcept { return Special<float>{h_, &kPrimaryStatData}; }
    /// primary_stat_universal: 12.0
    Special<float> PrimaryStatUniversal() const noexcept { return Special<float>{h_, &kPrimaryStatUniversalData}; }
    // kData bonus_potency: 20.0f
    static constexpr float kBonusPotencyLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusPotencyData = \
             {0x7890586Bu, 0x00000000u, { kBonusPotencyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData primary_stat: 20.0f
    static constexpr float kPrimaryStatLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kPrimaryStatData = \
             {0xC8B367E8u, 0x00000000u, { kPrimaryStatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData primary_stat_universal: 12.0f
    static constexpr float kPrimaryStatUniversalLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kPrimaryStatUniversalData = \
             {0xEF3B931Au, 0x00000000u, { kPrimaryStatUniversalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FalconersGlove — `item_falconers_glove`.
    /// Target: CPassiveItem
class FalconersGlove : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FalconersGlove;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Handle ExistingFalcon() const noexcept { return ReadField<Handle>(schema::FieldId::m_hExistingFalcon); } // m_hExistingFalcon
};

    /// ForageBase — `item_forage_base`.
    /// Target: CPassiveItem
class ForageBase : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ForageBase;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// ForageHealth — `item_forage_health`.
    /// Target: CPassiveItem
class ForageHealth : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ForageHealth;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// FurionGoldBag — `item_furion_gold_bag`.
    /// Target: CNoTargetItem
class FurionGoldBag : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FurionGoldBag;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// gold_bag_duration: 15.0
    Special<dota::Duration> GoldBagDuration() const noexcept { return Special<dota::Duration>{h_, &kGoldBagDurationData}; }
    // kData gold_bag_duration: 15.0f
    static constexpr float kGoldBagDurationLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kGoldBagDurationData = \
             {0x8A87244Bu, 0x00000000u, { kGoldBagDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GuardianShell — `item_guardian_shell`.
    /// Target: CPassiveItem
class GuardianShell : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GuardianShell;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Harmonizer — `item_harmonizer`.
    /// Target: CPassiveItem
class Harmonizer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Harmonizer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// manacost_reduction: 7.0
    Special<float> ManacostReduction() const noexcept { return Special<float>{h_, &kManacostReductionData}; }
    /// spell_lifesteal: 9.0
    Special<float> SpellLifesteal() const noexcept { return Special<float>{h_, &kSpellLifestealData}; }
    // kData manacost_reduction: 7.0f
    static constexpr float kManacostReductionLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kManacostReductionData = \
             {0xA9545665u, 0x00000000u, { kManacostReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_lifesteal: 9.0f
    static constexpr float kSpellLifestealLevels[] = {9.0f};
    static constexpr ::dota::SpecialData kSpellLifestealData = \
             {0xADFEBF43u, 0x00000000u, { kSpellLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HelmOfTheHivemind — `item_helm_of_the_hivemind`.
    /// Target: CPassiveItem
class HelmOfTheHivemind : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheHivemind;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_cast_range: 80.0
    Special<dota::Distance> BonusCastRange() const noexcept { return Special<dota::Distance>{h_, &kBonusCastRangeData}; }
    /// cast_range: 120.0
    Special<dota::Distance> CastRange() const noexcept { return Special<dota::Distance>{h_, &kCastRangeData}; }
    /// hp_loss_pct: 8.0
    Special<dota::Percent> HpLossPct() const noexcept { return Special<dota::Percent>{h_, &kHpLossPctData}; }
    // kData bonus_cast_range: 80.0f
    static constexpr float kBonusCastRangeLevels[] = {80.0f};
    static constexpr ::dota::SpecialData kBonusCastRangeData = \
             {0xABCBAB9Cu, 0x00000000u, { kBonusCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range: 120.0f
    static constexpr float kCastRangeLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kCastRangeData = \
             {0x5B11AA98u, 0x00000000u, { kCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_loss_pct: 8.0f
    static constexpr float kHpLossPctLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kHpLossPctData = \
             {0x197805A9u, 0x00000000u, { kHpLossPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MaskCritLifesteal — `item_mask_crit_lifesteal`.
    /// Target: CPassiveItem
class MaskCritLifesteal : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MaskCritLifesteal;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// MaskSpinCrit — `item_mask_spin_crit`.
    /// Target: CPassiveItem
class MaskSpinCrit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MaskSpinCrit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// ObserverWard — `item_observer_ward`.
    /// Target: CPassiveItem
class ObserverWard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ObserverWard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// PartisansBrand — `item_partisans_brand`.
    /// Target: CPassiveItem
class PartisansBrand : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PartisansBrand;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage_pct: 7.0
    Special<dota::Percent> BonusDamagePct() const noexcept { return Special<dota::Percent>{h_, &kBonusDamagePctData}; }
    // kData bonus_damage_pct: 7.0f
    static constexpr float kBonusDamagePctLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusDamagePctData = \
             {0x8048D934u, 0x00000000u, { kBonusDamagePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ProphetsPendulum — `item_prophets_pendulum`.
    /// Target: CPassiveItem
class ProphetsPendulum : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ProphetsPendulum;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// delay_pct: 30.0
    Special<dota::Percent> DelayPct() const noexcept { return Special<dota::Percent>{h_, &kDelayPctData}; }
    /// delay_time: 8.0
    Special<dota::Duration> DelayTime() const noexcept { return Special<dota::Duration>{h_, &kDelayTimeData}; }
    /// damage_interval: 1.0
    Special<dota::Duration> DamageInterval() const noexcept { return Special<dota::Duration>{h_, &kDamageIntervalData}; }
    // kData delay_pct: 30.0f
    static constexpr float kDelayPctLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kDelayPctData = \
             {0x98CBD6F0u, 0x00000000u, { kDelayPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData delay_time: 8.0f
    static constexpr float kDelayTimeLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDelayTimeData = \
             {0xF2A2F2A4u, 0x00000000u, { kDelayTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_interval: 1.0f
    static constexpr float kDamageIntervalLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kDamageIntervalData = \
             {0xEC1DC0F0u, 0x00000000u, { kDamageIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RabbitsFoot — `item_rabbits_foot`.
    /// Target: CPassiveItem
class RabbitsFoot : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RabbitsFoot;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeAetherLens — `item_recipe_aether_lens`.
    /// Target: CPassiveItem
class RecipeAetherLens : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAetherLens;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeApex — `item_recipe_apex`.
    /// Target: CPassiveItem
class RecipeApex : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeApex;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeArcaneBlink — `item_recipe_arcane_blink`.
    /// Target: CPassiveItem
class RecipeArcaneBlink : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArcaneBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBallista — `item_recipe_ballista`.
    /// Target: CPassiveItem
class RecipeBallista : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBallista;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBattlefury — `item_recipe_battlefury`.
    /// Target: CPassiveItem
class RecipeBattlefury : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBattlefury;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBerserkersSabatons — `item_recipe_berserkers_sabatons`.
    /// Target: CPassiveItem
class RecipeBerserkersSabatons : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBerserkersSabatons;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBootsOfTravel2 — `recipe_boots_of_travel2`.
    /// Target: CPassiveItem
class RecipeBootsOfTravel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBootsOfTravel2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBroomHandle — `item_recipe_broom_handle`.
    /// Target: CPassiveItem
class RecipeBroomHandle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBroomHandle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeClumsyNet — `item_recipe_clumsy_net`.
    /// Target: CPassiveItem
class RecipeClumsyNet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeClumsyNet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCrimsonGuard — `item_recipe_crimson_guard`.
    /// Target: CPassiveItem
class RecipeCrimsonGuard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCrimsonGuard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDemonicon — `item_recipe_demonicon`.
    /// Target: CPassiveItem
class RecipeDemonicon : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDemonicon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDiffusalBlade2 — `item_recipe_diffusal_blade2`.
    /// Target: CPassiveItem
class RecipeDiffusalBlade2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDiffusalBlade2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDragonScale — `item_recipe_dragon_scale`.
    /// Target: CPassiveItem
class RecipeDragonScale : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDragonScale;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDragonLance — `item_recipe_dragon_lance`.
    /// Target: CPassiveItem
class RecipeDragonLance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDragonLance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEagleEye — `item_recipe_eagle_eye`.
    /// Target: CPassiveItem
class RecipeEagleEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEagleEye;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEchoSabre — `item_recipe_echo_sabre`.
    /// Target: CPassiveItem
class RecipeEchoSabre : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEchoSabre;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEnchantedQuiver — `item_recipe_enchanted_quiver`.
    /// Target: CPassiveItem
class RecipeEnchantedQuiver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEnchantedQuiver;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEssenceRing — `item_recipe_essence_ring`.
    /// Target: CPassiveItem
class RecipeEssenceRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEssenceRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeExMachina — `item_recipe_ex_machina`.
    /// Target: CPassiveItem
class RecipeExMachina : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeExMachina;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeFadedBroach — `item_recipe_faded_broach`.
    /// Target: CPassiveItem
class RecipeFadedBroach : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeFadedBroach;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeFallenSky — `item_recipe_fallen_sky`.
    /// Target: CPassiveItem
class RecipeFallenSky : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeFallenSky;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeForceBoots — `item_recipe_force_boots`.
    /// Target: CPassiveItem
class RecipeForceBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeForceBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeForceStaff — `item_recipe_force_staff`.
    /// Target: CPassiveItem
class RecipeForceStaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeForceStaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGlimmerCape — `item_recipe_glimmer_cape`.
    /// Target: CPassiveItem
class RecipeGlimmerCape : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGlimmerCape;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGreaterFamango — `item_recipe_greater_famango`.
    /// Target: CPassiveItem
class RecipeGreaterFamango : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGreaterFamango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGreatFamango — `item_recipe_great_famango`.
    /// Target: CPassiveItem
class RecipeGreatFamango : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGreatFamango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGroveBow — `item_recipe_grove_bow`.
    /// Target: CPassiveItem
class RecipeGroveBow : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGroveBow;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGuardianGreaves — `item_recipe_guardian_greaves`.
    /// Target: CPassiveItem
class RecipeGuardianGreaves : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGuardianGreaves;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHarpoon — `item_recipe_harpoon`.
    /// Target: CPassiveItem
class RecipeHarpoon : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHarpoon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHavocHammer — `item_recipe_havoc_hammer`.
    /// Target: CPassiveItem
class RecipeHavocHammer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHavocHammer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHurricanePike — `item_recipe_hurricane_pike`.
    /// Target: CPassiveItem
class RecipeHurricanePike : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHurricanePike;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHydrasBreath — `item_recipe_hydras_breath`.
    /// Target: CPassiveItem
class RecipeHydrasBreath : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHydrasBreath;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeIllusionstsCape — `item_recipe_illusionsts_cape`.
    /// Target: CPassiveItem
class RecipeIllusionstsCape : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeIllusionstsCape;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeIronTalon — `item_recipe_iron_talon`.
    /// Target: CPassiveItem
class RecipeIronTalon : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeIronTalon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeKayaAndSange — `item_recipe_kaya_and_sange`.
    /// Target: CPassiveItem
class RecipeKayaAndSange : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeKayaAndSange;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeKeenOptic — `item_recipe_keen_optic`.
    /// Target: CPassiveItem
class RecipeKeenOptic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeKeenOptic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeLotusOrb — `item_recipe_lotus_orb`.
    /// Target: CPassiveItem
class RecipeLotusOrb : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeLotusOrb;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeMeteorHammer — `item_recipe_meteor_hammer`.
    /// Target: CPassiveItem
class RecipeMeteorHammer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeMeteorHammer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeMindBreaker2 — `item_recipe_mind_breaker2`.
    /// Target: CPassiveItem
class RecipeMindBreaker2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeMindBreaker2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeMoonshard — `item_recipe_moonshard`.
    /// Target: CPassiveItem
class RecipeMoonshard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeMoonshard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeNetherShawl — `item_recipe_nether_shawl`.
    /// Target: CPassiveItem
class RecipeNetherShawl : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeNetherShawl;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeNinjaGear — `item_recipe_ninja_gear`.
    /// Target: CPassiveItem
class RecipeNinjaGear : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeNinjaGear;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeNullifier — `item_recipe_nullifier`.
    /// Target: CPassiveItem
class RecipeNullifier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeNullifier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeOceanHeart — `item_recipe_ocean_heart`.
    /// Target: CPassiveItem
class RecipeOceanHeart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeOceanHeart;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeOctarineCore — `item_recipe_octarine_core`.
    /// Target: CPassiveItem
class RecipeOctarineCore : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeOctarineCore;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeOrbOfDestruction — `item_recipe_orb_of_destruction`.
    /// Target: CPassiveItem
class RecipeOrbOfDestruction : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeOrbOfDestruction;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeOrbOfPestilence — `item_recipe_orb_of_pestilence`.
    /// Target: CPassiveItem
class RecipeOrbOfPestilence : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeOrbOfPestilence;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeOverwhelmingBlink — `item_recipe_overwhelming_blink`.
    /// Target: CPassiveItem
class RecipeOverwhelmingBlink : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeOverwhelmingBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipePaladinSword — `item_recipe_paladin_sword`.
    /// Target: CPassiveItem
class RecipePaladinSword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipePaladinSword;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipePanicButton — `item_recipe_panic_button`.
    /// Target: CPassiveItem
class RecipePanicButton : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipePanicButton;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipePavise — `item_recipe_pavise`.
    /// Target: CPassiveItem
class RecipePavise : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipePavise;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipePirateHat — `item_recipe_pirate_hat`.
    /// Target: CPassiveItem
class RecipePirateHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipePirateHat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeQuickeningCharm — `item_recipe_quickening_charm`.
    /// Target: CPassiveItem
class RecipeQuickeningCharm : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeQuickeningCharm;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeQuicksilverAmulet — `item_recipe_quicksilver_amulet`.
    /// Target: CPassiveItem
class RecipeQuicksilverAmulet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeQuicksilverAmulet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeSeerStone — `item_recipe_seer_stone`.
    /// Target: CPassiveItem
class RecipeSeerStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeSeerStone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeSilverEdge — `item_recipe_silver_edge`.
    /// Target: CPassiveItem
class RecipeSilverEdge : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeSilverEdge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeSolarCrest — `item_recipe_solar_crest`.
    /// Target: CPassiveItem
class RecipeSolarCrest : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeSolarCrest;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeSpecialistsArray — `item_recipe_specialists_array`.
    /// Target: CPassiveItem
class RecipeSpecialistsArray : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeSpecialistsArray;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeStarforge — `item_recipe_starforge`.
    /// Target: CPassiveItem
class RecipeStarforge : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeStarforge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeSwiftBlink — `item_recipe_swift_blink`.
    /// Target: CPassiveItem
class RecipeSwiftBlink : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeSwiftBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeTheLeveller — `item_recipe_the_leveller`.
    /// Target: CPassiveItem
class RecipeTheLeveller : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeTheLeveller;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeTranquilBoots2 — `item_recipe_tranquil_boots2`.
    /// Target: CPassiveItem
class RecipeTranquilBoots2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeTranquilBoots2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeTrident — `item_recipe_trident`.
    /// Target: CPassiveItem
class RecipeTrident : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeTrident;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeTrustyShovel — `item_recipe_trusty_shovel`.
    /// Target: CPassiveItem
class RecipeTrustyShovel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeTrustyShovel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeVermillionRobe — `item_recipe_vermillion_robe`.
    /// Target: CPassiveItem
class RecipeVermillionRobe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeVermillionRobe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeWardDispenser — `item_recipe_ward_dispenser`.
    /// Target: CPassiveItem
class RecipeWardDispenser : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeWardDispenser;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeWoodlandStriders — `item_recipe_woodland_striders`.
    /// Target: CPassiveItem
class RecipeWoodlandStriders : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeWoodlandStriders;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RefresherOrbShard — `item_refresher_orb_shard`.
    /// Target: CPassiveItem
class RefresherOrbShard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RefresherOrbShard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RiftshadowPrism — `item_riftshadow_prism`.
    /// Target: CNoTargetItem
class RiftshadowPrism : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::RiftshadowPrism;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// outgoing_damage: 60.0
    Special<dota::Damage> OutgoingDamage() const noexcept { return Special<dota::Damage>{h_, &kOutgoingDamageData}; }
    /// incoming_damage: 200.0
    Special<float> IncomingDamage() const noexcept { return Special<float>{h_, &kIncomingDamageData}; }
    /// duration: 20.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// health_cost: 4.0
    Special<dota::Health> HealthCost() const noexcept { return Special<dota::Health>{h_, &kHealthCostData}; }
    /// illusion_effectiveness: 100.0
    Special<float> IllusionEffectiveness() const noexcept { return Special<float>{h_, &kIllusionEffectivenessData}; }
    // kData outgoing_damage: 60.0f
    static constexpr float kOutgoingDamageLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kOutgoingDamageData = \
             {0xA34DD64Du, 0x00000000u, { kOutgoingDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData incoming_damage: 200.0f
    static constexpr float kIncomingDamageLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kIncomingDamageData = \
             {0x5420A48Fu, 0x00000000u, { kIncomingDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 20.0f
    static constexpr float kDurationLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_cost: 4.0f
    static constexpr float kHealthCostLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kHealthCostData = \
             {0x7BC01225u, 0x00000000u, { kHealthCostLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_effectiveness: 100.0f
    static constexpr float kIllusionEffectivenessLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kIllusionEffectivenessData = \
             {0x3427A567u, 0x00000000u, { kIllusionEffectivenessLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SentryWard — `item_sentry_ward`.
    /// Target: CPassiveItem
class SentryWard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SentryWard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Spellslinger — `item_spellslinger`.
    /// Target: CPassiveItem
class Spellslinger : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Spellslinger;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// mana_pct: 20.0
    Special<dota::Percent> ManaPct() const noexcept { return Special<dota::Percent>{h_, &kManaPctData}; }
    /// duration: 8.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// restore_tickrate: 2.0
    Special<float> RestoreTickrate() const noexcept { return Special<float>{h_, &kRestoreTickrateData}; }
    // kData mana_pct: 20.0f
    static constexpr float kManaPctLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kManaPctData = \
             {0xCAE4239Au, 0x00000000u, { kManaPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 8.0f
    static constexpr float kDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData restore_tickrate: 2.0f
    static constexpr float kRestoreTickrateLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kRestoreTickrateData = \
             {0xC28E0AB5u, 0x00000000u, { kRestoreTickrateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SuperArcaneBlink — `item_super_arcane_blink`.
    /// Target: CPassiveItem
class SuperArcaneBlink : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SuperArcaneBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// SuperBlinkDagger — `item_super_blink_dagger`.
    /// Target: CPassiveItem
class SuperBlinkDagger : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SuperBlinkDagger;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// SuperOverwhelmingBlink — `item_super_overwhelming_blink`.
    /// Target: CPassiveItem
class SuperOverwhelmingBlink : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SuperOverwhelmingBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// SuperSwiftBlink — `item_super_swift_blink`.
    /// Target: CPassiveItem
class SuperSwiftBlink : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SuperSwiftBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// TidehunterFish — `item_tidehunter_fish`.
    /// Target: CNoTargetItem
class TidehunterFish : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::TidehunterFish;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    Handle PickupOwner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPickupOwner); } // m_hPickupOwner
};

    /// TombstoneDrop — `item_tombstone_drop`.
    /// Target: CPassiveItem
class TombstoneDrop : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TombstoneDrop;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTempViewer); } // m_iTempViewer
    int32_t Team() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTeam); } // m_iTeam
};


} // namespace dota::items
