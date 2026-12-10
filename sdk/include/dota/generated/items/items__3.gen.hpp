#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// Gem — `item_gem`.
    /// Target: CTargetedPointItem
class Gem : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Gem;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 900.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// active_radius: 300.0
    Special<dota::Distance> ActiveRadius() const noexcept { return Special<dota::Distance>{h_, &kActiveRadiusData}; }
    /// duration: 4.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData radius: 900.0f
    static constexpr float kRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_radius: 300.0f
    static constexpr float kActiveRadiusLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kActiveRadiusData = \
             {0x18B12456u, 0x00000000u, { kActiveRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.0f
    static constexpr float kDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Ghost — `item_ghost`.
    /// Target: CNoTargetItem
class Ghost : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Ghost;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_all_stats: 5.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// duration: 4.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// extra_spell_damage_percent: -30.0
    Special<dota::Percent> ExtraSpellDamagePercent() const noexcept { return Special<dota::Percent>{h_, &kExtraSpellDamagePercentData}; }
    // kData bonus_all_stats: 5.0f
    static constexpr float kBonusAllStatsLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.0f
    static constexpr float kDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData extra_spell_damage_percent: -30.0f
    static constexpr float kExtraSpellDamagePercentLevels[] = {-30.0f};
    static constexpr ::dota::SpecialData kExtraSpellDamagePercentData = \
             {0xAFC9D6DEu, 0x00000000u, { kExtraSpellDamagePercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GiantMaul — `item_giant_maul`.
    /// Target: CPassiveItem
class GiantMaul : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GiantMaul;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// crit_multiplier: 150.0
    Special<float> CritMultiplier() const noexcept { return Special<float>{h_, &kCritMultiplierData}; }
    /// movespeed_slow: 10.0
    Special<float> MovespeedSlow() const noexcept { return Special<float>{h_, &kMovespeedSlowData}; }
    /// attack_slow: 15.0
    Special<float> AttackSlow() const noexcept { return Special<float>{h_, &kAttackSlowData}; }
    /// cast_slow: 20.0
    Special<float> CastSlow() const noexcept { return Special<float>{h_, &kCastSlowData}; }
    /// debuff_duration: 3.0
    Special<dota::Duration> DebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kDebuffDurationData}; }
    // kData crit_multiplier: 150.0f
    static constexpr float kCritMultiplierLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kCritMultiplierData = \
             {0x7C90F209u, 0x00000000u, { kCritMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed_slow: 10.0f
    static constexpr float kMovespeedSlowLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovespeedSlowData = \
             {0xD4750E85u, 0x00000000u, { kMovespeedSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_slow: 15.0f
    static constexpr float kAttackSlowLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kAttackSlowData = \
             {0x722EE54Fu, 0x00000000u, { kAttackSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_slow: 20.0f
    static constexpr float kCastSlowLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kCastSlowData = \
             {0x2A233E02u, 0x00000000u, { kCastSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_duration: 3.0f
    static constexpr float kDebuffDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDebuffDurationData = \
             {0xD61DFD08u, 0x00000000u, { kDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GiantsRing — `item_giants_ring`.
    /// Target: CPassiveItem
class GiantsRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GiantsRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// movement_speed: 0.0
    Special<float> MovementSpeed() const noexcept { return Special<float>{h_, &kMovementSpeedData}; }
    /// model_scale: 60.0
    Special<float> ModelScale() const noexcept { return Special<float>{h_, &kModelScaleData}; }
    /// pct_str_damage_per_second: 100.0
    Special<float> PctStrDamagePerSecond() const noexcept { return Special<float>{h_, &kPctStrDamagePerSecondData}; }
    /// damage_radius: 100.0
    Special<dota::Distance> DamageRadius() const noexcept { return Special<dota::Distance>{h_, &kDamageRadiusData}; }
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed: 0.0f
    static constexpr float kMovementSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMovementSpeedData = \
             {0x1F1A79C0u, 0x00000000u, { kMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData model_scale: 60.0f
    static constexpr float kModelScaleLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kModelScaleData = \
             {0x2180145Fu, 0x00000000u, { kModelScaleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData pct_str_damage_per_second: 100.0f
    static constexpr float kPctStrDamagePerSecondLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kPctStrDamagePerSecondData = \
             {0xADEE98E1u, 0x00000000u, { kPctStrDamagePerSecondLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_radius: 100.0f
    static constexpr float kDamageRadiusLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kDamageRadiusData = \
             {0x532B618Bu, 0x00000000u, { kDamageRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GladiatorHelm — `item_gladiator_helm`.
    /// Target: CPassiveItem
class GladiatorHelm : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GladiatorHelm;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Gloves — `item_gloves`.
    /// Target: CPassiveItem
class Gloves : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Gloves;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 20.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData bonus_attack_speed: 20.0f
    static constexpr float kBonusAttackSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GlovesOfTravel — `item_gloves_of_travel`.
    /// Target: CPassiveItem
class GlovesOfTravel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GlovesOfTravel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// GossamerCape — `item_gossamer_cape`.
    /// Target: CPassiveItem
class GossamerCape : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GossamerCape;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// movement_speed: 0.0
    Special<float> MovementSpeed() const noexcept { return Special<float>{h_, &kMovementSpeedData}; }
    // kData movement_speed: 0.0f
    static constexpr float kMovementSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMovementSpeedData = \
             {0x1F1A79C0u, 0x00000000u, { kMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GrandmastersGlaive — `item_grandmasters_glaive`.
    /// Target: CPassiveItem
class GrandmastersGlaive : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GrandmastersGlaive;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// GreatFamango — `item_great_famango`.
    /// Target: CNoTargetItem
class GreatFamango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GreatFamango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// replenish_amount: 400.0
    Special<float> ReplenishAmount() const noexcept { return Special<float>{h_, &kReplenishAmountData}; }
    // kData replenish_amount: 400.0f
    static constexpr float kReplenishAmountLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kReplenishAmountData = \
             {0x1CDC8E8Eu, 0x00000000u, { kReplenishAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GreaterCrit — `item_greater_crit`.
    /// Target: CPassiveItem
class GreaterCrit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GreaterCrit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 88.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// crit_chance: 30.0
    Special<float> CritChance() const noexcept { return Special<float>{h_, &kCritChanceData}; }
    /// crit_multiplier: 225.0
    Special<float> CritMultiplier() const noexcept { return Special<float>{h_, &kCritMultiplierData}; }
    // kData bonus_damage: 88.0f
    static constexpr float kBonusDamageLevels[] = {88.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData crit_chance: 30.0f
    static constexpr float kCritChanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kCritChanceData = \
             {0xF6F797CEu, 0x00000000u, { kCritChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData crit_multiplier: 225.0f
    static constexpr float kCritMultiplierLevels[] = {225.0f};
    static constexpr ::dota::SpecialData kCritMultiplierData = \
             {0x7C90F209u, 0x00000000u, { kCritMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GreaterFaerieFire — `item_greater_faerie_fire`.
    /// Target: CNoTargetItem
class GreaterFaerieFire : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GreaterFaerieFire;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_damage: 20.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// hp_restore: 250.0
    Special<dota::Health> HpRestore() const noexcept { return Special<dota::Health>{h_, &kHpRestoreData}; }
    // kData bonus_damage: 20.0f
    static constexpr float kBonusDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_restore: 250.0f
    static constexpr float kHpRestoreLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kHpRestoreData = \
             {0x15FB3C1Cu, 0x00000000u, { kHpRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GreaterFamango — `item_greater_famango`.
    /// Target: CNoTargetItem
class GreaterFamango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GreaterFamango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// replenish_amount: 900.0
    Special<float> ReplenishAmount() const noexcept { return Special<float>{h_, &kReplenishAmountData}; }
    // kData replenish_amount: 900.0f
    static constexpr float kReplenishAmountLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kReplenishAmountData = \
             {0x1CDC8E8Eu, 0x00000000u, { kReplenishAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GreaterMango — `item_greater_mango`.
    /// Target: CNoTargetItem
class GreaterMango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GreaterMango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// Grisgris — `item_grisgris`.
    /// Target: CPassiveItem
class Grisgris : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Grisgris;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// death_gold_lost_reduction_pct: 100.0
    Special<dota::Percent> DeathGoldLostReductionPct() const noexcept { return Special<dota::Percent>{h_, &kDeathGoldLostReductionPctData}; }
    /// gold_tick_interval: 3.0
    Special<dota::Duration> GoldTickInterval() const noexcept { return Special<dota::Duration>{h_, &kGoldTickIntervalData}; }
    // kData death_gold_lost_reduction_pct: 100.0f
    static constexpr float kDeathGoldLostReductionPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kDeathGoldLostReductionPctData = \
             {0x22F53FD9u, 0x00000000u, { kDeathGoldLostReductionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData gold_tick_interval: 3.0f
    static constexpr float kGoldTickIntervalLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kGoldTickIntervalData = \
             {0xAF82F6B7u, 0x00000000u, { kGoldTickIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GroveBow — `item_grove_bow`.
    /// Target: CPassiveItem
class GroveBow : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GroveBow;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_range_bonus: 0.0
    Special<dota::Distance> AttackRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kAttackRangeBonusData}; }
    /// attack_speed_bonus: 0.0
    Special<float> AttackSpeedBonus() const noexcept { return Special<float>{h_, &kMagneticAttackSpeedData}; }
    /// magic_resistance_reduction: 20.0
    Special<float> MagicResistanceReduction() const noexcept { return Special<float>{h_, &kMagicResistanceReductionData}; }
    /// debuff_duration: 6.0
    Special<dota::Duration> DebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kDebuffDurationData}; }
    // kData attack_range_bonus: 0.0f
    static constexpr float kAttackRangeBonusLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAttackRangeBonusData = \
             {0xBB9F2F0Bu, 0x00000000u, { kAttackRangeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_speed_bonus: 0.0f
    static constexpr float kMagneticAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMagneticAttackSpeedData = \
             {0xB9284EB5u, 0x00000000u, { kMagneticAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance_reduction: 20.0f
    static constexpr float kMagicResistanceReductionLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kMagicResistanceReductionData = \
             {0xB9FA9606u, 0x00000000u, { kMagicResistanceReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_duration: 6.0f
    static constexpr float kDebuffDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDebuffDurationData = \
             {0xD61DFD08u, 0x00000000u, { kDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Gungir — `item_gungir`.
    /// Target: CTargetedPointItem
class Gungir : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Gungir;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    Special<dota::Distance> ChainRadius() const noexcept { return Special<dota::Distance>{h_, &kChainRadiusData}; }
    /// bonus_hp: 450.0
    Special<dota::Health> BonusHp() const noexcept { return Special<dota::Health>{h_, &kBonusHpData}; }
    /// bonus_mana: 200.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_intellect: 20.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_aoe: 60.0
    Special<dota::Distance> BonusAoe() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeData}; }
    /// radius: 340.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// radius_tooltip: 400.0
    Special<float> RadiusTooltip() const noexcept { return Special<float>{h_, &kRadiusTooltipData}; }
    /// duration: 2.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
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
    // kData radius: 340.0f
    static constexpr float kRadiusLevels[] = {340.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius_tooltip: 400.0f
    static constexpr float kRadiusTooltipLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kRadiusTooltipData = \
             {0xCEECBA1Fu, 0x00000000u, { kRadiusTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 2.0f
    static constexpr float kDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GunpowderGauntlets — `item_gunpowder_gauntlets`.
    /// Target: CPassiveItem
class GunpowderGauntlets : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GunpowderGauntlets;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 40.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// splash_radius: 250.0
    Special<dota::Distance> SplashRadius() const noexcept { return Special<dota::Distance>{h_, &kSplashRadiusData}; }
    /// splash_pct: 60.0
    Special<dota::Percent> SplashPct() const noexcept { return Special<dota::Percent>{h_, &kSplashPctData}; }
    // kData bonus_damage: 40.0f
    static constexpr float kBonusDamageLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData splash_radius: 250.0f
    static constexpr float kSplashRadiusLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kSplashRadiusData = \
             {0xA6F593D9u, 0x00000000u, { kSplashRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData splash_pct: 60.0f
    static constexpr float kSplashPctLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSplashPctData = \
             {0xE5F62DA6u, 0x00000000u, { kSplashPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HandOfMidas — `item_hand_of_midas`.
    /// Target: CTargetedUnitItem
class HandOfMidas : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HandOfMidas;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_attack_speed: 40.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_gold: 160.0
    Special<float> BonusGold() const noexcept { return Special<float>{h_, &kBonusGoldData}; }
    // kData bonus_attack_speed: 40.0f
    static constexpr float kBonusAttackSpeedLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_gold: 160.0f
    static constexpr float kBonusGoldLevels[] = {160.0f};
    static constexpr ::dota::SpecialData kBonusGoldData = \
             {0x0E634FCFu, 0x00000000u, { kBonusGoldLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Harpoon — `item_harpoon`.
    /// Target: CTargetedUnitItem
class Harpoon : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Harpoon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_damage: 25.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_strength: 30.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 15.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// base_attack_range_melee: 25.0
    Special<dota::Distance> BaseAttackRangeMelee() const noexcept { return Special<dota::Distance>{h_, &kBaseAttackRangeMeleeData}; }
    /// bonus_mana_regen: 2.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// passive_cooldown: 5.0
    Special<dota::Duration> PassiveCooldown() const noexcept { return Special<dota::Duration>{h_, &kPassiveCooldownData}; }
    /// movement_slow: 100.0
    Special<float> MovementSlow() const noexcept { return Special<float>{h_, &kMovementSlowData}; }
    /// slow_duration: 1.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// pull_duration: 0.3
    Special<dota::Duration> PullDuration() const noexcept { return Special<dota::Duration>{h_, &kPullDurationData}; }
    /// pull_distance_pct: 35.0
    Special<dota::Percent> PullDistancePct() const noexcept { return Special<dota::Percent>{h_, &kPullDistancePctData}; }
    /// min_distance: 100.0
    Special<dota::Distance> MinDistance() const noexcept { return Special<dota::Distance>{h_, &kMinDistanceData}; }
    /// max_distance: 1000.0
    Special<dota::Distance> MaxDistance() const noexcept { return Special<dota::Distance>{h_, &kMaxDistanceData}; }
    /// cast_range_enemy: 700.0
    Special<dota::Distance> CastRangeEnemy() const noexcept { return Special<dota::Distance>{h_, &kCastRangeEnemyData}; }
    /// push_length: 600.0
    Special<dota::Distance> PushLength() const noexcept { return Special<dota::Distance>{h_, &kPushLengthData}; }
    /// projectile_speed: 2000.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    // kData bonus_damage: 25.0f
    static constexpr float kBonusDamageLevels[] = {25.0f};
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
    // kData bonus_mana_regen: 2.5f
    static constexpr float kBonusManaRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData passive_cooldown: 5.0f
    static constexpr float kPassiveCooldownLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kPassiveCooldownData = \
             {0xDDCC5666u, 0x00000000u, { kPassiveCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_slow: 100.0f
    static constexpr float kMovementSlowLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kMovementSlowData = \
             {0x2B8132F8u, 0x00000000u, { kMovementSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 1.0f
    static constexpr float kSlowDurationLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData pull_duration: 0.3f
    static constexpr float kPullDurationLevels[] = {0.3f};
    static constexpr ::dota::SpecialData kPullDurationData = \
             {0xAB441067u, 0x00000000u, { kPullDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData pull_distance_pct: 35.0f
    static constexpr float kPullDistancePctLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kPullDistancePctData = \
             {0xC88EC2F4u, 0x00000000u, { kPullDistancePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData min_distance: 100.0f
    static constexpr float kMinDistanceLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kMinDistanceData = \
             {0xBDCD29B3u, 0x00000000u, { kMinDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_distance: 1000.0f
    static constexpr float kMaxDistanceLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kMaxDistanceData = \
             {0xF7C1B7D9u, 0x00000000u, { kMaxDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_enemy: 700.0f
    static constexpr float kCastRangeEnemyLevels[] = {700.0f};
    static constexpr ::dota::SpecialData kCastRangeEnemyData = \
             {0x8FE1BA2Bu, 0x00000000u, { kCastRangeEnemyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_length: 600.0f
    static constexpr float kPushLengthLevels[] = {600.0f};
    static constexpr ::dota::SpecialData kPushLengthData = \
             {0xA5C4F3B2u, 0x00000000u, { kPushLengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_speed: 2000.0f
    static constexpr float kProjectileSpeedLevels[] = {2000.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HavocHammer — `item_havoc_hammer`.
    /// Target: CNoTargetItem
class HavocHammer : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::HavocHammer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// range: 400.0
    Special<dota::Distance> Range() const noexcept { return Special<dota::Distance>{h_, &kRangeData}; }
    /// nuke_base_dmg: 175.0
    Special<dota::Damage> NukeBaseDmg() const noexcept { return Special<dota::Damage>{h_, &kNukeBaseDmgData}; }
    /// nuke_str_dmg: 1.5
    Special<float> NukeStrDmg() const noexcept { return Special<float>{h_, &kNukeStrDmgData}; }
    /// bonus_damage: 16.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_strength: 14.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// slow: 50.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// slow_duration: 3.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// angle: 360.0
    Special<float> Angle() const noexcept { return Special<float>{h_, &kAngleData}; }
    /// knockback_duration: 0.2
    Special<dota::Duration> KnockbackDuration() const noexcept { return Special<dota::Duration>{h_, &kKnockbackDurationData}; }
    /// pull_distance: 100.0
    Special<dota::Distance> PullDistance() const noexcept { return Special<dota::Distance>{h_, &kPullDistanceData}; }
    // kData range: 400.0f
    static constexpr float kRangeLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kRangeData = \
             {0xFADC0CD2u, 0x00000000u, { kRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData nuke_base_dmg: 175.0f
    static constexpr float kNukeBaseDmgLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kNukeBaseDmgData = \
             {0x37B93FAFu, 0x00000000u, { kNukeBaseDmgLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData nuke_str_dmg: 1.5f
    static constexpr float kNukeStrDmgLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kNukeStrDmgData = \
             {0x94135E77u, 0x00000000u, { kNukeStrDmgLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 16.0f
    static constexpr float kBonusDamageLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 14.0f
    static constexpr float kBonusStrengthLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 50.0f
    static constexpr float kSlowLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 3.0f
    static constexpr float kSlowDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData angle: 360.0f
    static constexpr float kAngleLevels[] = {360.0f};
    static constexpr ::dota::SpecialData kAngleData = \
             {0xAD544418u, 0x00000000u, { kAngleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData knockback_duration: 0.2f
    static constexpr float kKnockbackDurationLevels[] = {0.2f};
    static constexpr ::dota::SpecialData kKnockbackDurationData = \
             {0xAA31E3EDu, 0x00000000u, { kKnockbackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData pull_distance: 100.0f
    static constexpr float kPullDistanceLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kPullDistanceData = \
             {0xE81CF72Cu, 0x00000000u, { kPullDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Headdress — `item_headdress`.
    /// Target: CPassiveItem
class Headdress : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Headdress;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// health_regen: 0.5
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// aura_health_regen: 2.0
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    // kData health_regen: 0.5f
    static constexpr float kHealthRegenLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 2.0f
    static constexpr float kAuraHealthRegenLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Heart — `item_heart`.
    /// Target: CPassiveItem
class Heart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Heart;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 40.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// hp_regen: 1.0
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    /// missing_health_regen: 1.5
    Special<float> MissingHealthRegen() const noexcept { return Special<float>{h_, &kMissingHealthRegenData}; }
    // kData bonus_strength: 40.0f
    static constexpr float kBonusStrengthLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen: 1.0f
    static constexpr float kHpRegenLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData missing_health_regen: 1.5f
    static constexpr float kMissingHealthRegenLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kMissingHealthRegenData = \
             {0x65374020u, 0x00000000u, { kMissingHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HeavensHalberd — `item_heavens_halberd`.
    /// Target: CTargetedUnitItem
class HeavensHalberd : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HeavensHalberd;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_strength: 12.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_health_regen: 4.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// disarm_range: 3.0
    Special<dota::Distance> DisarmRange() const noexcept { return Special<dota::Distance>{h_, &kDisarmRangeData}; }
    /// disarm_melee: 3.0
    Special<float> DisarmMelee() const noexcept { return Special<float>{h_, &kDisarmMeleeData}; }
    // kData bonus_strength: 12.0f
    static constexpr float kBonusStrengthLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 4.5f
    static constexpr float kBonusHealthRegenLevels[] = {4.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData disarm_range: 3.0f
    static constexpr float kDisarmRangeLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDisarmRangeData = \
             {0x4475EB8Du, 0x00000000u, { kDisarmRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData disarm_melee: 3.0f
    static constexpr float kDisarmMeleeLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDisarmMeleeData = \
             {0x950F9DC4u, 0x00000000u, { kDisarmMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HeavyBlade — `item_heavy_blade`.
    /// Target: CTargetedPointItem
class HeavyBlade : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::HeavyBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 300.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// damage: 4.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// attack_speed: 0.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    // kData radius: 300.0f
    static constexpr float kRadiusLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 4.0f
    static constexpr float kDamageLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_speed: 0.0f
    static constexpr float kAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HelmOfIronWill — `item_helm_of_iron_will`.
    /// Target: CPassiveItem
class HelmOfIronWill : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HelmOfIronWill;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_regen: 4.0
    Special<float> BonusRegen() const noexcept { return Special<float>{h_, &kBonusRegenData}; }
    // kData bonus_regen: 4.0f
    static constexpr float kBonusRegenLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusRegenData = \
             {0xC2A9D1EEu, 0x00000000u, { kBonusRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HelmOfTheDominator — `item_helm_of_the_dominator`.
    /// Target: CTargetedUnitItem
class HelmOfTheDominator : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheDominator;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_stats: 6.0
    Special<float> BonusStats() const noexcept { return Special<float>{h_, &kBonusStatsData}; }
    /// bonus_regen: 6.0
    Special<float> BonusRegen() const noexcept { return Special<float>{h_, &kBonusRegenData}; }
    /// health_min: 1000.0
    Special<float> HealthMin() const noexcept { return Special<float>{h_, &kHealthMinData}; }
    /// speed_base: 370.0
    Special<float> SpeedBase() const noexcept { return Special<float>{h_, &kSpeedBaseData}; }
    /// bounty_gold: 100.0
    Special<float> BountyGold() const noexcept { return Special<float>{h_, &kBountyGoldData}; }
    /// creep_bonus_damage: 25.0
    Special<dota::Damage> CreepBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kCreepBonusDamageData}; }
    /// creep_bonus_hp_regen: 12.0
    Special<float> CreepBonusHpRegen() const noexcept { return Special<float>{h_, &kCreepBonusHpRegenData}; }
    /// creep_bonus_mp_regen: 4.0
    Special<float> CreepBonusMpRegen() const noexcept { return Special<float>{h_, &kCreepBonusMpRegenData}; }
    /// creep_bonus_armor: 4.0
    Special<float> CreepBonusArmor() const noexcept { return Special<float>{h_, &kCreepBonusArmorData}; }
    /// model_scale: 0.0
    Special<float> ModelScale() const noexcept { return Special<float>{h_, &kModelScaleData}; }
    /// count_limit: 1.0
    Special<float> CountLimit() const noexcept { return Special<float>{h_, &kCountLimitData}; }
    /// creep_ability_level_increase: 0.0
    Special<float> CreepAbilityLevelIncrease() const noexcept { return Special<float>{h_, &kCreepAbilityLevelIncreaseData}; }
    /// creep_damage_taken_cooldown: 3.0
    Special<dota::Duration> CreepDamageTakenCooldown() const noexcept { return Special<dota::Duration>{h_, &kCreepDamageTakenCooldownData}; }
    /// bounty_pct: 50.0
    Special<dota::Percent> BountyPct() const noexcept { return Special<dota::Percent>{h_, &kBountyPctData}; }
    // kData bonus_stats: 6.0f
    static constexpr float kBonusStatsLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusStatsData = \
             {0xC81148F0u, 0x00000000u, { kBonusStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_regen: 6.0f
    static constexpr float kBonusRegenLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusRegenData = \
             {0xC2A9D1EEu, 0x00000000u, { kBonusRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_min: 1000.0f
    static constexpr float kHealthMinLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kHealthMinData = \
             {0xE70243ACu, 0x00000000u, { kHealthMinLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData speed_base: 370.0f
    static constexpr float kSpeedBaseLevels[] = {370.0f};
    static constexpr ::dota::SpecialData kSpeedBaseData = \
             {0x626FCF00u, 0x00000000u, { kSpeedBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bounty_gold: 100.0f
    static constexpr float kBountyGoldLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBountyGoldData = \
             {0x5A6C6FC9u, 0x00000000u, { kBountyGoldLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_damage: 25.0f
    static constexpr float kCreepBonusDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kCreepBonusDamageData = \
             {0x7BF9C096u, 0x00000000u, { kCreepBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_hp_regen: 12.0f
    static constexpr float kCreepBonusHpRegenLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kCreepBonusHpRegenData = \
             {0x5B67FE51u, 0x00000000u, { kCreepBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_mp_regen: 4.0f
    static constexpr float kCreepBonusMpRegenLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kCreepBonusMpRegenData = \
             {0xA4582DF4u, 0x00000000u, { kCreepBonusMpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_armor: 4.0f
    static constexpr float kCreepBonusArmorLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kCreepBonusArmorData = \
             {0x509165FEu, 0x00000000u, { kCreepBonusArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData model_scale: 0.0f
    static constexpr float kModelScaleLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kModelScaleData = \
             {0x2180145Fu, 0x00000000u, { kModelScaleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData count_limit: 1.0f
    static constexpr float kCountLimitLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kCountLimitData = \
             {0xBE360E70u, 0x00000000u, { kCountLimitLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_ability_level_increase: 0.0f
    static constexpr float kCreepAbilityLevelIncreaseLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kCreepAbilityLevelIncreaseData = \
             {0xF593703Fu, 0x00000000u, { kCreepAbilityLevelIncreaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_damage_taken_cooldown: 3.0f
    static constexpr float kCreepDamageTakenCooldownLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kCreepDamageTakenCooldownData = \
             {0xB1B7BF4Au, 0x00000000u, { kCreepDamageTakenCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bounty_pct: 50.0f
    static constexpr float kBountyPctLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBountyPctData = \
             {0x1636E586u, 0x00000000u, { kBountyPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HelmOfTheDominator2 — `helm_of_the_dominator2`.
    /// Target: CPassiveItem
class HelmOfTheDominator2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheDominator2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// HelmOfTheOverlord — `item_helm_of_the_overlord`.
    /// Target: CTargetedUnitItem
class HelmOfTheOverlord : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheOverlord;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_stats: 21.0
    Special<float> BonusStats() const noexcept { return Special<float>{h_, &kBonusStatsData}; }
    /// bonus_regen: 7.0
    Special<float> BonusRegen() const noexcept { return Special<float>{h_, &kBonusRegenData}; }
    /// health_min: 1900.0
    Special<float> HealthMin() const noexcept { return Special<float>{h_, &kHealthMinData}; }
    /// speed_base: 380.0
    Special<float> SpeedBase() const noexcept { return Special<float>{h_, &kSpeedBaseData}; }
    /// bounty_gold: 250.0
    Special<float> BountyGold() const noexcept { return Special<float>{h_, &kBountyGoldData}; }
    /// creep_bonus_damage: 70.0
    Special<dota::Damage> CreepBonusDamage() const noexcept { return Special<dota::Damage>{h_, &kCreepBonusDamageData}; }
    /// creep_bonus_hp_regen: 12.0
    Special<float> CreepBonusHpRegen() const noexcept { return Special<float>{h_, &kCreepBonusHpRegenData}; }
    /// creep_bonus_mp_regen: 4.0
    Special<float> CreepBonusMpRegen() const noexcept { return Special<float>{h_, &kCreepBonusMpRegenData}; }
    /// creep_bonus_armor: 7.0
    Special<float> CreepBonusArmor() const noexcept { return Special<float>{h_, &kCreepBonusArmorData}; }
    /// model_scale: 20.0
    Special<float> ModelScale() const noexcept { return Special<float>{h_, &kModelScaleData}; }
    /// count_limit: 1.0
    Special<float> CountLimit() const noexcept { return Special<float>{h_, &kCountLimitData}; }
    /// creep_ability_level_increase: 1.0
    Special<float> CreepAbilityLevelIncrease() const noexcept { return Special<float>{h_, &kCreepAbilityLevelIncreaseData}; }
    /// is_overlord: 1.0
    Special<bool> IsOverlord() const noexcept { return Special<bool>{h_, &kIsOverlordData}; }
    /// creep_damage_taken_cooldown: 3.0
    Special<dota::Duration> CreepDamageTakenCooldown() const noexcept { return Special<dota::Duration>{h_, &kCreepDamageTakenCooldownData}; }
    /// bounty_pct: 100.0
    Special<dota::Percent> BountyPct() const noexcept { return Special<dota::Percent>{h_, &kBountyPctData}; }
    // kData bonus_stats: 21.0f
    static constexpr float kBonusStatsLevels[] = {21.0f};
    static constexpr ::dota::SpecialData kBonusStatsData = \
             {0xC81148F0u, 0x00000000u, { kBonusStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_regen: 7.0f
    static constexpr float kBonusRegenLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusRegenData = \
             {0xC2A9D1EEu, 0x00000000u, { kBonusRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_min: 1900.0f
    static constexpr float kHealthMinLevels[] = {1900.0f};
    static constexpr ::dota::SpecialData kHealthMinData = \
             {0xE70243ACu, 0x00000000u, { kHealthMinLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData speed_base: 380.0f
    static constexpr float kSpeedBaseLevels[] = {380.0f};
    static constexpr ::dota::SpecialData kSpeedBaseData = \
             {0x626FCF00u, 0x00000000u, { kSpeedBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bounty_gold: 250.0f
    static constexpr float kBountyGoldLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBountyGoldData = \
             {0x5A6C6FC9u, 0x00000000u, { kBountyGoldLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_damage: 70.0f
    static constexpr float kCreepBonusDamageLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kCreepBonusDamageData = \
             {0x7BF9C096u, 0x00000000u, { kCreepBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_hp_regen: 12.0f
    static constexpr float kCreepBonusHpRegenLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kCreepBonusHpRegenData = \
             {0x5B67FE51u, 0x00000000u, { kCreepBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_mp_regen: 4.0f
    static constexpr float kCreepBonusMpRegenLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kCreepBonusMpRegenData = \
             {0xA4582DF4u, 0x00000000u, { kCreepBonusMpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_bonus_armor: 7.0f
    static constexpr float kCreepBonusArmorLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kCreepBonusArmorData = \
             {0x509165FEu, 0x00000000u, { kCreepBonusArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData model_scale: 20.0f
    static constexpr float kModelScaleLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kModelScaleData = \
             {0x2180145Fu, 0x00000000u, { kModelScaleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData count_limit: 1.0f
    static constexpr float kCountLimitLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kCountLimitData = \
             {0xBE360E70u, 0x00000000u, { kCountLimitLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_ability_level_increase: 1.0f
    static constexpr float kCreepAbilityLevelIncreaseLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kCreepAbilityLevelIncreaseData = \
             {0xF593703Fu, 0x00000000u, { kCreepAbilityLevelIncreaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData is_overlord: 1.0f
    static constexpr float kIsOverlordLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kIsOverlordData = \
             {0xA5592753u, 0x00000000u, { kIsOverlordLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_damage_taken_cooldown: 3.0f
    static constexpr float kCreepDamageTakenCooldownLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kCreepDamageTakenCooldownData = \
             {0xB1B7BF4Au, 0x00000000u, { kCreepDamageTakenCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bounty_pct: 100.0f
    static constexpr float kBountyPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBountyPctData = \
             {0x1636E586u, 0x00000000u, { kBountyPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HelmOfTheUndying — `item_helm_of_the_undying`.
    /// Target: CPassiveItem
class HelmOfTheUndying : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HelmOfTheUndying;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_kill_duration: 5.0
    Special<dota::Duration> BonusKillDuration() const noexcept { return Special<dota::Duration>{h_, &kBonusKillDurationData}; }
    /// kill_radius: 1200.0
    Special<dota::Distance> KillRadius() const noexcept { return Special<dota::Distance>{h_, &kKillRadiusData}; }
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_kill_duration: 5.0f
    static constexpr float kBonusKillDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusKillDurationData = \
             {0x247705F2u, 0x00000000u, { kBonusKillDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData kill_radius: 1200.0f
    static constexpr float kKillRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kKillRadiusData = \
             {0x13FBFE80u, 0x00000000u, { kKillRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HermesSandals — `item_hermes_sandals`.
    /// Target: CPassiveItem
class HermesSandals : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HermesSandals;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// HolyLocket — `item_holy_locket`.
    /// Target: CTargetedUnitItem
class HolyLocket : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HolyLocket;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 0.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// heal_increase_passive: 10.0
    Special<dota::Health> HealIncreasePassive() const noexcept { return Special<dota::Health>{h_, &kHealIncreasePassiveData}; }
    /// max_charges: 25.0
    Special<float> MaxCharges() const noexcept { return Special<float>{h_, &kMaxChargesData}; }
    /// charge_radius: 1200.0
    Special<dota::Distance> ChargeRadius() const noexcept { return Special<dota::Distance>{h_, &kChargeRadiusData}; }
    /// bonus_all_stats: 7.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// health_restore_per_charge: 17.0
    Special<float> HealthRestorePerCharge() const noexcept { return Special<float>{h_, &kHealthRestorePerChargeData}; }
    /// mana_restore_per_charge: 15.0
    Special<float> ManaRestorePerCharge() const noexcept { return Special<float>{h_, &kManaRestorePerChargeData}; }
    /// incoming_heal_increase_active: 15.0
    Special<float> IncomingHealIncreaseActive() const noexcept { return Special<float>{h_, &kIncomingHealIncreaseActiveData}; }
    /// active_buff_duration: 4.0
    Special<dota::Duration> ActiveBuffDuration() const noexcept { return Special<dota::Duration>{h_, &kActiveBuffDurationData}; }
    /// charge_gain_timer: 10.0
    Special<float> ChargeGainTimer() const noexcept { return Special<float>{h_, &kChargeGainTimerData}; }
    /// use_cooldown: 13.0
    Special<dota::Duration> UseCooldown() const noexcept { return Special<dota::Duration>{h_, &kUseCooldownData}; }
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 0.0f
    static constexpr float kBonusManaLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_increase_passive: 10.0f
    static constexpr float kHealIncreasePassiveLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kHealIncreasePassiveData = \
             {0x0591070Au, 0x00000000u, { kHealIncreasePassiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_charges: 25.0f
    static constexpr float kMaxChargesLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kMaxChargesData = \
             {0x51CA0323u, 0x00000000u, { kMaxChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData charge_radius: 1200.0f
    static constexpr float kChargeRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kChargeRadiusData = \
             {0xE2725AC8u, 0x00000000u, { kChargeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 7.0f
    static constexpr float kBonusAllStatsLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_restore_per_charge: 17.0f
    static constexpr float kHealthRestorePerChargeLevels[] = {17.0f};
    static constexpr ::dota::SpecialData kHealthRestorePerChargeData = \
             {0x4504F28Bu, 0x00000000u, { kHealthRestorePerChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_restore_per_charge: 15.0f
    static constexpr float kManaRestorePerChargeLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kManaRestorePerChargeData = \
             {0x7A47E2FCu, 0x00000000u, { kManaRestorePerChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData incoming_heal_increase_active: 15.0f
    static constexpr float kIncomingHealIncreaseActiveLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kIncomingHealIncreaseActiveData = \
             {0x5828BC8Cu, 0x00000000u, { kIncomingHealIncreaseActiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_buff_duration: 4.0f
    static constexpr float kActiveBuffDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kActiveBuffDurationData = \
             {0x8F072216u, 0x00000000u, { kActiveBuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData charge_gain_timer: 10.0f
    static constexpr float kChargeGainTimerLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kChargeGainTimerData = \
             {0x3AAF2927u, 0x00000000u, { kChargeGainTimerLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData use_cooldown: 13.0f
    static constexpr float kUseCooldownLevels[] = {13.0f};
    static constexpr ::dota::SpecialData kUseCooldownData = \
             {0x24D2CC7Cu, 0x00000000u, { kUseCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HoodOfDefiance — `item_hood_of_defiance`.
    /// Target: CNoTargetItem
class HoodOfDefiance : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::HoodOfDefiance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_spell_resist: 18.0
    Special<float> BonusSpellResist() const noexcept { return Special<float>{h_, &kBonusSpellResistData}; }
    /// bonus_health_regen: 8.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// tooltip_resist: 18.0
    Special<float> TooltipResist() const noexcept { return Special<float>{h_, &kTooltipResistData}; }
    /// barrier_block: 350.0
    Special<float> BarrierBlock() const noexcept { return Special<float>{h_, &kBarrierBlockData}; }
    /// barrier_duration: 12.0
    Special<dota::Duration> BarrierDuration() const noexcept { return Special<dota::Duration>{h_, &kBarrierDurationData}; }
    // kData bonus_spell_resist: 18.0f
    static constexpr float kBonusSpellResistLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kBonusSpellResistData = \
             {0xBE841B34u, 0x00000000u, { kBonusSpellResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 8.5f
    static constexpr float kBonusHealthRegenLevels[] = {8.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_resist: 18.0f
    static constexpr float kTooltipResistLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kTooltipResistData = \
             {0x1FF8B2BFu, 0x00000000u, { kTooltipResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_block: 350.0f
    static constexpr float kBarrierBlockLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kBarrierBlockData = \
             {0x2294DEAAu, 0x00000000u, { kBarrierBlockLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_duration: 12.0f
    static constexpr float kBarrierDurationLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBarrierDurationData = \
             {0x4A45A125u, 0x00000000u, { kBarrierDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Horizon — `item_horizon`.
    /// Target: CTargetedUnitItem
class Horizon : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Horizon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// knockback_distance: 250.0
    Special<dota::Distance> KnockbackDistance() const noexcept { return Special<dota::Distance>{h_, &kKnockbackDistanceData}; }
    /// knockback_duration: 1.0
    Special<dota::Duration> KnockbackDuration() const noexcept { return Special<dota::Duration>{h_, &kKnockbackDurationData}; }
    // kData knockback_distance: 250.0f
    static constexpr float kKnockbackDistanceLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kKnockbackDistanceData = \
             {0x4E115542u, 0x00000000u, { kKnockbackDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData knockback_duration: 1.0f
    static constexpr float kKnockbackDurationLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kKnockbackDurationData = \
             {0xAA31E3EDu, 0x00000000u, { kKnockbackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HorizonsEquilibrium — `item_horizons_equilibrium`.
    /// Target: CPassiveItem
class HorizonsEquilibrium : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HorizonsEquilibrium;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// HydrasBreath — `item_hydras_breath`.
    /// Target: CPassiveItem
class HydrasBreath : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::HydrasBreath;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// strength: 15.0
    Special<float> Strength() const noexcept { return Special<float>{h_, &kStrengthData}; }
    /// agility: 30.0
    Special<float> Agility() const noexcept { return Special<float>{h_, &kAgilityData}; }
    /// damage: 25.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// base_count: 0.0
    Special<float> BaseCount() const noexcept { return Special<float>{h_, &kBaseCountData}; }
    /// count: 3.0
    Special<float> Count() const noexcept { return Special<float>{h_, &kCountData}; }
    /// secondary_target_range_bonus: 150.0
    Special<dota::Distance> SecondaryTargetRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kSecondaryTargetRangeBonusData}; }
    /// secondary_target_angle: 120.0
    Special<float> SecondaryTargetAngle() const noexcept { return Special<float>{h_, &kSecondaryTargetAngleData}; }
    /// proc_chance: 30.0
    Special<float> ProcChance() const noexcept { return Special<float>{h_, &kProcChanceData}; }
    /// proc_dmg_pct: 75.0
    Special<dota::Percent> ProcDmgPct() const noexcept { return Special<dota::Percent>{h_, &kProcDmgPctData}; }
    /// proc_dmg_pct_primary_tooltip: 100.0
    Special<float> ProcDmgPctPrimaryTooltip() const noexcept { return Special<float>{h_, &kProcDmgPctPrimaryTooltipData}; }
    /// base_proc_dmg: 20.0
    Special<dota::Damage> BaseProcDmg() const noexcept { return Special<dota::Damage>{h_, &kBaseProcDmgData}; }
    /// base_attack_range: 150.0
    Special<dota::Distance> BaseAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBaseAttackRangeData}; }
    /// poison_duration: 3.0
    Special<dota::Duration> PoisonDuration() const noexcept { return Special<dota::Duration>{h_, &kPoisonDurationData}; }
    /// poison_base_damage: 0.0
    Special<dota::Damage> PoisonBaseDamage() const noexcept { return Special<dota::Damage>{h_, &kPoisonBaseDamageData}; }
    /// poison_damage_per_second: 2.5
    Special<float> PoisonDamagePerSecond() const noexcept { return Special<float>{h_, &kPoisonDamagePerSecondData}; }
    // kData strength: 15.0f
    static constexpr float kStrengthLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kStrengthData = \
             {0xE07A18B0u, 0x00000000u, { kStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData agility: 30.0f
    static constexpr float kAgilityLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kAgilityData = \
             {0xBB90B938u, 0x00000000u, { kAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 25.0f
    static constexpr float kDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_count: 0.0f
    static constexpr float kBaseCountLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBaseCountData = \
             {0xD2F688B4u, 0x00000000u, { kBaseCountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData count: 3.0f
    static constexpr float kCountLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kCountData = \
             {0x39B1DDF4u, 0x00000000u, { kCountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData secondary_target_range_bonus: 150.0f
    static constexpr float kSecondaryTargetRangeBonusLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kSecondaryTargetRangeBonusData = \
             {0xEA35C38Du, 0x00000000u, { kSecondaryTargetRangeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData secondary_target_angle: 120.0f
    static constexpr float kSecondaryTargetAngleLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kSecondaryTargetAngleData = \
             {0x511D8127u, 0x00000000u, { kSecondaryTargetAngleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_chance: 30.0f
    static constexpr float kProcChanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kProcChanceData = \
             {0xD0C88BA2u, 0x00000000u, { kProcChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_dmg_pct: 75.0f
    static constexpr float kProcDmgPctLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kProcDmgPctData = \
             {0x3B06E256u, 0x00000000u, { kProcDmgPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_dmg_pct_primary_tooltip: 100.0f
    static constexpr float kProcDmgPctPrimaryTooltipLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kProcDmgPctPrimaryTooltipData = \
             {0xA12DBD27u, 0x00000000u, { kProcDmgPctPrimaryTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_proc_dmg: 20.0f
    static constexpr float kBaseProcDmgLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBaseProcDmgData = \
             {0x3035D8B6u, 0x00000000u, { kBaseProcDmgLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_attack_range: 150.0f
    static constexpr float kBaseAttackRangeLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kBaseAttackRangeData = \
             {0x94DC13F3u, 0x00000000u, { kBaseAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData poison_duration: 3.0f
    static constexpr float kPoisonDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kPoisonDurationData = \
             {0xE090A316u, 0x00000000u, { kPoisonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData poison_base_damage: 0.0f
    static constexpr float kPoisonBaseDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kPoisonBaseDamageData = \
             {0x822BC969u, 0x00000000u, { kPoisonBaseDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData poison_damage_per_second: 2.5f
    static constexpr float kPoisonDamagePerSecondLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kPoisonDamagePerSecondData = \
             {0x9D5DFEFCu, 0x00000000u, { kPoisonDamagePerSecondLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Hyperstone — `item_hyperstone`.
    /// Target: CPassiveItem
class Hyperstone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Hyperstone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 60.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData bonus_attack_speed: 60.0f
    static constexpr float kBonusAttackSpeedLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// IcarusWings — `item_icarus_wings`.
    /// Target: CPassiveItem
class IcarusWings : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::IcarusWings;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// IdolOfScreeauk — `item_idol_of_screeauk`.
    /// Target: CNoTargetItem
class IdolOfScreeauk : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::IdolOfScreeauk;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 6.5
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// slow_resist: 60.0
    Special<float> SlowResist() const noexcept { return Special<float>{h_, &kSlowResistData}; }
    /// evasion: 40.0
    Special<float> Evasion() const noexcept { return Special<float>{h_, &kEvasionData}; }
    // kData duration: 6.5f
    static constexpr float kDurationLevels[] = {6.5f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_resist: 60.0f
    static constexpr float kSlowResistLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSlowResistData = \
             {0x2DB94B77u, 0x00000000u, { kSlowResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData evasion: 40.0f
    static constexpr float kEvasionLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kEvasionData = \
             {0x51009780u, 0x00000000u, { kEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// IllusionstsCape — `item_illusionsts_cape`.
    /// Target: CNoTargetItem
class IllusionstsCape : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::IllusionstsCape;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// attack_damage_aura: 6.0
    Special<dota::Damage> AttackDamageAura() const noexcept { return Special<dota::Damage>{h_, &kAttackDamageAuraData}; }
    /// illusion_duration: 30.0
    Special<dota::Duration> IllusionDuration() const noexcept { return Special<dota::Duration>{h_, &kIllusionDurationData}; }
    /// outgoing_damage: -50.0
    Special<dota::Damage> OutgoingDamage() const noexcept { return Special<dota::Damage>{h_, &kOutgoingDamageData}; }
    /// outgoing_damage_tooltip: 50.0
    Special<float> OutgoingDamageTooltip() const noexcept { return Special<float>{h_, &kOutgoingDamageTooltipData}; }
    /// incoming_damage: 100.0
    Special<float> IncomingDamage() const noexcept { return Special<float>{h_, &kIncomingDamageData}; }
    /// tooltip_incoming_damage_total_pct: 200.0
    Special<dota::Percent> TooltipIncomingDamageTotalPct() const noexcept { return Special<dota::Percent>{h_, &kTooltipIncomingDamageTotalPctData}; }
    /// bonus_agi: 14.0
    Special<float> BonusAgi() const noexcept { return Special<float>{h_, &kBonusAgiData}; }
    /// bonus_str: 14.0
    Special<float> BonusStr() const noexcept { return Special<float>{h_, &kBonusStrData}; }
    // kData attack_damage_aura: 6.0f
    static constexpr float kAttackDamageAuraLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kAttackDamageAuraData = \
             {0x46C8ECCFu, 0x00000000u, { kAttackDamageAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_duration: 30.0f
    static constexpr float kIllusionDurationLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kIllusionDurationData = \
             {0xA4262D97u, 0x00000000u, { kIllusionDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData outgoing_damage: -50.0f
    static constexpr float kOutgoingDamageLevels[] = {-50.0f};
    static constexpr ::dota::SpecialData kOutgoingDamageData = \
             {0xA34DD64Du, 0x00000000u, { kOutgoingDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData outgoing_damage_tooltip: 50.0f
    static constexpr float kOutgoingDamageTooltipLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kOutgoingDamageTooltipData = \
             {0xFCFABBCDu, 0x00000000u, { kOutgoingDamageTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData incoming_damage: 100.0f
    static constexpr float kIncomingDamageLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kIncomingDamageData = \
             {0x5420A48Fu, 0x00000000u, { kIncomingDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_incoming_damage_total_pct: 200.0f
    static constexpr float kTooltipIncomingDamageTotalPctLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kTooltipIncomingDamageTotalPctData = \
             {0x0B4D7282u, 0x00000000u, { kTooltipIncomingDamageTotalPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agi: 14.0f
    static constexpr float kBonusAgiLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBonusAgiData = \
             {0x05679B44u, 0x00000000u, { kBonusAgiLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_str: 14.0f
    static constexpr float kBonusStrLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBonusStrData = \
             {0xB52088BCu, 0x00000000u, { kBonusStrLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ImpClaw — `item_imp_claw`.
    /// Target: CPassiveItem
class ImpClaw : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ImpClaw;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// crit_multiplier: 130.0
    Special<float> CritMultiplier() const noexcept { return Special<float>{h_, &kCritMultiplierData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData crit_multiplier: 130.0f
    static constexpr float kCritMultiplierLevels[] = {130.0f};
    static constexpr ::dota::SpecialData kCritMultiplierData = \
             {0x7C90F209u, 0x00000000u, { kCritMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// InfusedRaindrop — `item_infused_raindrop`.
    /// Target: CPassiveItem
class InfusedRaindrop : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::InfusedRaindrop;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// mana_regen: 0.6
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// magic_damage_block: 120.0
    Special<float> MagicDamageBlock() const noexcept { return Special<float>{h_, &kMagicDamageBlockData}; }
    /// min_damage: 75.0
    Special<dota::Damage> MinDamage() const noexcept { return Special<dota::Damage>{h_, &kMinDamageData}; }
    /// initial_charges: 6.0
    Special<float> InitialCharges() const noexcept { return Special<float>{h_, &kInitialChargesData}; }
    // kData mana_regen: 0.6f
    static constexpr float kManaRegenLevels[] = {0.6f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_damage_block: 120.0f
    static constexpr float kMagicDamageBlockLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kMagicDamageBlockData = \
             {0x1BEFAC56u, 0x00000000u, { kMagicDamageBlockLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData min_damage: 75.0f
    static constexpr float kMinDamageLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kMinDamageData = \
             {0xFDFEC7B9u, 0x00000000u, { kMinDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData initial_charges: 6.0f
    static constexpr float kInitialChargesLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kInitialChargesData = \
             {0x1B784249u, 0x00000000u, { kInitialChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// InvisSword — `item_invis_sword`.
    /// Target: CNoTargetItem
class InvisSword : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::InvisSword;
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

    /// IronTalon — `item_iron_talon`.
    /// Target: CTargetedUnitItem
class IronTalon : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::IronTalon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_attack_speed: 0.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// quelling_range_tooltip: 350.0
    Special<float> QuellingRangeTooltip() const noexcept { return Special<float>{h_, &kQuellingRangeTooltipData}; }
    /// cast_range_ward: 450.0
    Special<dota::Distance> CastRangeWard() const noexcept { return Special<dota::Distance>{h_, &kCastRangeWardData}; }
    /// creep_damage_pct: 45.0
    Special<dota::Percent> CreepDamagePct() const noexcept { return Special<dota::Percent>{h_, &kCreepDamagePctData}; }
    /// alternative_cooldown: 4.0
    Special<dota::Duration> AlternativeCooldown() const noexcept { return Special<dota::Duration>{h_, &kAlternativeCooldownData}; }
    // kData bonus_attack_speed: 0.0f
    static constexpr float kBonusAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData quelling_range_tooltip: 350.0f
    static constexpr float kQuellingRangeTooltipLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kQuellingRangeTooltipData = \
             {0x2E2399B8u, 0x00000000u, { kQuellingRangeTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_ward: 450.0f
    static constexpr float kCastRangeWardLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kCastRangeWardData = \
             {0x4607ACB3u, 0x00000000u, { kCastRangeWardLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_damage_pct: 45.0f
    static constexpr float kCreepDamagePctLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kCreepDamagePctData = \
             {0xCB3C433Eu, 0x00000000u, { kCreepDamagePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData alternative_cooldown: 4.0f
    static constexpr float kAlternativeCooldownLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kAlternativeCooldownData = \
             {0x67EE0FD8u, 0x00000000u, { kAlternativeCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// IronwoodTree — `item_ironwood_tree`.
    /// Target: CTargetedPointItem
class IronwoodTree : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::IronwoodTree;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// bonus_all_stats: 5.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// tree_duration: 20.0
    Special<dota::Duration> TreeDuration() const noexcept { return Special<dota::Duration>{h_, &kTreeDurationData}; }
    // kData bonus_all_stats: 5.0f
    static constexpr float kBonusAllStatsLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tree_duration: 20.0f
    static constexpr float kTreeDurationLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kTreeDurationData = \
             {0x04C122D2u, 0x00000000u, { kTreeDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Javelin — `item_javelin`.
    /// Target: CPassiveItem
class Javelin : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Javelin;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_chance: 25.0
    Special<float> BonusChance() const noexcept { return Special<float>{h_, &kBonusChanceData}; }
    /// bonus_chance_damage: 60.0
    Special<float> BonusChanceDamage() const noexcept { return Special<float>{h_, &kBonusChanceDamageData}; }
    // kData bonus_chance: 25.0f
    static constexpr float kBonusChanceLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusChanceData = \
             {0x068412FDu, 0x00000000u, { kBonusChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_chance_damage: 60.0f
    static constexpr float kBonusChanceDamageLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBonusChanceDamageData = \
             {0x0A0A1563u, 0x00000000u, { kBonusChanceDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// JidiPollenBag — `item_jidi_pollen_bag`.
    /// Target: CNoTargetItem
class JidiPollenBag : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::JidiPollenBag;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// health_regen_loss: 65.0
    Special<float> HealthRegenLoss() const noexcept { return Special<float>{h_, &kHealthRegenLossData}; }
    /// hp_damage: 9.0
    Special<float> HpDamage() const noexcept { return Special<float>{h_, &kHpDamageData}; }
    /// debuff_radius: 900.0
    Special<dota::Distance> DebuffRadius() const noexcept { return Special<dota::Distance>{h_, &kDebuffRadiusData}; }
    /// debuff_duration: 9.0
    Special<dota::Duration> DebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kDebuffDurationData}; }
    /// damage_interval: 1.0
    Special<dota::Duration> DamageInterval() const noexcept { return Special<dota::Duration>{h_, &kDamageIntervalData}; }
    // kData health_regen_loss: 65.0f
    static constexpr float kHealthRegenLossLevels[] = {65.0f};
    static constexpr ::dota::SpecialData kHealthRegenLossData = \
             {0x40F0C585u, 0x00000000u, { kHealthRegenLossLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_damage: 9.0f
    static constexpr float kHpDamageLevels[] = {9.0f};
    static constexpr ::dota::SpecialData kHpDamageData = \
             {0x5CAB531Bu, 0x00000000u, { kHpDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_radius: 900.0f
    static constexpr float kDebuffRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kDebuffRadiusData = \
             {0x634AE8CEu, 0x00000000u, { kDebuffRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_duration: 9.0f
    static constexpr float kDebuffDurationLevels[] = {9.0f};
    static constexpr ::dota::SpecialData kDebuffDurationData = \
             {0xD61DFD08u, 0x00000000u, { kDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_interval: 1.0f
    static constexpr float kDamageIntervalLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kDamageIntervalData = \
             {0xEC1DC0F0u, 0x00000000u, { kDamageIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Kaya — `item_kaya`.
    /// Target: CPassiveItem
class Kaya : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Kaya;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 16.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// spell_amp: 6.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// mana_regen_multiplier: 20.0
    Special<float> ManaRegenMultiplier() const noexcept { return Special<float>{h_, &kManaRegenMultiplierData}; }
    // kData bonus_intellect: 16.0f
    static constexpr float kBonusIntellectLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 6.0f
    static constexpr float kSpellAmpLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_multiplier: 20.0f
    static constexpr float kManaRegenMultiplierLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kManaRegenMultiplierData = \
             {0xD6895E72u, 0x00000000u, { kManaRegenMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// KayaAndSange — `item_kaya_and_sange`.
    /// Target: CPassiveItem
class KayaAndSange : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::KayaAndSange;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 16.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 16.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// slow_resistance: 25.0
    Special<float> SlowResistance() const noexcept { return Special<float>{h_, &kSlowResistanceData}; }
    /// mana_regen_multiplier: 25.0
    Special<float> ManaRegenMultiplier() const noexcept { return Special<float>{h_, &kManaRegenMultiplierData}; }
    /// spell_amp: 10.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// hp_regen_amp: 20.0
    Special<float> HpRegenAmp() const noexcept { return Special<float>{h_, &kHpRegenAmpData}; }
    /// manacost_reduction: 25.0
    Special<float> ManacostReduction() const noexcept { return Special<float>{h_, &kManacostReductionData}; }
    // kData bonus_strength: 16.0f
    static constexpr float kBonusStrengthLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 16.0f
    static constexpr float kBonusIntellectLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_resistance: 25.0f
    static constexpr float kSlowResistanceLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSlowResistanceData = \
             {0xC9C052E0u, 0x00000000u, { kSlowResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_multiplier: 25.0f
    static constexpr float kManaRegenMultiplierLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kManaRegenMultiplierData = \
             {0xD6895E72u, 0x00000000u, { kManaRegenMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 10.0f
    static constexpr float kSpellAmpLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen_amp: 20.0f
    static constexpr float kHpRegenAmpLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kHpRegenAmpData = \
             {0x997AD6BEu, 0x00000000u, { kHpRegenAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData manacost_reduction: 25.0f
    static constexpr float kManacostReductionLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kManacostReductionData = \
             {0xA9545665u, 0x00000000u, { kManacostReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// KeenOptic — `item_keen_optic`.
    /// Target: CPassiveItem
class KeenOptic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::KeenOptic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// cast_range_bonus: 75.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    /// bonus_mana_regen: 1.25
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData cast_range_bonus: 75.0f
    static constexpr float kCastRangeBonusLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.25f
    static constexpr float kBonusManaRegenLevels[] = {1.25f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// KoboldCup — `item_kobold_cup`.
    /// Target: CNoTargetItem
class KoboldCup : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::KoboldCup;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// movespeed_pct: 10.0
    Special<dota::Percent> MovespeedPct() const noexcept { return Special<dota::Percent>{h_, &kMovespeedPctData}; }
    /// buff_radius: 1000.0
    Special<dota::Distance> BuffRadius() const noexcept { return Special<dota::Distance>{h_, &kBuffRadiusData}; }
    /// buff_duration: 8.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    // kData movespeed_pct: 10.0f
    static constexpr float kMovespeedPctLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovespeedPctData = \
             {0xCE622E47u, 0x00000000u, { kMovespeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_radius: 1000.0f
    static constexpr float kBuffRadiusLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kBuffRadiusData = \
             {0x607CB0B7u, 0x00000000u, { kBuffRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 8.0f
    static constexpr float kShieldDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// LanceOfPursuit — `item_lance_of_pursuit`.
    /// Target: CPassiveItem
class LanceOfPursuit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::LanceOfPursuit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 200.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// slow_duration: 2.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// backstab_damage: 20.0
    Special<dota::Damage> BackstabDamage() const noexcept { return Special<dota::Damage>{h_, &kBackstabDamageData}; }
    /// backstab_angle: 90.0
    Special<float> BackstabAngle() const noexcept { return Special<float>{h_, &kBackstabAngleData}; }
    /// slow_pct_melee: 16.0
    Special<float> SlowPctMelee() const noexcept { return Special<float>{h_, &kSlowPctMeleeData}; }
    /// slow_pct_ranged: 8.0
    Special<float> SlowPctRanged() const noexcept { return Special<float>{h_, &kSlowPctRangedData}; }
    // kData bonus_mana: 200.0f
    static constexpr float kBonusManaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 2.0f
    static constexpr float kSlowDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData backstab_damage: 20.0f
    static constexpr float kBackstabDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBackstabDamageData = \
             {0x02FD016Eu, 0x00000000u, { kBackstabDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData backstab_angle: 90.0f
    static constexpr float kBackstabAngleLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kBackstabAngleData = \
             {0x158481D6u, 0x00000000u, { kBackstabAngleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_pct_melee: 16.0f
    static constexpr float kSlowPctMeleeLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kSlowPctMeleeData = \
             {0x46578EE3u, 0x00000000u, { kSlowPctMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_pct_ranged: 8.0f
    static constexpr float kSlowPctRangedLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kSlowPctRangedData = \
             {0x67ECA10Au, 0x00000000u, { kSlowPctRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// LesserCrit — `item_lesser_crit`.
    /// Target: CPassiveItem
class LesserCrit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::LesserCrit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 32.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// crit_chance: 30.0
    Special<float> CritChance() const noexcept { return Special<float>{h_, &kCritChanceData}; }
    /// crit_multiplier: 160.0
    Special<float> CritMultiplier() const noexcept { return Special<float>{h_, &kCritMultiplierData}; }
    /// tooltip_crit_damage: 60.0
    Special<float> TooltipCritDamage() const noexcept { return Special<float>{h_, &kTooltipCritDamageData}; }
    // kData bonus_damage: 32.0f
    static constexpr float kBonusDamageLevels[] = {32.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData crit_chance: 30.0f
    static constexpr float kCritChanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kCritChanceData = \
             {0xF6F797CEu, 0x00000000u, { kCritChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData crit_multiplier: 160.0f
    static constexpr float kCritMultiplierLevels[] = {160.0f};
    static constexpr ::dota::SpecialData kCritMultiplierData = \
             {0x7C90F209u, 0x00000000u, { kCritMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_crit_damage: 60.0f
    static constexpr float kTooltipCritDamageLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kTooltipCritDamageData = \
             {0xD1D5992Bu, 0x00000000u, { kTooltipCritDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Lifesteal — `item_lifesteal`.
    /// Target: CPassiveItem
class Lifesteal : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Lifesteal;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// lifesteal_percent: 18.0
    Special<dota::Percent> LifestealPercent() const noexcept { return Special<dota::Percent>{h_, &kLifestealPercentData}; }
    // kData lifesteal_percent: 18.0f
    static constexpr float kLifestealPercentLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kLifestealPercentData = \
             {0x24F0CD0Cu, 0x00000000u, { kLifestealPercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// LightCollector — `item_light_collector`.
    /// Target: CNoTargetItem
class LightCollector : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::LightCollector;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// radius: 200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// health_regen: 10.0
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// mana_regen: 6.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// penalty: 75.0
    Special<float> Penalty() const noexcept { return Special<float>{h_, &kPenaltyData}; }
    /// movespeed_pct: 5.0
    Special<dota::Percent> MovespeedPct() const noexcept { return Special<dota::Percent>{h_, &kMovespeedPctData}; }
    /// tree_destruction_radius: 325.0
    Special<dota::Distance> TreeDestructionRadius() const noexcept { return Special<dota::Distance>{h_, &kTreeDestructionRadiusData}; }
    /// miss_rate: 30.0
    Special<float> MissRate() const noexcept { return Special<float>{h_, &kMissRateData}; }
    /// duration: 2.5
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData radius: 200.0f
    static constexpr float kRadiusLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_regen: 10.0f
    static constexpr float kHealthRegenLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 6.0f
    static constexpr float kManaRegenLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData penalty: 75.0f
    static constexpr float kPenaltyLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kPenaltyData = \
             {0xAE1C3F96u, 0x00000000u, { kPenaltyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed_pct: 5.0f
    static constexpr float kMovespeedPctLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kMovespeedPctData = \
             {0xCE622E47u, 0x00000000u, { kMovespeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tree_destruction_radius: 325.0f
    static constexpr float kTreeDestructionRadiusLevels[] = {325.0f};
    static constexpr ::dota::SpecialData kTreeDestructionRadiusData = \
             {0x0DDB9BD5u, 0x00000000u, { kTreeDestructionRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData miss_rate: 30.0f
    static constexpr float kMissRateLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kMissRateData = \
             {0x6BAECAE0u, 0x00000000u, { kMissRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 2.5f
    static constexpr float kDurationLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// LightRobes — `item_light_robes`.
    /// Target: CPassiveItem
class LightRobes : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::LightRobes;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// LunarCrest — `item_lunar_crest`.
    /// Target: CPassiveItem
class LunarCrest : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::LunarCrest;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Maelstrom — `item_maelstrom`.
    /// Target: CPassiveItem
class Maelstrom : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Maelstrom;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 25.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 25.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// chain_chance: 25.0
    Special<float> ChainChance() const noexcept { return Special<float>{h_, &kChainChanceData}; }
    /// chain_damage: 110.0
    Special<dota::Damage> ChainDamage() const noexcept { return Special<dota::Damage>{h_, &kChainDamageData}; }
    /// chain_strikes: 4.0
    Special<float> ChainStrikes() const noexcept { return Special<float>{h_, &kChainStrikesData}; }
    /// chain_radius: 650.0
    Special<dota::Distance> ChainRadius() const noexcept { return Special<dota::Distance>{h_, &kChainRadiusData}; }
    /// chain_delay: 0.25
    Special<dota::Duration> ChainDelay() const noexcept { return Special<dota::Duration>{h_, &kChainDelayData}; }
    /// chain_cooldown: 0.2
    Special<dota::Duration> ChainCooldown() const noexcept { return Special<dota::Duration>{h_, &kChainCooldownData}; }
    /// illusion_multiplier_pct: 100.0
    Special<dota::Percent> IllusionMultiplierPct() const noexcept { return Special<dota::Percent>{h_, &kIllusionMultiplierPctData}; }
    // kData bonus_damage: 25.0f
    static constexpr float kBonusDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 25.0f
    static constexpr float kBonusAttackSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_chance: 25.0f
    static constexpr float kChainChanceLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kChainChanceData = \
             {0x91462BDBu, 0x00000000u, { kChainChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_damage: 110.0f
    static constexpr float kChainDamageLevels[] = {110.0f};
    static constexpr ::dota::SpecialData kChainDamageData = \
             {0x8612952Au, 0x00000000u, { kChainDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_strikes: 4.0f
    static constexpr float kChainStrikesLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kChainStrikesData = \
             {0xEDDD6F96u, 0x00000000u, { kChainStrikesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_radius: 650.0f
    static constexpr float kChainRadiusLevels[] = {650.0f};
    static constexpr ::dota::SpecialData kChainRadiusData = \
             {0xFC604A29u, 0x00000000u, { kChainRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_delay: 0.25f
    static constexpr float kChainDelayLevels[] = {0.25f};
    static constexpr ::dota::SpecialData kChainDelayData = \
             {0x7A46C02Au, 0x00000000u, { kChainDelayLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_cooldown: 0.2f
    static constexpr float kChainCooldownLevels[] = {0.2f};
    static constexpr ::dota::SpecialData kChainCooldownData = \
             {0xF853E46Eu, 0x00000000u, { kChainCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_multiplier_pct: 100.0f
    static constexpr float kIllusionMultiplierPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kIllusionMultiplierPctData = \
             {0xEF67D730u, 0x00000000u, { kIllusionMultiplierPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MageSlayer — `item_mage_slayer`.
    /// Target: CPassiveItem
class MageSlayer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MageSlayer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_magical_armor: 18.0
    Special<float> BonusMagicalArmor() const noexcept { return Special<float>{h_, &kBonusMagicalArmorData}; }
    /// spell_amp_debuff: 40.0
    Special<float> SpellAmpDebuff() const noexcept { return Special<float>{h_, &kSpellAmpDebuffData}; }
    /// bonus_health_regen: 5.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 2.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_damage: 12.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// dps: 35.0
    Special<float> Dps() const noexcept { return Special<float>{h_, &kDpsData}; }
    // kData bonus_magical_armor: 18.0f
    static constexpr float kBonusMagicalArmorLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kBonusMagicalArmorData = \
             {0x684FBC75u, 0x00000000u, { kBonusMagicalArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp_debuff: 40.0f
    static constexpr float kSpellAmpDebuffLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kSpellAmpDebuffData = \
             {0xEE856D7Bu, 0x00000000u, { kSpellAmpDebuffLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 5.5f
    static constexpr float kBonusHealthRegenLevels[] = {5.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.5f
    static constexpr float kBonusManaRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 12.0f
    static constexpr float kBonusDamageLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData dps: 35.0f
    static constexpr float kDpsLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kDpsData = \
             {0xE22A4DFEu, 0x00000000u, { kDpsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MagnifyingMonocle — `item_magnifying_monocle`.
    /// Target: CPassiveItem
class MagnifyingMonocle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MagnifyingMonocle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_range: 100.0
    Special<dota::Distance> BonusAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBonusAttackRangeData}; }
    /// bonus_cast_range: 100.0
    Special<dota::Distance> BonusCastRange() const noexcept { return Special<dota::Distance>{h_, &kBonusCastRangeData}; }
    /// damage_disable: 6.0
    Special<dota::Damage> DamageDisable() const noexcept { return Special<dota::Damage>{h_, &kDamageDisableData}; }
    /// damage_threshold: 25.0
    Special<float> DamageThreshold() const noexcept { return Special<float>{h_, &kDamageThresholdData}; }
    // kData bonus_attack_range: 100.0f
    static constexpr float kBonusAttackRangeLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusAttackRangeData = \
             {0x7457FB7Fu, 0x00000000u, { kBonusAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_cast_range: 100.0f
    static constexpr float kBonusCastRangeLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusCastRangeData = \
             {0xABCBAB9Cu, 0x00000000u, { kBonusCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_disable: 6.0f
    static constexpr float kDamageDisableLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDamageDisableData = \
             {0xF663409Bu, 0x00000000u, { kDamageDisableLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_threshold: 25.0f
    static constexpr float kDamageThresholdLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageThresholdData = \
             {0x9C00B610u, 0x00000000u, { kDamageThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ManaDraught — `item_mana_draught`.
    /// Target: CNoTargetItem
class ManaDraught : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ManaDraught;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// mana_restore: 90.0
    Special<dota::Mana> ManaRestore() const noexcept { return Special<dota::Mana>{h_, &kManaRestoreData}; }
    /// mana_restore_pct: 3.0
    Special<dota::Percent> ManaRestorePct() const noexcept { return Special<dota::Percent>{h_, &kManaRestorePctData}; }
    /// heal_duration: 6.0
    Special<dota::Duration> HealDuration() const noexcept { return Special<dota::Duration>{h_, &kHealDurationData}; }
    /// water_acceleration: 30.0
    Special<float> WaterAcceleration() const noexcept { return Special<float>{h_, &kWaterAccelerationData}; }
    // kData mana_restore: 90.0f
    static constexpr float kManaRestoreLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kManaRestoreData = \
             {0xF1149417u, 0x00000000u, { kManaRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_restore_pct: 3.0f
    static constexpr float kManaRestorePctLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kManaRestorePctData = \
             {0xE914312Fu, 0x00000000u, { kManaRestorePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_duration: 6.0f
    static constexpr float kHealDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kHealDurationData = \
             {0x2800C0A4u, 0x00000000u, { kHealDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData water_acceleration: 30.0f
    static constexpr float kWaterAccelerationLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kWaterAccelerationData = \
             {0x64D0C8D5u, 0x00000000u, { kWaterAccelerationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ManaclesOfPower — `item_manacles_of_power`.
    /// Target: CPassiveItem
class ManaclesOfPower : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ManaclesOfPower;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// MangoTree — `item_mango_tree`.
    /// Target: CTargetedPointItem
class MangoTree : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::MangoTree;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// seconds: 60.0
    Special<float> Seconds() const noexcept { return Special<float>{h_, &kSecondsData}; }
    // kData seconds: 60.0f
    static constexpr float kSecondsLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSecondsData = \
             {0x66B6CDEAu, 0x00000000u, { kSecondsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Manta — `item_manta`.
    /// Target: CNoTargetItem
class Manta : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Manta;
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

    /// Mantle — `item_mantle`.
    /// Target: CPassiveItem
class Mantle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Mantle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 3.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    // kData bonus_intellect: 3.0f
    static constexpr float kBonusIntellectLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MartyrsPlate — `item_martyrs_plate`.
    /// Target: CNoTargetItem
class MartyrsPlate : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MartyrsPlate;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 10.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// magic_resist: 25.0
    Special<float> MagicResist() const noexcept { return Special<float>{h_, &kMagicResistData}; }
    /// damage_redirection: 25.0
    Special<dota::Damage> DamageRedirection() const noexcept { return Special<dota::Damage>{h_, &kDamageRedirectionData}; }
    /// aura_radius: 900.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// hp_regen: 7.0
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    // kData duration: 10.0f
    static constexpr float kDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resist: 25.0f
    static constexpr float kMagicResistLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kMagicResistData = \
             {0x7D84C53Bu, 0x00000000u, { kMagicResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_redirection: 25.0f
    static constexpr float kDamageRedirectionLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageRedirectionData = \
             {0xED4E3B89u, 0x00000000u, { kDamageRedirectionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 900.0f
    static constexpr float kAuraRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen: 7.0f
    static constexpr float kHpRegenLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MaskOfMadness — `item_mask_of_madness`.
    /// Target: CNoTargetItem
class MaskOfMadness : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MaskOfMadness;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_damage: 15.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 10.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// lifesteal_percent: 22.0
    Special<dota::Percent> LifestealPercent() const noexcept { return Special<dota::Percent>{h_, &kLifestealPercentData}; }
    /// berserk_bonus_attack_speed: 100.0
    Special<float> BerserkBonusAttackSpeed() const noexcept { return Special<float>{h_, &kBerserkBonusAttackSpeedData}; }
    /// berserk_bonus_movement_speed_melee: 12.0
    Special<float> BerserkBonusMovementSpeedMelee() const noexcept { return Special<float>{h_, &kBerserkBonusMovementSpeedMeleeData}; }
    /// berserk_bonus_movement_speed: 6.0
    Special<float> BerserkBonusMovementSpeed() const noexcept { return Special<float>{h_, &kBerserkBonusMovementSpeedData}; }
    /// berserk_armor_reduction: 7.0
    Special<float> BerserkArmorReduction() const noexcept { return Special<float>{h_, &kBerserkArmorReductionData}; }
    /// berserk_slow_resist_melee: 30.0
    Special<float> BerserkSlowResistMelee() const noexcept { return Special<float>{h_, &kBerserkSlowResistMeleeData}; }
    /// berserk_slow_resist: 15.0
    Special<float> BerserkSlowResist() const noexcept { return Special<float>{h_, &kBerserkSlowResistData}; }
    /// berserk_duration: 6.0
    Special<dota::Duration> BerserkDuration() const noexcept { return Special<dota::Duration>{h_, &kBerserkDurationData}; }
    // kData bonus_damage: 15.0f
    static constexpr float kBonusDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 10.0f
    static constexpr float kBonusAttackSpeedLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal_percent: 22.0f
    static constexpr float kLifestealPercentLevels[] = {22.0f};
    static constexpr ::dota::SpecialData kLifestealPercentData = \
             {0x24F0CD0Cu, 0x00000000u, { kLifestealPercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_bonus_attack_speed: 100.0f
    static constexpr float kBerserkBonusAttackSpeedLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBerserkBonusAttackSpeedData = \
             {0xB0BF908Eu, 0x00000000u, { kBerserkBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_bonus_movement_speed_melee: 12.0f
    static constexpr float kBerserkBonusMovementSpeedMeleeLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBerserkBonusMovementSpeedMeleeData = \
             {0x525C538Cu, 0x00000000u, { kBerserkBonusMovementSpeedMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_bonus_movement_speed: 6.0f
    static constexpr float kBerserkBonusMovementSpeedLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBerserkBonusMovementSpeedData = \
             {0xB78D0C2Fu, 0x00000000u, { kBerserkBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_armor_reduction: 7.0f
    static constexpr float kBerserkArmorReductionLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBerserkArmorReductionData = \
             {0x88D68183u, 0x00000000u, { kBerserkArmorReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_slow_resist_melee: 30.0f
    static constexpr float kBerserkSlowResistMeleeLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBerserkSlowResistMeleeData = \
             {0x71C192E9u, 0x00000000u, { kBerserkSlowResistMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_slow_resist: 15.0f
    static constexpr float kBerserkSlowResistLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBerserkSlowResistData = \
             {0x54CFC8C2u, 0x00000000u, { kBerserkSlowResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData berserk_duration: 6.0f
    static constexpr float kBerserkDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBerserkDurationData = \
             {0x42C693DAu, 0x00000000u, { kBerserkDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MechanicalArm — `item_mechanical_arm`.
    /// Target: CPassiveItem
class MechanicalArm : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MechanicalArm;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bat: 0.1
    Special<float> Bat() const noexcept { return Special<float>{h_, &kBatData}; }
    /// stun_chance: 10.0
    Special<float> StunChance() const noexcept { return Special<float>{h_, &kStunChanceData}; }
    // kData bat: 0.1f
    static constexpr float kBatLevels[] = {0.1f};
    static constexpr ::dota::SpecialData kBatData = \
             {0x70B773A8u, 0x00000000u, { kBatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stun_chance: 10.0f
    static constexpr float kStunChanceLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kStunChanceData = \
             {0xB823A2E2u, 0x00000000u, { kStunChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MedallionOfCourage — `item_medallion_of_courage`.
    /// Target: CTargetedUnitItem
class MedallionOfCourage : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::MedallionOfCourage;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// ally_armor: 10.0
    Special<float> AllyArmor() const noexcept { return Special<float>{h_, &kAllyArmorData}; }
    /// enemy_armor: -6.0
    Special<float> EnemyArmor() const noexcept { return Special<float>{h_, &kEnemyArmorData}; }
    /// duration: 8.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData ally_armor: 10.0f
    static constexpr float kAllyArmorLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kAllyArmorData = \
             {0x4184F65Fu, 0x00000000u, { kAllyArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_armor: -6.0f
    static constexpr float kEnemyArmorLevels[] = {-6.0f};
    static constexpr ::dota::SpecialData kEnemyArmorData = \
             {0x2181045Bu, 0x00000000u, { kEnemyArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 8.0f
    static constexpr float kDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MetamorphicMandible — `item_metamorphic_mandible`.
    /// Target: CNoTargetItem
class MetamorphicMandible : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MetamorphicMandible;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 5.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_magic_resistance: 40.0
    Special<float> BonusMagicResistance() const noexcept { return Special<float>{h_, &kBonusMagicResistanceData}; }
    /// bonus_movespeed: 15.0
    Special<float> BonusMovespeed() const noexcept { return Special<float>{h_, &kBonusMovespeed_2Data}; }
    /// size_decrease: 20.0
    Special<float> SizeDecrease() const noexcept { return Special<float>{h_, &kSizeDecreaseData}; }
    /// armor_decrease: 30.0
    Special<float> ArmorDecrease() const noexcept { return Special<float>{h_, &kArmorDecreaseData}; }
    // kData duration: 5.0f
    static constexpr float kDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_magic_resistance: 40.0f
    static constexpr float kBonusMagicResistanceLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusMagicResistanceData = \
             {0xBBCE09F8u, 0x00000000u, { kBonusMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movespeed: 15.0f
    static constexpr float kBonusMovespeed_2Levels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusMovespeed_2Data = \
             {0x4A09E6EBu, 0x00000000u, { kBonusMovespeed_2Levels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData size_decrease: 20.0f
    static constexpr float kSizeDecreaseLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kSizeDecreaseData = \
             {0x44F51175u, 0x00000000u, { kSizeDecreaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor_decrease: 30.0f
    static constexpr float kArmorDecreaseLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kArmorDecreaseData = \
             {0xE10C97CDu, 0x00000000u, { kArmorDecreaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MeteorHammer — `item_meteor_hammer`.
    /// Target: CTargetedPointItem
class MeteorHammer : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::MeteorHammer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    WorldPos CastPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecCastPosition); } // m_vecCastPosition
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
    /// land_time: 0.5
    Special<dota::Duration> LandTime() const noexcept { return Special<dota::Duration>{h_, &kLandTimeData}; }
    /// impact_radius: 400.0
    Special<dota::Distance> ImpactRadius() const noexcept { return Special<dota::Distance>{h_, &kImpactRadiusData}; }
    /// impact_damage_units: 150.0
    Special<dota::Damage> ImpactDamageUnits() const noexcept { return Special<dota::Damage>{h_, &kImpactDamageUnitsData}; }
    Special<dota::Damage> ImpactDamageBuildings() const noexcept { return Special<dota::Damage>{h_, &kImpactDamageBuildingsData}; }
    /// bonus_strength: 6.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 6.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 22.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// spell_amp: 6.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// mana_regen_multiplier: 20.0
    Special<float> ManaRegenMultiplier() const noexcept { return Special<float>{h_, &kManaRegenMultiplierData}; }
    /// burn_dps_units: 60.0
    Special<float> BurnDpsUnits() const noexcept { return Special<float>{h_, &kBurnDpsUnitsData}; }
    /// burn_slow: 15.0
    Special<float> BurnSlow() const noexcept { return Special<float>{h_, &kBurnSlowData}; }
    /// burn_duration: 6.0
    Special<dota::Duration> BurnDuration() const noexcept { return Special<dota::Duration>{h_, &kBurnDurationData}; }
    /// burn_interval: 1.0
    Special<dota::Duration> BurnInterval() const noexcept { return Special<dota::Duration>{h_, &kBurnIntervalData}; }
    /// max_duration: 2.0
    Special<dota::Duration> MaxDuration() const noexcept { return Special<dota::Duration>{h_, &kMaxDurationData}; }
    /// building_damage_pct: 75.0
    Special<dota::Percent> BuildingDamagePct() const noexcept { return Special<dota::Percent>{h_, &kBuildingDamagePctData}; }
    /// enemy_particles_visible: 0.0
    Special<float> EnemyParticlesVisible() const noexcept { return Special<float>{h_, &kEnemyParticlesVisibleData}; }
    // kData land_time: 0.5f
    static constexpr float kLandTimeLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kLandTimeData = \
             {0xF2351A30u, 0x00000000u, { kLandTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_radius: 400.0f
    static constexpr float kImpactRadiusLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kImpactRadiusData = \
             {0xD3B518EEu, 0x00000000u, { kImpactRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_damage_units: 150.0f
    static constexpr float kImpactDamageUnitsLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kImpactDamageUnitsData = \
             {0x1B73C1E5u, 0x00000000u, { kImpactDamageUnitsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    static constexpr ::dota::SpecialData kImpactDamageBuildingsData = \
             {0xE0E7003Fu, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 6.0f
    static constexpr float kBonusStrengthLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 6.0f
    static constexpr float kBonusAgilityLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 22.0f
    static constexpr float kBonusIntellectLevels[] = {22.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 6.0f
    static constexpr float kSpellAmpLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_multiplier: 20.0f
    static constexpr float kManaRegenMultiplierLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kManaRegenMultiplierData = \
             {0xD6895E72u, 0x00000000u, { kManaRegenMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_dps_units: 60.0f
    static constexpr float kBurnDpsUnitsLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBurnDpsUnitsData = \
             {0x00A1274Eu, 0x00000000u, { kBurnDpsUnitsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_slow: 15.0f
    static constexpr float kBurnSlowLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBurnSlowData = \
             {0x022F4638u, 0x00000000u, { kBurnSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_duration: 6.0f
    static constexpr float kBurnDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBurnDurationData = \
             {0x8EB7B88Du, 0x00000000u, { kBurnDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_interval: 1.0f
    static constexpr float kBurnIntervalLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBurnIntervalData = \
             {0x2DF440F8u, 0x00000000u, { kBurnIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_duration: 2.0f
    static constexpr float kMaxDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kMaxDurationData = \
             {0xDD212BCEu, 0x00000000u, { kMaxDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData building_damage_pct: 75.0f
    static constexpr float kBuildingDamagePctLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kBuildingDamagePctData = \
             {0x933657C3u, 0x00000000u, { kBuildingDamagePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_particles_visible: 0.0f
    static constexpr float kEnemyParticlesVisibleLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kEnemyParticlesVisibleData = \
             {0x8A104C6Au, 0x00000000u, { kEnemyParticlesVisibleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MindBreaker — `item_mind_breaker`.
    /// Target: CPassiveItem
class MindBreaker : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MindBreaker;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// magic_damage: 0.0
    Special<dota::Damage> MagicDamage() const noexcept { return Special<dota::Damage>{h_, &kMagicDamageData}; }
    /// attack_speed: 0.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    /// duration: 2.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData magic_damage: 0.0f
    static constexpr float kMagicDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMagicDamageData = \
             {0x801E99A4u, 0x00000000u, { kMagicDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_speed: 0.0f
    static constexpr float kAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 2.0f
    static constexpr float kDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MinotaurHorn — `item_minotaur_horn`.
    /// Target: CNoTargetItem
class MinotaurHorn : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MinotaurHorn;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// magic_resist: 60.0
    Special<float> MagicResist() const noexcept { return Special<float>{h_, &kMagicResistData}; }
    /// model_scale: 40.0
    Special<float> ModelScale() const noexcept { return Special<float>{h_, &kModelScaleData}; }
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resist: 60.0f
    static constexpr float kMagicResistLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kMagicResistData = \
             {0x7D84C53Bu, 0x00000000u, { kMagicResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData model_scale: 40.0f
    static constexpr float kModelScaleLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kModelScaleData = \
             {0x2180145Fu, 0x00000000u, { kModelScaleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MirrorShield — `item_mirror_shield`.
    /// Target: CPassiveItem
class MirrorShield : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MirrorShield;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// reflect_chance: 75.0
    Special<float> ReflectChance() const noexcept { return Special<float>{h_, &kReflectChanceData}; }
    /// all_stats: 0.0
    Special<float> AllStats() const noexcept { return Special<float>{h_, &kAllStatsData}; }
    /// block_cooldown: 12.0
    Special<dota::Duration> BlockCooldown() const noexcept { return Special<dota::Duration>{h_, &kBlockCooldownData}; }
    // kData reflect_chance: 75.0f
    static constexpr float kReflectChanceLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kReflectChanceData = \
             {0x53E9C97Fu, 0x00000000u, { kReflectChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData all_stats: 0.0f
    static constexpr float kAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAllStatsData = \
             {0x76060370u, 0x00000000u, { kAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_cooldown: 12.0f
    static constexpr float kBlockCooldownLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBlockCooldownData = \
             {0x85B5FAE2u, 0x00000000u, { kBlockCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Misericorde — `item_misericorde`.
    /// Target: CPassiveItem
class Misericorde : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Misericorde;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage: 0.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// bonus_damage: 7.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// missing_hp: 10.0
    Special<float> MissingHp() const noexcept { return Special<float>{h_, &kMissingHpData}; }
    /// aspd: 0.0
    Special<float> Aspd() const noexcept { return Special<float>{h_, &kAspdData}; }
    // kData damage: 0.0f
    static constexpr float kDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 7.0f
    static constexpr float kBonusDamageLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData missing_hp: 10.0f
    static constexpr float kMissingHpLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMissingHpData = \
             {0xE30A9770u, 0x00000000u, { kMissingHpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aspd: 0.0f
    static constexpr float kAspdLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAspdData = \
             {0xFAECE119u, 0x00000000u, { kAspdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MithrilHammer — `item_mithril_hammer`.
    /// Target: CPassiveItem
class MithrilHammer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MithrilHammer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 24.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_damage: 24.0f
    static constexpr float kBonusDamageLevels[] = {24.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Mjollnir — `item_mjollnir`.
    /// Target: CTargetedUnitItem
class Mjollnir : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Mjollnir;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_damage: 25.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 90.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// static_duration: 12.0
    Special<dota::Duration> StaticDuration() const noexcept { return Special<dota::Duration>{h_, &kStaticDurationData}; }
    /// static_chance: 20.0
    Special<float> StaticChance() const noexcept { return Special<float>{h_, &kStaticChanceData}; }
    /// static_strikes: 4.0
    Special<float> StaticStrikes() const noexcept { return Special<float>{h_, &kStaticStrikesData}; }
    /// static_damage: 225.0
    Special<dota::Damage> StaticDamage() const noexcept { return Special<dota::Damage>{h_, &kStaticDamageData}; }
    /// static_primary_radius: 600.0
    Special<dota::Distance> StaticPrimaryRadius() const noexcept { return Special<dota::Distance>{h_, &kStaticPrimaryRadiusData}; }
    /// static_seconary_radius: 900.0
    Special<dota::Distance> StaticSeconaryRadius() const noexcept { return Special<dota::Distance>{h_, &kStaticSeconaryRadiusData}; }
    /// static_radius: 900.0
    Special<dota::Distance> StaticRadius() const noexcept { return Special<dota::Distance>{h_, &kStaticRadiusData}; }
    /// static_cooldown: 1.0
    Special<dota::Duration> StaticCooldown() const noexcept { return Special<dota::Duration>{h_, &kStaticCooldownData}; }
    /// chain_chance: 25.0
    Special<float> ChainChance() const noexcept { return Special<float>{h_, &kChainChanceData}; }
    /// chain_damage: 180.0
    Special<dota::Damage> ChainDamage() const noexcept { return Special<dota::Damage>{h_, &kChainDamageData}; }
    /// chain_strikes: 12.0
    Special<float> ChainStrikes() const noexcept { return Special<float>{h_, &kChainStrikesData}; }
    /// chain_radius: 650.0
    Special<dota::Distance> ChainRadius() const noexcept { return Special<dota::Distance>{h_, &kChainRadiusData}; }
    /// chain_delay: 0.25
    Special<dota::Duration> ChainDelay() const noexcept { return Special<dota::Duration>{h_, &kChainDelayData}; }
    /// chain_cooldown: 0.2
    Special<dota::Duration> ChainCooldown() const noexcept { return Special<dota::Duration>{h_, &kChainCooldownData}; }
    /// max_charges: 0.0
    Special<float> MaxCharges() const noexcept { return Special<float>{h_, &kMaxChargesData}; }
    /// illusion_multiplier_pct: 100.0
    Special<dota::Percent> IllusionMultiplierPct() const noexcept { return Special<dota::Percent>{h_, &kIllusionMultiplierPctData}; }
    // kData bonus_damage: 25.0f
    static constexpr float kBonusDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 90.0f
    static constexpr float kBonusAttackSpeedLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_duration: 12.0f
    static constexpr float kStaticDurationLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kStaticDurationData = \
             {0x6BA78AC4u, 0x00000000u, { kStaticDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_chance: 20.0f
    static constexpr float kStaticChanceLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kStaticChanceData = \
             {0x5FB7A5A8u, 0x00000000u, { kStaticChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_strikes: 4.0f
    static constexpr float kStaticStrikesLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kStaticStrikesData = \
             {0x45B4987Fu, 0x00000000u, { kStaticStrikesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_damage: 225.0f
    static constexpr float kStaticDamageLevels[] = {225.0f};
    static constexpr ::dota::SpecialData kStaticDamageData = \
             {0xA532CD8Du, 0x00000000u, { kStaticDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_primary_radius: 600.0f
    static constexpr float kStaticPrimaryRadiusLevels[] = {600.0f};
    static constexpr ::dota::SpecialData kStaticPrimaryRadiusData = \
             {0x506513CDu, 0x00000000u, { kStaticPrimaryRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_seconary_radius: 900.0f
    static constexpr float kStaticSeconaryRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kStaticSeconaryRadiusData = \
             {0x7C83E7E5u, 0x00000000u, { kStaticSeconaryRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_radius: 900.0f
    static constexpr float kStaticRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kStaticRadiusData = \
             {0x5E86AE32u, 0x00000000u, { kStaticRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData static_cooldown: 1.0f
    static constexpr float kStaticCooldownLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kStaticCooldownData = \
             {0xE1410E85u, 0x00000000u, { kStaticCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_chance: 25.0f
    static constexpr float kChainChanceLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kChainChanceData = \
             {0x91462BDBu, 0x00000000u, { kChainChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_damage: 180.0f
    static constexpr float kChainDamageLevels[] = {180.0f};
    static constexpr ::dota::SpecialData kChainDamageData = \
             {0x8612952Au, 0x00000000u, { kChainDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_strikes: 12.0f
    static constexpr float kChainStrikesLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kChainStrikesData = \
             {0xEDDD6F96u, 0x00000000u, { kChainStrikesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_radius: 650.0f
    static constexpr float kChainRadiusLevels[] = {650.0f};
    static constexpr ::dota::SpecialData kChainRadiusData = \
             {0xFC604A29u, 0x00000000u, { kChainRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_delay: 0.25f
    static constexpr float kChainDelayLevels[] = {0.25f};
    static constexpr ::dota::SpecialData kChainDelayData = \
             {0x7A46C02Au, 0x00000000u, { kChainDelayLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chain_cooldown: 0.2f
    static constexpr float kChainCooldownLevels[] = {0.2f};
    static constexpr ::dota::SpecialData kChainCooldownData = \
             {0xF853E46Eu, 0x00000000u, { kChainCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_charges: 0.0f
    static constexpr float kMaxChargesLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMaxChargesData = \
             {0x51CA0323u, 0x00000000u, { kMaxChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_multiplier_pct: 100.0f
    static constexpr float kIllusionMultiplierPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kIllusionMultiplierPctData = \
             {0xEF67D730u, 0x00000000u, { kIllusionMultiplierPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MonkeyKingBar — `item_monkey_king_bar`.
    /// Target: CPassiveItem
class MonkeyKingBar : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MonkeyKingBar;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 55.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_attack_speed: 50.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_chance: 80.0
    Special<float> BonusChance() const noexcept { return Special<float>{h_, &kBonusChanceData}; }
    /// bonus_chance_damage: 70.0
    Special<float> BonusChanceDamage() const noexcept { return Special<float>{h_, &kBonusChanceDamageData}; }
    /// bonus_chance_damage_illu: 30.0
    Special<float> BonusChanceDamageIllu() const noexcept { return Special<float>{h_, &kBonusChanceDamageIlluData}; }
    // kData bonus_damage: 55.0f
    static constexpr float kBonusDamageLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 50.0f
    static constexpr float kBonusAttackSpeedLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_chance: 80.0f
    static constexpr float kBonusChanceLevels[] = {80.0f};
    static constexpr ::dota::SpecialData kBonusChanceData = \
             {0x068412FDu, 0x00000000u, { kBonusChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_chance_damage: 70.0f
    static constexpr float kBonusChanceDamageLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kBonusChanceDamageData = \
             {0x0A0A1563u, 0x00000000u, { kBonusChanceDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_chance_damage_illu: 30.0f
    static constexpr float kBonusChanceDamageIlluLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusChanceDamageIlluData = \
             {0x41291BB6u, 0x00000000u, { kBonusChanceDamageIlluLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MoonShard — `item_moon_shard`.
    /// Target: CTargetedUnitItem
class MoonShard : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::MoonShard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_attack_speed: 140.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_night_vision: 400.0
    Special<float> BonusNightVision() const noexcept { return Special<float>{h_, &kBonusNightVisionData}; }
    /// consumed_bonus: 60.0
    Special<float> ConsumedBonus() const noexcept { return Special<float>{h_, &kConsumedBonusData}; }
    /// consumed_bonus_night_vision: 200.0
    Special<float> ConsumedBonusNightVision() const noexcept { return Special<float>{h_, &kConsumedBonusNightVisionData}; }
    // kData bonus_attack_speed: 140.0f
    static constexpr float kBonusAttackSpeedLevels[] = {140.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_night_vision: 400.0f
    static constexpr float kBonusNightVisionLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kBonusNightVisionData = \
             {0xD1C6832Eu, 0x00000000u, { kBonusNightVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData consumed_bonus: 60.0f
    static constexpr float kConsumedBonusLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kConsumedBonusData = \
             {0x8CEFC8D7u, 0x00000000u, { kConsumedBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData consumed_bonus_night_vision: 200.0f
    static constexpr float kConsumedBonusNightVisionLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kConsumedBonusNightVisionData = \
             {0x44A8E797u, 0x00000000u, { kConsumedBonusNightVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MuertasGun — `item_muertas_gun`.
    /// Target: CVectorTargetItem
    /// Range: 1000.0
class MuertasGun : public CVectorTargetItem {
public:
    static constexpr ItemId kId = ItemId::MuertasGun;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CVectorTargetItem;
    using Base::Base;
    /// radius: 100.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// damage: 300.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// speed: 2000.0
    Special<float> Speed() const noexcept { return Special<float>{h_, &kSpeedData}; }
    /// AbilityCastRange: 1000.0
    Special<dota::Distance> AbilityCastRange() const noexcept { return Special<dota::Distance>{h_, &kAbilityCastRangeData}; }
    /// ricochet_radius_start: 115.0
    Special<dota::Distance> RicochetRadiusStart() const noexcept { return Special<dota::Distance>{h_, &kRicochetRadiusStartData}; }
    /// ricochet_radius_end: 115.0
    Special<dota::Distance> RicochetRadiusEnd() const noexcept { return Special<dota::Distance>{h_, &kRicochetRadiusEndData}; }
    /// ricochet_stun_duration: 2.0
    Special<dota::Duration> RicochetStunDuration() const noexcept { return Special<dota::Duration>{h_, &kRicochetStunDurationData}; }
    /// ricochet_distance_multiplier: 1.0
    Special<float> RicochetDistanceMultiplier() const noexcept { return Special<float>{h_, &kRicochetDistanceMultiplierData}; }
    /// ricochet_fear_duration: 2.0
    Special<dota::Duration> RicochetFearDuration() const noexcept { return Special<dota::Duration>{h_, &kRicochetFearDurationData}; }
    /// impact_slow_percent: -100.0
    Special<dota::Percent> ImpactSlowPercent() const noexcept { return Special<dota::Percent>{h_, &kImpactSlowPercentData}; }
    /// impact_slow_duration: 0.5
    Special<dota::Duration> ImpactSlowDuration() const noexcept { return Special<dota::Duration>{h_, &kImpactSlowDurationData}; }
    /// bonus_cast_pct: 100.0
    Special<dota::Percent> BonusCastPct() const noexcept { return Special<dota::Percent>{h_, &kBonusCastPctData}; }
    /// bonus_spell_amp: 100.0
    Special<float> BonusSpellAmp() const noexcept { return Special<float>{h_, &kBonusSpellAmpData}; }
    /// health_pct_penalty: 70.0
    Special<float> HealthPctPenalty() const noexcept { return Special<float>{h_, &kHealthPctPenaltyData}; }
    // kData radius: 100.0f
    static constexpr float kRadiusLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 300.0f
    static constexpr float kDamageLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData speed: 2000.0f
    static constexpr float kSpeedLevels[] = {2000.0f};
    static constexpr ::dota::SpecialData kSpeedData = \
             {0x7B80C780u, 0x00000000u, { kSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData AbilityCastRange: 1000.0f
    static constexpr float kAbilityCastRangeLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kAbilityCastRangeData = \
             {0xDB898C9Fu, 0x00000000u, { kAbilityCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ricochet_radius_start: 115.0f
    static constexpr float kRicochetRadiusStartLevels[] = {115.0f};
    static constexpr ::dota::SpecialData kRicochetRadiusStartData = \
             {0x9352C91Cu, 0x00000000u, { kRicochetRadiusStartLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ricochet_radius_end: 115.0f
    static constexpr float kRicochetRadiusEndLevels[] = {115.0f};
    static constexpr ::dota::SpecialData kRicochetRadiusEndData = \
             {0x7552C105u, 0x00000000u, { kRicochetRadiusEndLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ricochet_stun_duration: 2.0f
    static constexpr float kRicochetStunDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kRicochetStunDurationData = \
             {0xF2F5E082u, 0x00000000u, { kRicochetStunDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ricochet_distance_multiplier: 1.0f
    static constexpr float kRicochetDistanceMultiplierLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kRicochetDistanceMultiplierData = \
             {0xB60DECC8u, 0x00000000u, { kRicochetDistanceMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ricochet_fear_duration: 2.0f
    static constexpr float kRicochetFearDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kRicochetFearDurationData = \
             {0xE65A4DECu, 0x00000000u, { kRicochetFearDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_slow_percent: -100.0f
    static constexpr float kImpactSlowPercentLevels[] = {-100.0f};
    static constexpr ::dota::SpecialData kImpactSlowPercentData = \
             {0xE2E3C49Fu, 0x00000000u, { kImpactSlowPercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_slow_duration: 0.5f
    static constexpr float kImpactSlowDurationLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kImpactSlowDurationData = \
             {0x6EFE2C2Au, 0x00000000u, { kImpactSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_cast_pct: 100.0f
    static constexpr float kBonusCastPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusCastPctData = \
             {0x0ED7EEC2u, 0x00000000u, { kBonusCastPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_amp: 100.0f
    static constexpr float kBonusSpellAmpLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusSpellAmpData = \
             {0x7C9E6470u, 0x00000000u, { kBonusSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_pct_penalty: 70.0f
    static constexpr float kHealthPctPenaltyLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kHealthPctPenaltyData = \
             {0x91CD606Du, 0x00000000u, { kHealthPctPenaltyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MutationTombstone — `item_mutation_tombstone`.
    /// Target: CNoTargetItem
class MutationTombstone : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MutationTombstone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// MysteriousHat — `item_mysterious_hat`.
    /// Target: CPassiveItem
class MysteriousHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MysteriousHat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 50.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// spell_amp: 5.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// manacost_reduction: 5.0
    Special<float> ManacostReduction() const noexcept { return Special<float>{h_, &kManacostReductionData}; }
    // kData bonus_health: 50.0f
    static constexpr float kBonusHealthLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 5.0f
    static constexpr float kSpellAmpLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData manacost_reduction: 5.0f
    static constexpr float kManacostReductionLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kManacostReductionData = \
             {0xA9545665u, 0x00000000u, { kManacostReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MysticStaff — `item_mystic_staff`.
    /// Target: CPassiveItem
class MysticStaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MysticStaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    // kData bonus_intellect: 25.0f
    static constexpr float kBonusIntellectLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Necronomicon — `item_necronomicon`.
    /// Target: CNoTargetItem
class Necronomicon : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Necronomicon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    Handle Warrior() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWarrior); } // m_hWarrior
    Handle Archer() const noexcept { return ReadField<Handle>(schema::FieldId::m_hArcher); } // m_hArcher
    /// bonus_strength: 6.0/12.0/18.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 15.0/20.0/25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// summon_duration: 60.0
    Special<dota::Duration> SummonDuration() const noexcept { return Special<dota::Duration>{h_, &kSummonDurationData}; }
    /// warrior_health_tooltip: 800.0/1200.0/1600.0
    Special<float> WarriorHealthTooltip() const noexcept { return Special<float>{h_, &kWarriorHealthTooltipData}; }
    /// warrior_damage_tooltip: 25.0/45.0/65.0
    Special<float> WarriorDamageTooltip() const noexcept { return Special<float>{h_, &kWarriorDamageTooltipData}; }
    /// warrior_mana_feedback: 30.0/40.0/50.0
    Special<float> WarriorManaFeedback() const noexcept { return Special<float>{h_, &kWarriorManaFeedbackData}; }
    /// warrior_mana_break_tooltip: 30.0/40.0/50.0
    Special<float> WarriorManaBreakTooltip() const noexcept { return Special<float>{h_, &kWarriorManaBreakTooltipData}; }
    /// explosion: 600.0/700.0/800.0
    Special<float> Explosion() const noexcept { return Special<float>{h_, &kExplosionData}; }
    /// warrior_truesight: 400.0/800.0/1200.0
    Special<float> WarriorTruesight() const noexcept { return Special<float>{h_, &kWarriorTruesightData}; }
    /// archer_health_tooltip: 800.0/1200.0/1600.0
    Special<float> ArcherHealthTooltip() const noexcept { return Special<float>{h_, &kArcherHealthTooltipData}; }
    /// archer_damage_tooltip: 37.0/57.0/75.0
    Special<float> ArcherDamageTooltip() const noexcept { return Special<float>{h_, &kArcherDamageTooltipData}; }
    /// archer_mana_burn: 125.0/175.0/225.0
    Special<dota::Mana> ArcherManaBurn() const noexcept { return Special<dota::Mana>{h_, &kArcherManaBurnData}; }
    /// archer_aura_radius_tooltip: 1200.0
    Special<float> ArcherAuraRadiusTooltip() const noexcept { return Special<float>{h_, &kArcherAuraRadiusTooltipData}; }
    /// archer_move_speed: 5.0/7.0/9.0
    Special<float> ArcherMoveSpeed() const noexcept { return Special<float>{h_, &kArcherMoveSpeedData}; }
    // kData bonus_strength: 6.0f/12.0f/18.0f
    static constexpr float kBonusStrengthLevels[] = {6.0f, 12.0f, 18.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 15.0f/20.0f/25.0f
    static constexpr float kBonusIntellectLevels[] = {15.0f, 20.0f, 25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData summon_duration: 60.0f
    static constexpr float kSummonDurationLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSummonDurationData = \
             {0x078600BBu, 0x00000000u, { kSummonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_health_tooltip: 800.0f/1200.0f/1600.0f
    static constexpr float kWarriorHealthTooltipLevels[] = {800.0f, 1200.0f, 1600.0f};
    static constexpr ::dota::SpecialData kWarriorHealthTooltipData = \
             {0x88DCCF60u, 0x00000000u, { kWarriorHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_damage_tooltip: 25.0f/45.0f/65.0f
    static constexpr float kWarriorDamageTooltipLevels[] = {25.0f, 45.0f, 65.0f};
    static constexpr ::dota::SpecialData kWarriorDamageTooltipData = \
             {0x06B47BFBu, 0x00000000u, { kWarriorDamageTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_mana_feedback: 30.0f/40.0f/50.0f
    static constexpr float kWarriorManaFeedbackLevels[] = {30.0f, 40.0f, 50.0f};
    static constexpr ::dota::SpecialData kWarriorManaFeedbackData = \
             {0x8896C3DDu, 0x00000000u, { kWarriorManaFeedbackLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_mana_break_tooltip: 30.0f/40.0f/50.0f
    static constexpr float kWarriorManaBreakTooltipLevels[] = {30.0f, 40.0f, 50.0f};
    static constexpr ::dota::SpecialData kWarriorManaBreakTooltipData = \
             {0x458D7D9Du, 0x00000000u, { kWarriorManaBreakTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData explosion: 600.0f/700.0f/800.0f
    static constexpr float kExplosionLevels[] = {600.0f, 700.0f, 800.0f};
    static constexpr ::dota::SpecialData kExplosionData = \
             {0x02BB1FE0u, 0x00000000u, { kExplosionLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_truesight: 400.0f/800.0f/1200.0f
    static constexpr float kWarriorTruesightLevels[] = {400.0f, 800.0f, 1200.0f};
    static constexpr ::dota::SpecialData kWarriorTruesightData = \
             {0x8C436E7Bu, 0x00000000u, { kWarriorTruesightLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_health_tooltip: 800.0f/1200.0f/1600.0f
    static constexpr float kArcherHealthTooltipLevels[] = {800.0f, 1200.0f, 1600.0f};
    static constexpr ::dota::SpecialData kArcherHealthTooltipData = \
             {0x20023951u, 0x00000000u, { kArcherHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_damage_tooltip: 37.0f/57.0f/75.0f
    static constexpr float kArcherDamageTooltipLevels[] = {37.0f, 57.0f, 75.0f};
    static constexpr ::dota::SpecialData kArcherDamageTooltipData = \
             {0x002C69FAu, 0x00000000u, { kArcherDamageTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_mana_burn: 125.0f/175.0f/225.0f
    static constexpr float kArcherManaBurnLevels[] = {125.0f, 175.0f, 225.0f};
    static constexpr ::dota::SpecialData kArcherManaBurnData = \
             {0x7D43A668u, 0x00000000u, { kArcherManaBurnLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_aura_radius_tooltip: 1200.0f
    static constexpr float kArcherAuraRadiusTooltipLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kArcherAuraRadiusTooltipData = \
             {0x99C9EAC3u, 0x00000000u, { kArcherAuraRadiusTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_move_speed: 5.0f/7.0f/9.0f
    static constexpr float kArcherMoveSpeedLevels[] = {5.0f, 7.0f, 9.0f};
    static constexpr ::dota::SpecialData kArcherMoveSpeedData = \
             {0x7DF3602Eu, 0x00000000u, { kArcherMoveSpeedLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Necronomicon2 — `necronomicon2`.
    /// Target: CNoTargetItem
class Necronomicon2 : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Necronomicon2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_strength: 6.0/12.0/18.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 15.0/20.0/25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// summon_duration: 60.0
    Special<dota::Duration> SummonDuration() const noexcept { return Special<dota::Duration>{h_, &kSummonDurationData}; }
    /// warrior_health_tooltip: 800.0/1200.0/1600.0
    Special<float> WarriorHealthTooltip() const noexcept { return Special<float>{h_, &kWarriorHealthTooltipData}; }
    /// warrior_damage_tooltip: 25.0/45.0/65.0
    Special<float> WarriorDamageTooltip() const noexcept { return Special<float>{h_, &kWarriorDamageTooltipData}; }
    /// warrior_mana_feedback: 30.0/40.0/50.0
    Special<float> WarriorManaFeedback() const noexcept { return Special<float>{h_, &kWarriorManaFeedbackData}; }
    /// warrior_mana_break_tooltip: 30.0/40.0/50.0
    Special<float> WarriorManaBreakTooltip() const noexcept { return Special<float>{h_, &kWarriorManaBreakTooltipData}; }
    /// explosion: 600.0/700.0/800.0
    Special<float> Explosion() const noexcept { return Special<float>{h_, &kExplosionData}; }
    /// warrior_truesight: 400.0/800.0/1200.0
    Special<float> WarriorTruesight() const noexcept { return Special<float>{h_, &kWarriorTruesightData}; }
    /// archer_health_tooltip: 800.0/1200.0/1600.0
    Special<float> ArcherHealthTooltip() const noexcept { return Special<float>{h_, &kArcherHealthTooltipData}; }
    /// archer_damage_tooltip: 37.0/57.0/75.0
    Special<float> ArcherDamageTooltip() const noexcept { return Special<float>{h_, &kArcherDamageTooltipData}; }
    /// archer_mana_burn: 125.0/175.0/225.0
    Special<dota::Mana> ArcherManaBurn() const noexcept { return Special<dota::Mana>{h_, &kArcherManaBurnData}; }
    /// archer_aura_radius_tooltip: 1200.0
    Special<float> ArcherAuraRadiusTooltip() const noexcept { return Special<float>{h_, &kArcherAuraRadiusTooltipData}; }
    /// archer_move_speed: 5.0/7.0/9.0
    Special<float> ArcherMoveSpeed() const noexcept { return Special<float>{h_, &kArcherMoveSpeedData}; }
    // kData bonus_strength: 6.0f/12.0f/18.0f
    static constexpr float kBonusStrengthLevels[] = {6.0f, 12.0f, 18.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 15.0f/20.0f/25.0f
    static constexpr float kBonusIntellectLevels[] = {15.0f, 20.0f, 25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData summon_duration: 60.0f
    static constexpr float kSummonDurationLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSummonDurationData = \
             {0x078600BBu, 0x00000000u, { kSummonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_health_tooltip: 800.0f/1200.0f/1600.0f
    static constexpr float kWarriorHealthTooltipLevels[] = {800.0f, 1200.0f, 1600.0f};
    static constexpr ::dota::SpecialData kWarriorHealthTooltipData = \
             {0x88DCCF60u, 0x00000000u, { kWarriorHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_damage_tooltip: 25.0f/45.0f/65.0f
    static constexpr float kWarriorDamageTooltipLevels[] = {25.0f, 45.0f, 65.0f};
    static constexpr ::dota::SpecialData kWarriorDamageTooltipData = \
             {0x06B47BFBu, 0x00000000u, { kWarriorDamageTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_mana_feedback: 30.0f/40.0f/50.0f
    static constexpr float kWarriorManaFeedbackLevels[] = {30.0f, 40.0f, 50.0f};
    static constexpr ::dota::SpecialData kWarriorManaFeedbackData = \
             {0x8896C3DDu, 0x00000000u, { kWarriorManaFeedbackLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_mana_break_tooltip: 30.0f/40.0f/50.0f
    static constexpr float kWarriorManaBreakTooltipLevels[] = {30.0f, 40.0f, 50.0f};
    static constexpr ::dota::SpecialData kWarriorManaBreakTooltipData = \
             {0x458D7D9Du, 0x00000000u, { kWarriorManaBreakTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData explosion: 600.0f/700.0f/800.0f
    static constexpr float kExplosionLevels[] = {600.0f, 700.0f, 800.0f};
    static constexpr ::dota::SpecialData kExplosionData = \
             {0x02BB1FE0u, 0x00000000u, { kExplosionLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_truesight: 400.0f/800.0f/1200.0f
    static constexpr float kWarriorTruesightLevels[] = {400.0f, 800.0f, 1200.0f};
    static constexpr ::dota::SpecialData kWarriorTruesightData = \
             {0x8C436E7Bu, 0x00000000u, { kWarriorTruesightLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_health_tooltip: 800.0f/1200.0f/1600.0f
    static constexpr float kArcherHealthTooltipLevels[] = {800.0f, 1200.0f, 1600.0f};
    static constexpr ::dota::SpecialData kArcherHealthTooltipData = \
             {0x20023951u, 0x00000000u, { kArcherHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_damage_tooltip: 37.0f/57.0f/75.0f
    static constexpr float kArcherDamageTooltipLevels[] = {37.0f, 57.0f, 75.0f};
    static constexpr ::dota::SpecialData kArcherDamageTooltipData = \
             {0x002C69FAu, 0x00000000u, { kArcherDamageTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_mana_burn: 125.0f/175.0f/225.0f
    static constexpr float kArcherManaBurnLevels[] = {125.0f, 175.0f, 225.0f};
    static constexpr ::dota::SpecialData kArcherManaBurnData = \
             {0x7D43A668u, 0x00000000u, { kArcherManaBurnLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_aura_radius_tooltip: 1200.0f
    static constexpr float kArcherAuraRadiusTooltipLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kArcherAuraRadiusTooltipData = \
             {0x99C9EAC3u, 0x00000000u, { kArcherAuraRadiusTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_move_speed: 5.0f/7.0f/9.0f
    static constexpr float kArcherMoveSpeedLevels[] = {5.0f, 7.0f, 9.0f};
    static constexpr ::dota::SpecialData kArcherMoveSpeedData = \
             {0x7DF3602Eu, 0x00000000u, { kArcherMoveSpeedLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Necronomicon3 — `necronomicon3`.
    /// Target: CNoTargetItem
class Necronomicon3 : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Necronomicon3;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_strength: 6.0/12.0/18.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 15.0/20.0/25.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// summon_duration: 60.0
    Special<dota::Duration> SummonDuration() const noexcept { return Special<dota::Duration>{h_, &kSummonDurationData}; }
    /// warrior_health_tooltip: 800.0/1200.0/1600.0
    Special<float> WarriorHealthTooltip() const noexcept { return Special<float>{h_, &kWarriorHealthTooltipData}; }
    /// warrior_damage_tooltip: 25.0/45.0/65.0
    Special<float> WarriorDamageTooltip() const noexcept { return Special<float>{h_, &kWarriorDamageTooltipData}; }
    /// warrior_mana_feedback: 30.0/40.0/50.0
    Special<float> WarriorManaFeedback() const noexcept { return Special<float>{h_, &kWarriorManaFeedbackData}; }
    /// warrior_mana_break_tooltip: 30.0/40.0/50.0
    Special<float> WarriorManaBreakTooltip() const noexcept { return Special<float>{h_, &kWarriorManaBreakTooltipData}; }
    /// explosion: 600.0/700.0/800.0
    Special<float> Explosion() const noexcept { return Special<float>{h_, &kExplosionData}; }
    /// warrior_truesight: 400.0/800.0/1200.0
    Special<float> WarriorTruesight() const noexcept { return Special<float>{h_, &kWarriorTruesightData}; }
    /// archer_health_tooltip: 800.0/1200.0/1600.0
    Special<float> ArcherHealthTooltip() const noexcept { return Special<float>{h_, &kArcherHealthTooltipData}; }
    /// archer_damage_tooltip: 37.0/57.0/75.0
    Special<float> ArcherDamageTooltip() const noexcept { return Special<float>{h_, &kArcherDamageTooltipData}; }
    /// archer_mana_burn: 125.0/175.0/225.0
    Special<dota::Mana> ArcherManaBurn() const noexcept { return Special<dota::Mana>{h_, &kArcherManaBurnData}; }
    /// archer_aura_radius_tooltip: 1200.0
    Special<float> ArcherAuraRadiusTooltip() const noexcept { return Special<float>{h_, &kArcherAuraRadiusTooltipData}; }
    /// archer_move_speed: 5.0/7.0/9.0
    Special<float> ArcherMoveSpeed() const noexcept { return Special<float>{h_, &kArcherMoveSpeedData}; }
    // kData bonus_strength: 6.0f/12.0f/18.0f
    static constexpr float kBonusStrengthLevels[] = {6.0f, 12.0f, 18.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 15.0f/20.0f/25.0f
    static constexpr float kBonusIntellectLevels[] = {15.0f, 20.0f, 25.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData summon_duration: 60.0f
    static constexpr float kSummonDurationLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSummonDurationData = \
             {0x078600BBu, 0x00000000u, { kSummonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_health_tooltip: 800.0f/1200.0f/1600.0f
    static constexpr float kWarriorHealthTooltipLevels[] = {800.0f, 1200.0f, 1600.0f};
    static constexpr ::dota::SpecialData kWarriorHealthTooltipData = \
             {0x88DCCF60u, 0x00000000u, { kWarriorHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_damage_tooltip: 25.0f/45.0f/65.0f
    static constexpr float kWarriorDamageTooltipLevels[] = {25.0f, 45.0f, 65.0f};
    static constexpr ::dota::SpecialData kWarriorDamageTooltipData = \
             {0x06B47BFBu, 0x00000000u, { kWarriorDamageTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_mana_feedback: 30.0f/40.0f/50.0f
    static constexpr float kWarriorManaFeedbackLevels[] = {30.0f, 40.0f, 50.0f};
    static constexpr ::dota::SpecialData kWarriorManaFeedbackData = \
             {0x8896C3DDu, 0x00000000u, { kWarriorManaFeedbackLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_mana_break_tooltip: 30.0f/40.0f/50.0f
    static constexpr float kWarriorManaBreakTooltipLevels[] = {30.0f, 40.0f, 50.0f};
    static constexpr ::dota::SpecialData kWarriorManaBreakTooltipData = \
             {0x458D7D9Du, 0x00000000u, { kWarriorManaBreakTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData explosion: 600.0f/700.0f/800.0f
    static constexpr float kExplosionLevels[] = {600.0f, 700.0f, 800.0f};
    static constexpr ::dota::SpecialData kExplosionData = \
             {0x02BB1FE0u, 0x00000000u, { kExplosionLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData warrior_truesight: 400.0f/800.0f/1200.0f
    static constexpr float kWarriorTruesightLevels[] = {400.0f, 800.0f, 1200.0f};
    static constexpr ::dota::SpecialData kWarriorTruesightData = \
             {0x8C436E7Bu, 0x00000000u, { kWarriorTruesightLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_health_tooltip: 800.0f/1200.0f/1600.0f
    static constexpr float kArcherHealthTooltipLevels[] = {800.0f, 1200.0f, 1600.0f};
    static constexpr ::dota::SpecialData kArcherHealthTooltipData = \
             {0x20023951u, 0x00000000u, { kArcherHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_damage_tooltip: 37.0f/57.0f/75.0f
    static constexpr float kArcherDamageTooltipLevels[] = {37.0f, 57.0f, 75.0f};
    static constexpr ::dota::SpecialData kArcherDamageTooltipData = \
             {0x002C69FAu, 0x00000000u, { kArcherDamageTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_mana_burn: 125.0f/175.0f/225.0f
    static constexpr float kArcherManaBurnLevels[] = {125.0f, 175.0f, 225.0f};
    static constexpr ::dota::SpecialData kArcherManaBurnData = \
             {0x7D43A668u, 0x00000000u, { kArcherManaBurnLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_aura_radius_tooltip: 1200.0f
    static constexpr float kArcherAuraRadiusTooltipLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kArcherAuraRadiusTooltipData = \
             {0x99C9EAC3u, 0x00000000u, { kArcherAuraRadiusTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData archer_move_speed: 5.0f/7.0f/9.0f
    static constexpr float kArcherMoveSpeedLevels[] = {5.0f, 7.0f, 9.0f};
    static constexpr ::dota::SpecialData kArcherMoveSpeedData = \
             {0x7DF3602Eu, 0x00000000u, { kArcherMoveSpeedLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// NemesisCurse — `item_nemesis_curse`.
    /// Target: CPassiveItem
class NemesisCurse : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NemesisCurse;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// debuff_self: 6.0
    Special<float> DebuffSelf() const noexcept { return Special<float>{h_, &kDebuffSelfData}; }
    /// debuff_enemy: 12.0
    Special<float> DebuffEnemy() const noexcept { return Special<float>{h_, &kDebuffEnemyData}; }
    /// debuff_enemy_duration: 5.0
    Special<dota::Duration> DebuffEnemyDuration() const noexcept { return Special<dota::Duration>{h_, &kDebuffEnemyDurationData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData debuff_self: 6.0f
    static constexpr float kDebuffSelfLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDebuffSelfData = \
             {0xC1F5CF02u, 0x00000000u, { kDebuffSelfLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_enemy: 12.0f
    static constexpr float kDebuffEnemyLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kDebuffEnemyData = \
             {0x351D4E14u, 0x00000000u, { kDebuffEnemyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_enemy_duration: 5.0f
    static constexpr float kDebuffEnemyDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDebuffEnemyDurationData = \
             {0x63CBED01u, 0x00000000u, { kDebuffEnemyDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};


} // namespace dota::items
