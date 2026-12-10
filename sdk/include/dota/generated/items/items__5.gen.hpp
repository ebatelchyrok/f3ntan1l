#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// SolarCrest — `item_solar_crest`.
    /// Target: CTargetedUnitItem
class SolarCrest : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::SolarCrest;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_all_stats: 0.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// self_movement_speed: 25.0
    Special<float> SelfMovementSpeed() const noexcept { return Special<float>{h_, &kSelfMovementSpeedData}; }
    /// bonus_mana: 200.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_health: 200.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// target_movement_speed: 15.0
    Special<float> TargetMovementSpeed() const noexcept { return Special<float>{h_, &kTargetMovementSpeedData}; }
    /// target_attack_speed: 60.0
    Special<float> TargetAttackSpeed() const noexcept { return Special<float>{h_, &kTargetAttackSpeedData}; }
    /// target_armor: 5.0
    Special<float> TargetArmor() const noexcept { return Special<float>{h_, &kTargetArmorData}; }
    /// self_efficacy: 50.0
    Special<float> SelfEfficacy() const noexcept { return Special<float>{h_, &kSelfEfficacyData}; }
    /// duration: 7.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// absorb_amount: 350.0
    Special<float> AbsorbAmount() const noexcept { return Special<float>{h_, &kAbsorbAmountData}; }
    // kData bonus_all_stats: 0.0f
    static constexpr float kBonusAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData self_movement_speed: 25.0f
    static constexpr float kSelfMovementSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSelfMovementSpeedData = \
             {0x4CCB68E9u, 0x00000000u, { kSelfMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 200.0f
    static constexpr float kBonusManaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 200.0f
    static constexpr float kBonusHealthLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData target_movement_speed: 15.0f
    static constexpr float kTargetMovementSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kTargetMovementSpeedData = \
             {0x1EC38490u, 0x00000000u, { kTargetMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData target_attack_speed: 60.0f
    static constexpr float kTargetAttackSpeedLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kTargetAttackSpeedData = \
             {0xF56620C9u, 0x00000000u, { kTargetAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData target_armor: 5.0f
    static constexpr float kTargetArmorLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kTargetArmorData = \
             {0x19C7BEA4u, 0x00000000u, { kTargetArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData self_efficacy: 50.0f
    static constexpr float kSelfEfficacyLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kSelfEfficacyData = \
             {0x77A1BAF2u, 0x00000000u, { kSelfEfficacyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 7.0f
    static constexpr float kDurationLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData absorb_amount: 350.0f
    static constexpr float kAbsorbAmountLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kAbsorbAmountData = \
             {0xA7D226E9u, 0x00000000u, { kAbsorbAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SoulBooster — `item_soul_booster`.
    /// Target: CPassiveItem
class SoulBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SoulBooster;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 425.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 425.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    // kData bonus_health: 425.0f
    static constexpr float kBonusHealthLevels[] = {425.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 425.0f
    static constexpr float kBonusManaLevels[] = {425.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SparkOfCourage — `item_spark_of_courage`.
    /// Target: CPassiveItem
class SparkOfCourage : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SparkOfCourage;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage: 10.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// armor: 5.0
    Special<float> Armor() const noexcept { return Special<float>{h_, &kArmorData}; }
    /// health_pct: 50.0
    Special<dota::Percent> HealthPct() const noexcept { return Special<dota::Percent>{h_, &kHealthPctData}; }
    // kData damage: 10.0f
    static constexpr float kDamageLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor: 5.0f
    static constexpr float kArmorLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kArmorData = \
             {0xF84984D4u, 0x00000000u, { kArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_pct: 50.0f
    static constexpr float kHealthPctLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kHealthPctData = \
             {0xA9749B57u, 0x00000000u, { kHealthPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SpecialistsArray — `item_specialists_array`.
    /// Target: CPassiveItem
class SpecialistsArray : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SpecialistsArray;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// all_stats: 0.0
    Special<float> AllStats() const noexcept { return Special<float>{h_, &kAllStatsData}; }
    /// agility: 15.0
    Special<float> Agility() const noexcept { return Special<float>{h_, &kAgilityData}; }
    /// damage: 20.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// count: 2.0
    Special<float> Count() const noexcept { return Special<float>{h_, &kCountData}; }
    /// secondary_target_range_bonus: 150.0
    Special<dota::Distance> SecondaryTargetRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kSecondaryTargetRangeBonusData}; }
    /// secondary_target_angle: 120.0
    Special<float> SecondaryTargetAngle() const noexcept { return Special<float>{h_, &kSecondaryTargetAngleData}; }
    /// proc_chance: 30.0
    Special<float> ProcChance() const noexcept { return Special<float>{h_, &kProcChanceData}; }
    /// base_proc_dmg: 20.0
    Special<dota::Damage> BaseProcDmg() const noexcept { return Special<dota::Damage>{h_, &kBaseProcDmgData}; }
    /// proc_dmg_pct: 75.0
    Special<dota::Percent> ProcDmgPct() const noexcept { return Special<dota::Percent>{h_, &kProcDmgPctData}; }
    /// proc_dmg_pct_primary_tooltip: 100.0
    Special<float> ProcDmgPctPrimaryTooltip() const noexcept { return Special<float>{h_, &kProcDmgPctPrimaryTooltipData}; }
    // kData all_stats: 0.0f
    static constexpr float kAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAllStatsData = \
             {0x76060370u, 0x00000000u, { kAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData agility: 15.0f
    static constexpr float kAgilityLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kAgilityData = \
             {0xBB90B938u, 0x00000000u, { kAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 20.0f
    static constexpr float kDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData count: 2.0f
    static constexpr float kCountLevels[] = {2.0f};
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
    // kData base_proc_dmg: 20.0f
    static constexpr float kBaseProcDmgLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBaseProcDmgData = \
             {0x3035D8B6u, 0x00000000u, { kBaseProcDmgLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_dmg_pct: 75.0f
    static constexpr float kProcDmgPctLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kProcDmgPctData = \
             {0x3B06E256u, 0x00000000u, { kProcDmgPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData proc_dmg_pct_primary_tooltip: 100.0f
    static constexpr float kProcDmgPctPrimaryTooltipLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kProcDmgPctPrimaryTooltipData = \
             {0xA12DBD27u, 0x00000000u, { kProcDmgPctPrimaryTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SpellPrism — `item_spell_prism`.
    /// Target: CPassiveItem
class SpellPrism : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SpellPrism;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_cooldown: 12.0
    Special<dota::Duration> BonusCooldown() const noexcept { return Special<dota::Duration>{h_, &kBonusCooldownData}; }
    /// bonus_all_stats: 5.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// mana_regen: 2.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    // kData bonus_cooldown: 12.0f
    static constexpr float kBonusCooldownLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusCooldownData = \
             {0x9C003AACu, 0x00000000u, { kBonusCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 5.0f
    static constexpr float kBonusAllStatsLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 2.0f
    static constexpr float kManaRegenLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Sphere — `item_sphere`.
    /// Target: CTargetedUnitItem
class Sphere : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Sphere;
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

    /// SpiderLegs — `item_spider_legs`.
    /// Target: CNoTargetItem
class SpiderLegs : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::SpiderLegs;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// turn_rate: 50.0
    Special<float> TurnRate() const noexcept { return Special<float>{h_, &kTurnRateData}; }
    /// bonus_movement_speed_active: 25.0
    Special<float> BonusMovementSpeedActive() const noexcept { return Special<float>{h_, &kBonusMovementSpeedActiveData}; }
    /// duration: 12.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData turn_rate: 50.0f
    static constexpr float kTurnRateLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kTurnRateData = \
             {0xC4CB6145u, 0x00000000u, { kTurnRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed_active: 25.0f
    static constexpr float kBonusMovementSpeedActiveLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedActiveData = \
             {0x32B84B0Bu, 0x00000000u, { kBonusMovementSpeedActiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 12.0f
    static constexpr float kDurationLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SpiritVessel — `item_spirit_vessel`.
    /// Target: CTargetedUnitItem
class SpiritVessel : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::SpiritVessel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_mana_regen: 1.75
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_all_stats: 10.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// soul_radius: 1500.0
    Special<dota::Distance> SoulRadius() const noexcept { return Special<dota::Distance>{h_, &kSoulRadiusData}; }
    /// soul_initial_charge: 2.0
    Special<float> SoulInitialCharge() const noexcept { return Special<float>{h_, &kSoulInitialChargeData}; }
    /// soul_additional_charges: 1.0
    Special<float> SoulAdditionalCharges() const noexcept { return Special<float>{h_, &kSoulAdditionalChargesData}; }
    /// soul_heal_amount: 40.0
    Special<dota::Health> SoulHealAmount() const noexcept { return Special<dota::Health>{h_, &kSoulHealAmountData}; }
    /// soul_damage_amount: 25.0
    Special<dota::Damage> SoulDamageAmount() const noexcept { return Special<dota::Damage>{h_, &kSoulDamageAmountData}; }
    /// duration: 8.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// restoration_reduction_enemy: 70.0
    Special<float> RestorationReductionEnemy() const noexcept { return Special<float>{h_, &kRestorationReductionEnemyData}; }
    /// enemy_hp_drain: 4.0
    Special<float> EnemyHpDrain() const noexcept { return Special<float>{h_, &kEnemyHpDrainData}; }
    /// enemy_slow_pct: 0.0
    Special<dota::Percent> EnemySlowPct() const noexcept { return Special<dota::Percent>{h_, &kEnemySlowPctData}; }
    // kData bonus_mana_regen: 1.75f
    static constexpr float kBonusManaRegenLevels[] = {1.75f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 10.0f
    static constexpr float kBonusAllStatsLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_radius: 1500.0f
    static constexpr float kSoulRadiusLevels[] = {1500.0f};
    static constexpr ::dota::SpecialData kSoulRadiusData = \
             {0x265E1181u, 0x00000000u, { kSoulRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_initial_charge: 2.0f
    static constexpr float kSoulInitialChargeLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kSoulInitialChargeData = \
             {0xCE83F8DAu, 0x00000000u, { kSoulInitialChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_additional_charges: 1.0f
    static constexpr float kSoulAdditionalChargesLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kSoulAdditionalChargesData = \
             {0x119A6B5Cu, 0x00000000u, { kSoulAdditionalChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_heal_amount: 40.0f
    static constexpr float kSoulHealAmountLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kSoulHealAmountData = \
             {0xB09F1B16u, 0x00000000u, { kSoulHealAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_damage_amount: 25.0f
    static constexpr float kSoulDamageAmountLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSoulDamageAmountData = \
             {0xC8AD0403u, 0x00000000u, { kSoulDamageAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 8.0f
    static constexpr float kDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData restoration_reduction_enemy: 70.0f
    static constexpr float kRestorationReductionEnemyLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kRestorationReductionEnemyData = \
             {0xFB4225B6u, 0x00000000u, { kRestorationReductionEnemyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_hp_drain: 4.0f
    static constexpr float kEnemyHpDrainLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kEnemyHpDrainData = \
             {0x3B31FFADu, 0x00000000u, { kEnemyHpDrainLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_slow_pct: 0.0f
    static constexpr float kEnemySlowPctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kEnemySlowPctData = \
             {0x7689F181u, 0x00000000u, { kEnemySlowPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Splintmail — `item_splintmail`.
    /// Target: CPassiveItem
class Splintmail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Splintmail;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// SpyGadget — `item_spy_gadget`.
    /// Target: CPassiveItem
class SpyGadget : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SpyGadget;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// scan_cooldown_reduction: 50.0
    Special<dota::Duration> ScanCooldownReduction() const noexcept { return Special<dota::Duration>{h_, &kScanCooldownReductionData}; }
    /// attack_range: 75.0
    Special<dota::Distance> AttackRange() const noexcept { return Special<dota::Distance>{h_, &kAttackRangeData}; }
    /// cast_range: 100.0
    Special<dota::Distance> CastRange() const noexcept { return Special<dota::Distance>{h_, &kCastRangeData}; }
    /// aura_range: 1200.0
    Special<dota::Distance> AuraRange() const noexcept { return Special<dota::Distance>{h_, &kAuraRangeData}; }
    // kData scan_cooldown_reduction: 50.0f
    static constexpr float kScanCooldownReductionLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kScanCooldownReductionData = \
             {0x6F301152u, 0x00000000u, { kScanCooldownReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_range: 75.0f
    static constexpr float kAttackRangeLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kAttackRangeData = \
             {0x0B1B9033u, 0x00000000u, { kAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range: 100.0f
    static constexpr float kCastRangeLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kCastRangeData = \
             {0x5B11AA98u, 0x00000000u, { kCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_range: 1200.0f
    static constexpr float kAuraRangeLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRangeData = \
             {0xFDE865A8u, 0x00000000u, { kAuraRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// StaffOfWizardry — `item_staff_of_wizardry`.
    /// Target: CPassiveItem
class StaffOfWizardry : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::StaffOfWizardry;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// StarMace — `item_star_mace`.
    /// Target: CPassiveItem
class StarMace : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::StarMace;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// StonefeatherSatchel — `item_stonefeather_satchel`.
    /// Target: CNoTargetItem
class StonefeatherSatchel : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::StonefeatherSatchel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    int32_t Stat() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStat); } // m_iStat
    /// knockback_resistance: 30.0
    Special<float> KnockbackResistance() const noexcept { return Special<float>{h_, &kKnockbackResistanceData}; }
    /// feather_movespeed: 15.0
    Special<float> FeatherMovespeed() const noexcept { return Special<float>{h_, &kFeatherMovespeedData}; }
    /// rocks_armor: 5.0
    Special<float> RocksArmor() const noexcept { return Special<float>{h_, &kRocksArmorData}; }
    // kData knockback_resistance: 30.0f
    static constexpr float kKnockbackResistanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kKnockbackResistanceData = \
             {0x1B43D0E0u, 0x00000000u, { kKnockbackResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData feather_movespeed: 15.0f
    static constexpr float kFeatherMovespeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kFeatherMovespeedData = \
             {0x2DF00C6Fu, 0x00000000u, { kFeatherMovespeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData rocks_armor: 5.0f
    static constexpr float kRocksArmorLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kRocksArmorData = \
             {0xB1B33DADu, 0x00000000u, { kRocksArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Stormcrafter — `item_stormcrafter`.
    /// Target: CPassiveItem
class Stormcrafter : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Stormcrafter;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage: 90.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// range: 700.0
    Special<dota::Distance> Range() const noexcept { return Special<dota::Distance>{h_, &kRangeData}; }
    /// slow: 40.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// slow_duration: 0.4
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// bonus_mana_regen: 0.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// max_targets: 2.0
    Special<float> MaxTargets() const noexcept { return Special<float>{h_, &kMaxTargetsData}; }
    /// passive_movement_bonus: 0.0
    Special<float> PassiveMovementBonus() const noexcept { return Special<float>{h_, &kPassiveMovementBonusData}; }
    // kData damage: 90.0f
    static constexpr float kDamageLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData range: 700.0f
    static constexpr float kRangeLevels[] = {700.0f};
    static constexpr ::dota::SpecialData kRangeData = \
             {0xFADC0CD2u, 0x00000000u, { kRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 40.0f
    static constexpr float kSlowLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 0.4f
    static constexpr float kSlowDurationLevels[] = {0.4f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 0.0f
    static constexpr float kBonusManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_targets: 2.0f
    static constexpr float kMaxTargetsLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kMaxTargetsData = \
             {0x730560C0u, 0x00000000u, { kMaxTargetsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData passive_movement_bonus: 0.0f
    static constexpr float kPassiveMovementBonusLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kPassiveMovementBonusData = \
             {0xC0785E22u, 0x00000000u, { kPassiveMovementBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// StoutShield — `item_stout_shield`.
    /// Target: CPassiveItem
class StoutShield : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::StoutShield;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage_block_melee: 20.0
    Special<float> DamageBlockMelee() const noexcept { return Special<float>{h_, &kDamageBlockMeleeData}; }
    /// damage_block_ranged: 8.0
    Special<float> DamageBlockRanged() const noexcept { return Special<float>{h_, &kDamageBlockRangedData}; }
    /// block_chance: 50.0
    Special<float> BlockChance() const noexcept { return Special<float>{h_, &kBlockChanceData}; }
    // kData damage_block_melee: 20.0f
    static constexpr float kDamageBlockMeleeLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDamageBlockMeleeData = \
             {0x9FC455C1u, 0x00000000u, { kDamageBlockMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_block_ranged: 8.0f
    static constexpr float kDamageBlockRangedLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDamageBlockRangedData = \
             {0x55012E40u, 0x00000000u, { kDamageBlockRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_chance: 50.0f
    static constexpr float kBlockChanceLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBlockChanceData = \
             {0xD8EA3C17u, 0x00000000u, { kBlockChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SuperBlink — `item_super_blink`.
    /// Target: CTargetedPointItem
class SuperBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SuperBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// blink_range: 1200.0
    Special<dota::Distance> BlinkRange() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeData}; }
    /// blink_range_clamp: 960.0
    Special<dota::Distance> BlinkRangeClamp() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeClampData}; }
    // kData blink_range: 1200.0f
    static constexpr float kBlinkRangeLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kBlinkRangeData = \
             {0xDA0CDCEFu, 0x00000000u, { kBlinkRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_range_clamp: 960.0f
    static constexpr float kBlinkRangeClampLevels[] = {960.0f};
    static constexpr ::dota::SpecialData kBlinkRangeClampData = \
             {0x31551FDFu, 0x00000000u, { kBlinkRangeClampLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SwiftBlink — `item_swift_blink`.
    /// Target: CTargetedPointItem
class SwiftBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SwiftBlink;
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
    /// bonus_agility: 25.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_movement: 40.0
    Special<float> BonusMovement() const noexcept { return Special<float>{h_, &kBonusMovementData}; }
    /// bonus_agi_active: 35.0
    Special<float> BonusAgiActive() const noexcept { return Special<float>{h_, &kBonusAgiActiveData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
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
    // kData bonus_agility: 25.0f
    static constexpr float kBonusAgilityLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement: 40.0f
    static constexpr float kBonusMovementLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusMovementData = \
             {0x72904514u, 0x00000000u, { kBonusMovementLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agi_active: 35.0f
    static constexpr float kBonusAgiActiveLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAgiActiveData = \
             {0xE95D7553u, 0x00000000u, { kBonusAgiActiveLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TalismanOfEvasion — `item_talisman_of_evasion`.
    /// Target: CPassiveItem
class TalismanOfEvasion : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TalismanOfEvasion;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_evasion: 15.0
    Special<float> BonusEvasion() const noexcept { return Special<float>{h_, &kBonusEvasionData}; }
    // kData bonus_evasion: 15.0f
    static constexpr float kBonusEvasionLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusEvasionData = \
             {0xFF4F0DA4u, 0x00000000u, { kBonusEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Tango — `item_tango`.
    /// Target: CTargetedUnitItem
class Tango : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Tango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// buff_duration: 16.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    /// health_regen: 7.0
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// tooltip_charges: 3.0
    Special<float> TooltipCharges() const noexcept { return Special<float>{h_, &kTooltipChargesData}; }
    // kData buff_duration: 16.0f
    static constexpr float kShieldDurationLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_regen: 7.0f
    static constexpr float kHealthRegenLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_charges: 3.0f
    static constexpr float kTooltipChargesLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kTooltipChargesData = \
             {0xC9BFC37Eu, 0x00000000u, { kTooltipChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TangoSingle — `item_tango_single`.
    /// Target: CTargetedUnitItem
class TangoSingle : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::TangoSingle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    float CreationTime() const noexcept { return ReadField<float>(schema::FieldId::m_flCreationTime); } // m_flCreationTime
    /// health_regen: 3.5
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// buff_duration: 16.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    /// duration_to_use: 40.0
    Special<dota::Duration> DurationToUse() const noexcept { return Special<dota::Duration>{h_, &kDurationToUseData}; }
    // kData health_regen: 3.5f
    static constexpr float kHealthRegenLevels[] = {3.5f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 16.0f
    static constexpr float kShieldDurationLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration_to_use: 40.0f
    static constexpr float kDurationToUseLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kDurationToUseData = \
             {0xDB359057u, 0x00000000u, { kDurationToUseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TheLeveller — `item_the_leveller`.
    /// Target: CPassiveItem
class TheLeveller : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TheLeveller;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 0.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// demolish: 35.0
    Special<float> Demolish() const noexcept { return Special<float>{h_, &kDemolishData}; }
    // kData bonus_attack_speed: 0.0f
    static constexpr float kBonusAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData demolish: 35.0f
    static constexpr float kDemolishLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kDemolishData = \
             {0x8CCCAADEu, 0x00000000u, { kDemolishLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ThirdEye — `item_third_eye`.
    /// Target: CPassiveItem
class ThirdEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ThirdEye;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// truesight_radius: 500.0
    Special<dota::Distance> TruesightRadius() const noexcept { return Special<dota::Distance>{h_, &kTruesightRadiusData}; }
    /// bonus_vision: 300.0
    Special<float> BonusVision() const noexcept { return Special<float>{h_, &kBonusVisionData}; }
    /// bonus_all_stats: 7.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    // kData truesight_radius: 500.0f
    static constexpr float kTruesightRadiusLevels[] = {500.0f};
    static constexpr ::dota::SpecialData kTruesightRadiusData = \
             {0x72867DC1u, 0x00000000u, { kTruesightRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_vision: 300.0f
    static constexpr float kBonusVisionLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kBonusVisionData = \
             {0xF936904Du, 0x00000000u, { kBonusVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 7.0f
    static constexpr float kBonusAllStatsLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TiaraOfSelemene — `item_tiara_of_selemene`.
    /// Target: CPassiveItem
class TiaraOfSelemene : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TiaraOfSelemene;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana_regen: 5.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_mana_regen: 5.0f
    static constexpr float kBonusManaRegenLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Tier1Token — `item_tier1_token`.
    /// Target: CNoTargetItem
class Tier1Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier1Token;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// Tier2Token — `item_tier2_token`.
    /// Target: CNoTargetItem
class Tier2Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier2Token;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// Tier3Token — `item_tier3_token`.
    /// Target: CNoTargetItem
class Tier3Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier3Token;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// Tier4Token — `item_tier4_token`.
    /// Target: CNoTargetItem
class Tier4Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier4Token;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// Tier5Token — `item_tier5_token`.
    /// Target: CNoTargetItem
class Tier5Token : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Tier5Token;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// TimelessRelic — `item_timeless_relic`.
    /// Target: CPassiveItem
class TimelessRelic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TimelessRelic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// debuff_amp: 10.0/15.0
    Special<float> DebuffAmp() const noexcept { return Special<float>{h_, &kDebuffAmpData}; }
    /// spell_amp: 10.0/20.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    // kData debuff_amp: 10.0f/15.0f
    static constexpr float kDebuffAmpLevels[] = {10.0f, 15.0f};
    static constexpr ::dota::SpecialData kDebuffAmpData = \
             {0x26923BB6u, 0x00000000u, { kDebuffAmpLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 10.0f/20.0f
    static constexpr float kSpellAmpLevels[] = {10.0f, 20.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TitanSliver — `item_titan_sliver`.
    /// Target: CPassiveItem
class TitanSliver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TitanSliver;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// base_attack_damage: 15.0/25.0
    Special<dota::Damage> BaseAttackDamage() const noexcept { return Special<dota::Damage>{h_, &kBaseAttackDamageData}; }
    /// status_resistance: 10.0/15.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    // kData base_attack_damage: 15.0f/25.0f
    static constexpr float kBaseAttackDamageLevels[] = {15.0f, 25.0f};
    static constexpr ::dota::SpecialData kBaseAttackDamageData = \
             {0x19D0A123u, 0x00000000u, { kBaseAttackDamageLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 10.0f/15.0f
    static constexpr float kStatusResistanceLevels[] = {10.0f, 15.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TomeOfAghanim — `item_tome_of_aghanim`.
    /// Target: CTargetedUnitItem
class TomeOfAghanim : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::TomeOfAghanim;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// duration_minutes: 3.0
    Special<dota::Duration> DurationMinutes() const noexcept { return Special<dota::Duration>{h_, &kDurationMinutesData}; }
    // kData duration_minutes: 3.0f
    static constexpr float kDurationMinutesLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationMinutesData = \
             {0x99D93D03u, 0x00000000u, { kDurationMinutesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TomeOfKnowledge — `item_tome_of_knowledge`.
    /// Target: CNoTargetItem
class TomeOfKnowledge : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::TomeOfKnowledge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// xp_bonus: 750.0
    Special<float> XpBonus() const noexcept { return Special<float>{h_, &kXpBonusData}; }
    /// xp_per_use: 150.0
    Special<float> XpPerUse() const noexcept { return Special<float>{h_, &kXpPerUseData}; }
    // kData xp_bonus: 750.0f
    static constexpr float kXpBonusLevels[] = {750.0f};
    static constexpr ::dota::SpecialData kXpBonusData = \
             {0x2C1C4D11u, 0x00000000u, { kXpBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData xp_per_use: 150.0f
    static constexpr float kXpPerUseLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kXpPerUseData = \
             {0x1093A851u, 0x00000000u, { kXpPerUseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TomeOfOmniscience — `item_tome_of_omniscience`.
    /// Target: CPassiveItem
class TomeOfOmniscience : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TomeOfOmniscience;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Tpscroll — `item_tpscroll`.
    /// Target: CTargetedPointItem
class Tpscroll : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Tpscroll;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// minimum_distance: 70.0
    Special<dota::Distance> MinimumDistance() const noexcept { return Special<dota::Distance>{h_, &kMinimumDistanceData}; }
    /// maximum_distance: 800.0
    Special<dota::Distance> MaximumDistance() const noexcept { return Special<dota::Distance>{h_, &kMaximumDistanceData}; }
    /// vision_radius: 200.0
    Special<dota::Distance> VisionRadius() const noexcept { return Special<dota::Distance>{h_, &kVisionRadiusData}; }
    /// tooltip_channel_time: 3.0
    Special<dota::Duration> TooltipChannelTime() const noexcept { return Special<dota::Duration>{h_, &kTooltipChannelTimeData}; }
    // kData minimum_distance: 70.0f
    static constexpr float kMinimumDistanceLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kMinimumDistanceData = \
             {0xEBDAE693u, 0x00000000u, { kMinimumDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maximum_distance: 800.0f
    static constexpr float kMaximumDistanceLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kMaximumDistanceData = \
             {0x5251FC21u, 0x00000000u, { kMaximumDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_radius: 200.0f
    static constexpr float kVisionRadiusLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kVisionRadiusData = \
             {0xFB1F2C30u, 0x00000000u, { kVisionRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_channel_time: 3.0f
    static constexpr float kTooltipChannelTimeLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kTooltipChannelTimeData = \
             {0x16146FC0u, 0x00000000u, { kTooltipChannelTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TranquilBoots — `item_tranquil_boots`.
    /// Target: CPassiveItem
class TranquilBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TranquilBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_movement_speed: 65.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// bonus_health_regen: 14.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// heal_duration: 20.0
    Special<dota::Duration> HealDuration() const noexcept { return Special<dota::Duration>{h_, &kHealDurationData}; }
    /// heal_interval: 0.334
    Special<dota::Duration> HealInterval() const noexcept { return Special<dota::Duration>{h_, &kHealIntervalData}; }
    /// break_time: 13.0
    Special<float> BreakTime() const noexcept { return Special<float>{h_, &kBreakTimeData}; }
    /// break_count: 1.0
    Special<float> BreakCount() const noexcept { return Special<float>{h_, &kBreakCountData}; }
    /// break_threshold: 20.0
    Special<float> BreakThreshold() const noexcept { return Special<float>{h_, &kBreakThresholdData}; }
    /// broken_movement_speed: 40.0
    Special<float> BrokenMovementSpeed() const noexcept { return Special<float>{h_, &kBrokenMovementSpeedData}; }
    /// broken_health_regen: 2.0
    Special<float> BrokenHealthRegen() const noexcept { return Special<float>{h_, &kBrokenHealthRegenData}; }
    // kData bonus_movement_speed: 65.0f
    static constexpr float kBonusMovementSpeedLevels[] = {65.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 14.0f
    static constexpr float kBonusHealthRegenLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_duration: 20.0f
    static constexpr float kHealDurationLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kHealDurationData = \
             {0x2800C0A4u, 0x00000000u, { kHealDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_interval: 0.334f
    static constexpr float kHealIntervalLevels[] = {0.334f};
    static constexpr ::dota::SpecialData kHealIntervalData = \
             {0xA75C3D9Du, 0x00000000u, { kHealIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData break_time: 13.0f
    static constexpr float kBreakTimeLevels[] = {13.0f};
    static constexpr ::dota::SpecialData kBreakTimeData = \
             {0xC0983E84u, 0x00000000u, { kBreakTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData break_count: 1.0f
    static constexpr float kBreakCountLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBreakCountData = \
             {0x1C3F3014u, 0x00000000u, { kBreakCountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData break_threshold: 20.0f
    static constexpr float kBreakThresholdLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBreakThresholdData = \
             {0x07C0E518u, 0x00000000u, { kBreakThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData broken_movement_speed: 40.0f
    static constexpr float kBrokenMovementSpeedLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBrokenMovementSpeedData = \
             {0x0463B018u, 0x00000000u, { kBrokenMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData broken_health_regen: 2.0f
    static constexpr float kBrokenHealthRegenLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBrokenHealthRegenData = \
             {0x3BDC57F1u, 0x00000000u, { kBrokenHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TravelBoots — `item_travel_boots`.
    /// Target: CPassiveItem
class TravelBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TravelBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_movement_speed: 90.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// maximum_distance: 800.0
    Special<dota::Distance> MaximumDistance() const noexcept { return Special<dota::Distance>{h_, &kMaximumDistanceData}; }
    /// vision_radius: 200.0
    Special<dota::Distance> VisionRadius() const noexcept { return Special<dota::Distance>{h_, &kVisionRadiusData}; }
    /// tp_cooldown: 40.0
    Special<dota::Duration> TpCooldown() const noexcept { return Special<dota::Duration>{h_, &kTpCooldownData}; }
    // kData bonus_movement_speed: 90.0f
    static constexpr float kBonusMovementSpeedLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maximum_distance: 800.0f
    static constexpr float kMaximumDistanceLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kMaximumDistanceData = \
             {0x5251FC21u, 0x00000000u, { kMaximumDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_radius: 200.0f
    static constexpr float kVisionRadiusLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kVisionRadiusData = \
             {0xFB1F2C30u, 0x00000000u, { kVisionRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tp_cooldown: 40.0f
    static constexpr float kTpCooldownLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kTpCooldownData = \
             {0x1C86C363u, 0x00000000u, { kTpCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TravelBoots2 — `travel_boots2`.
    /// Target: CPassiveItem
class TravelBoots2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TravelBoots2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_movement_speed: 110.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// maximum_distance: 800.0
    Special<dota::Distance> MaximumDistance() const noexcept { return Special<dota::Distance>{h_, &kMaximumDistanceData}; }
    /// vision_radius: 200.0
    Special<dota::Distance> VisionRadius() const noexcept { return Special<dota::Distance>{h_, &kVisionRadiusData}; }
    /// tp_cooldown: 40.0
    Special<dota::Duration> TpCooldown() const noexcept { return Special<dota::Duration>{h_, &kTpCooldownData}; }
    /// tp_channel_time: 2.0
    Special<dota::Duration> TpChannelTime() const noexcept { return Special<dota::Duration>{h_, &kTpChannelTimeData}; }
    // kData bonus_movement_speed: 110.0f
    static constexpr float kBonusMovementSpeedLevels[] = {110.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maximum_distance: 800.0f
    static constexpr float kMaximumDistanceLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kMaximumDistanceData = \
             {0x5251FC21u, 0x00000000u, { kMaximumDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_radius: 200.0f
    static constexpr float kVisionRadiusLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kVisionRadiusData = \
             {0xFB1F2C30u, 0x00000000u, { kVisionRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tp_cooldown: 40.0f
    static constexpr float kTpCooldownLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kTpCooldownData = \
             {0x1C86C363u, 0x00000000u, { kTpCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tp_channel_time: 2.0f
    static constexpr float kTpChannelTimeLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kTpChannelTimeData = \
             {0xE36DEAA7u, 0x00000000u, { kTpChannelTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TricksterCloak — `item_trickster_cloak`.
    /// Target: CNoTargetItem
class TricksterCloak : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::TricksterCloak;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// evasion: 0.0
    Special<float> Evasion() const noexcept { return Special<float>{h_, &kEvasionData}; }
    /// magic_resistance: 0.0
    Special<float> MagicResistance() const noexcept { return Special<float>{h_, &kMagicResistanceData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData evasion: 0.0f
    static constexpr float kEvasionLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kEvasionData = \
             {0x51009780u, 0x00000000u, { kEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance: 0.0f
    static constexpr float kMagicResistanceLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMagicResistanceData = \
             {0x8ECB9A34u, 0x00000000u, { kMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Trident — `item_trident`.
    /// Target: CPassiveItem
class Trident : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Trident;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 30.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 30.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 30.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// status_resistance: 30.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    /// bonus_attack_speed: 30.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// movement_speed_percent_bonus: 10.0
    Special<float> MovementSpeedPercentBonus() const noexcept { return Special<float>{h_, &kMovementSpeedPercentBonusData}; }
    /// hp_regen_amp: 30.0
    Special<float> HpRegenAmp() const noexcept { return Special<float>{h_, &kHpRegenAmpData}; }
    /// mana_regen_multiplier: 30.0
    Special<float> ManaRegenMultiplier() const noexcept { return Special<float>{h_, &kManaRegenMultiplierData}; }
    /// spell_amp: 30.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// magic_damage_attack: 30.0
    Special<dota::Damage> MagicDamageAttack() const noexcept { return Special<dota::Damage>{h_, &kMagicDamageAttackData}; }
    // kData bonus_strength: 30.0f
    static constexpr float kBonusStrengthLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 30.0f
    static constexpr float kBonusAgilityLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 30.0f
    static constexpr float kBonusIntellectLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 30.0f
    static constexpr float kStatusResistanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 30.0f
    static constexpr float kBonusAttackSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_percent_bonus: 10.0f
    static constexpr float kMovementSpeedPercentBonusLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPercentBonusData = \
             {0x51AF41CAu, 0x00000000u, { kMovementSpeedPercentBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen_amp: 30.0f
    static constexpr float kHpRegenAmpLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kHpRegenAmpData = \
             {0x997AD6BEu, 0x00000000u, { kHpRegenAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_multiplier: 30.0f
    static constexpr float kManaRegenMultiplierLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kManaRegenMultiplierData = \
             {0xD6895E72u, 0x00000000u, { kManaRegenMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 30.0f
    static constexpr float kSpellAmpLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_damage_attack: 30.0f
    static constexpr float kMagicDamageAttackLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kMagicDamageAttackData = \
             {0x404FECF9u, 0x00000000u, { kMagicDamageAttackLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TrustyShovel — `item_trusty_shovel`.
    /// Target: CTargetedPointItem
class TrustyShovel : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::TrustyShovel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    WorldPos ChannelPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vChannelPos); } // m_vChannelPos
    bool IsUnderwater() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsUnderwater); } // m_bIsUnderwater
    int32_t PhaseStartFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPhaseStartFXIndex); } // m_nPhaseStartFXIndex
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// chance_bounty_rune: 16.0
    Special<float> ChanceBountyRune() const noexcept { return Special<float>{h_, &kChanceBountyRuneData}; }
    /// chance_other_item: 28.0
    Special<float> ChanceOtherItem() const noexcept { return Special<float>{h_, &kChanceOtherItemData}; }
    /// kobold_duration: 60.0
    Special<dota::Duration> KoboldDuration() const noexcept { return Special<dota::Duration>{h_, &kKoboldDurationData}; }
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chance_bounty_rune: 16.0f
    static constexpr float kChanceBountyRuneLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kChanceBountyRuneData = \
             {0xE43648B2u, 0x00000000u, { kChanceBountyRuneLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData chance_other_item: 28.0f
    static constexpr float kChanceOtherItemLevels[] = {28.0f};
    static constexpr ::dota::SpecialData kChanceOtherItemData = \
             {0x8EF700D6u, 0x00000000u, { kChanceOtherItemLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData kobold_duration: 60.0f
    static constexpr float kKoboldDurationLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kKoboldDurationData = \
             {0xFEE9CD5Du, 0x00000000u, { kKoboldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// TurtleShell — `item_turtle_shell`.
    /// Target: CPassiveItem
class TurtleShell : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::TurtleShell;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// UltimateOrb — `item_ultimate_orb`.
    /// Target: CPassiveItem
class UltimateOrb : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UltimateOrb;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 15.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    // kData bonus_all_stats: 15.0f
    static constexpr float kBonusAllStatsLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// UltimateScepter — `item_ultimate_scepter`.
    /// Target: CPassiveItem
class UltimateScepter : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UltimateScepter;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 10.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 175.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 175.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    // kData bonus_all_stats: 10.0f
    static constexpr float kBonusAllStatsLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 175.0f
    static constexpr float kBonusHealthLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 175.0f
    static constexpr float kBonusManaLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// UltimateScepter2 — `ultimate_scepter2`.
    /// Target: CPassiveItem
class UltimateScepter2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UltimateScepter2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    bool IsFromAlchemistScepter() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsFromAlchemistScepter); } // m_bIsFromAlchemistScepter
};

    /// UltimateScepterRoshan — `item_ultimate_scepter_roshan`.
    /// Target: CNoTargetItem
class UltimateScepterRoshan : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::UltimateScepterRoshan;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// UnrelentingEye — `item_unrelenting_eye`.
    /// Target: CPassiveItem
class UnrelentingEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UnrelentingEye;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// max_slow_res: 60.0
    Special<float> MaxSlowRes() const noexcept { return Special<float>{h_, &kMaxSlowResData}; }
    /// hero_reduction: 12.0
    Special<float> HeroReduction() const noexcept { return Special<float>{h_, &kHeroReductionData}; }
    /// status_res_pct_increase_per_hero: 0.0
    Special<float> StatusResPctIncreasePerHero() const noexcept { return Special<float>{h_, &kStatusResPctIncreasePerHeroData}; }
    // kData max_slow_res: 60.0f
    static constexpr float kMaxSlowResLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kMaxSlowResData = \
             {0x2A6FE252u, 0x00000000u, { kMaxSlowResLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hero_reduction: 12.0f
    static constexpr float kHeroReductionLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kHeroReductionData = \
             {0xA41603AFu, 0x00000000u, { kHeroReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_res_pct_increase_per_hero: 0.0f
    static constexpr float kStatusResPctIncreasePerHeroLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kStatusResPctIncreasePerHeroData = \
             {0x313B9F14u, 0x00000000u, { kStatusResPctIncreasePerHeroLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// UnstableWand — `item_unstable_wand`.
    /// Target: CNoTargetItem
class UnstableWand : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::UnstableWand;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// all_stats: 0.0
    Special<float> AllStats() const noexcept { return Special<float>{h_, &kAllStatsData}; }
    /// active_movespeed_pct: 20.0
    Special<dota::Percent> ActiveMovespeedPct() const noexcept { return Special<dota::Percent>{h_, &kActiveMovespeedPctData}; }
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData all_stats: 0.0f
    static constexpr float kAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAllStatsData = \
             {0x76060370u, 0x00000000u, { kAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_movespeed_pct: 20.0f
    static constexpr float kActiveMovespeedPctLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kActiveMovespeedPctData = \
             {0x020CED40u, 0x00000000u, { kActiveMovespeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// UnwaveringCondition — `item_unwavering_condition`.
    /// Target: CPassiveItem
class UnwaveringCondition : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::UnwaveringCondition;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// max_health: 1800.0
    Special<float> MaxHealth() const noexcept { return Special<float>{h_, &kMaxHealthData}; }
    /// magic_resist: 95.0
    Special<float> MagicResist() const noexcept { return Special<float>{h_, &kMagicResistData}; }
    // kData max_health: 1800.0f
    static constexpr float kMaxHealthLevels[] = {1800.0f};
    static constexpr ::dota::SpecialData kMaxHealthData = \
             {0x18486F38u, 0x00000000u, { kMaxHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resist: 95.0f
    static constexpr float kMagicResistLevels[] = {95.0f};
    static constexpr ::dota::SpecialData kMagicResistData = \
             {0x7D84C53Bu, 0x00000000u, { kMagicResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// UrnOfShadows — `item_urn_of_shadows`.
    /// Target: CTargetedUnitItem
class UrnOfShadows : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::UrnOfShadows;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// soul_heal_amount: 30.0
    Special<dota::Health> SoulHealAmount() const noexcept { return Special<dota::Health>{h_, &kSoulHealAmountData}; }
    /// duration: 8.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// mana_regen: 1.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// bonus_all_stats: 2.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// soul_radius: 1500.0
    Special<dota::Distance> SoulRadius() const noexcept { return Special<dota::Distance>{h_, &kSoulRadiusData}; }
    /// soul_initial_charge: 2.0
    Special<float> SoulInitialCharge() const noexcept { return Special<float>{h_, &kSoulInitialChargeData}; }
    /// soul_additional_charges: 1.0
    Special<float> SoulAdditionalCharges() const noexcept { return Special<float>{h_, &kSoulAdditionalChargesData}; }
    /// soul_damage_amount: 25.0
    Special<dota::Damage> SoulDamageAmount() const noexcept { return Special<dota::Damage>{h_, &kSoulDamageAmountData}; }
    // kData soul_heal_amount: 30.0f
    static constexpr float kSoulHealAmountLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kSoulHealAmountData = \
             {0xB09F1B16u, 0x00000000u, { kSoulHealAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 8.0f
    static constexpr float kDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 1.0f
    static constexpr float kManaRegenLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 2.0f
    static constexpr float kBonusAllStatsLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_radius: 1500.0f
    static constexpr float kSoulRadiusLevels[] = {1500.0f};
    static constexpr ::dota::SpecialData kSoulRadiusData = \
             {0x265E1181u, 0x00000000u, { kSoulRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_initial_charge: 2.0f
    static constexpr float kSoulInitialChargeLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kSoulInitialChargeData = \
             {0xCE83F8DAu, 0x00000000u, { kSoulInitialChargeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_additional_charges: 1.0f
    static constexpr float kSoulAdditionalChargesLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kSoulAdditionalChargesData = \
             {0x119A6B5Cu, 0x00000000u, { kSoulAdditionalChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData soul_damage_amount: 25.0f
    static constexpr float kSoulDamageAmountLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSoulDamageAmountData = \
             {0xC8AD0403u, 0x00000000u, { kSoulDamageAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Vambrace — `item_vambrace`.
    /// Target: CNoTargetItem
class Vambrace : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Vambrace;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    int32_t Stat() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStat); } // m_iStat
    /// bonus_primary_stat: 10.0
    Special<float> BonusPrimaryStat() const noexcept { return Special<float>{h_, &kBonusPrimaryStatData}; }
    /// bonus_secondary_stat: 4.0
    Special<float> BonusSecondaryStat() const noexcept { return Special<float>{h_, &kBonusSecondaryStatData}; }
    /// bonus_spell_amp: 8.0
    Special<float> BonusSpellAmp() const noexcept { return Special<float>{h_, &kBonusSpellAmpData}; }
    /// bonus_magic_resistance: 10.0
    Special<float> BonusMagicResistance() const noexcept { return Special<float>{h_, &kBonusMagicResistanceData}; }
    /// bonus_attack_speed: 15.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData bonus_primary_stat: 10.0f
    static constexpr float kBonusPrimaryStatLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusPrimaryStatData = \
             {0xD4F8F384u, 0x00000000u, { kBonusPrimaryStatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_secondary_stat: 4.0f
    static constexpr float kBonusSecondaryStatLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusSecondaryStatData = \
             {0xE8696984u, 0x00000000u, { kBonusSecondaryStatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_amp: 8.0f
    static constexpr float kBonusSpellAmpLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusSpellAmpData = \
             {0x7C9E6470u, 0x00000000u, { kBonusSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_magic_resistance: 10.0f
    static constexpr float kBonusMagicResistanceLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusMagicResistanceData = \
             {0xBBCE09F8u, 0x00000000u, { kBonusMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 15.0f
    static constexpr float kBonusAttackSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VampireFangs — `item_vampire_fangs`.
    /// Target: CPassiveItem
class VampireFangs : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VampireFangs;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_lifesteal: 12.0/16.0/20.0
    Special<float> AttackLifesteal() const noexcept { return Special<float>{h_, &kAttackLifestealData}; }
    /// spell_lifesteal: 8.0/12.0/16.0
    Special<float> SpellLifesteal() const noexcept { return Special<float>{h_, &kSpellLifestealData}; }
    /// attack_damage: 0.0
    Special<dota::Damage> AttackDamage() const noexcept { return Special<dota::Damage>{h_, &kAttackDamageData}; }
    /// vision_loss: 0.0
    Special<float> VisionLoss() const noexcept { return Special<float>{h_, &kVisionLossData}; }
    // kData attack_lifesteal: 12.0f/16.0f/20.0f
    static constexpr float kAttackLifestealLevels[] = {12.0f, 16.0f, 20.0f};
    static constexpr ::dota::SpecialData kAttackLifestealData = \
             {0x196D6A0Fu, 0x00000000u, { kAttackLifestealLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_lifesteal: 8.0f/12.0f/16.0f
    static constexpr float kSpellLifestealLevels[] = {8.0f, 12.0f, 16.0f};
    static constexpr ::dota::SpecialData kSpellLifestealData = \
             {0xADFEBF43u, 0x00000000u, { kSpellLifestealLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_damage: 0.0f
    static constexpr float kAttackDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAttackDamageData = \
             {0x55FFD763u, 0x00000000u, { kAttackDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_loss: 0.0f
    static constexpr float kVisionLossLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kVisionLossData = \
             {0xDAD25C95u, 0x00000000u, { kVisionLossLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Vanguard — `item_vanguard`.
    /// Target: CPassiveItem
class Vanguard : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Vanguard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_health_regen: 4.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// block_damage_melee: 50.0
    Special<float> BlockDamageMelee() const noexcept { return Special<float>{h_, &kBlockDamageMeleeData}; }
    /// block_damage_ranged: 25.0
    Special<float> BlockDamageRanged() const noexcept { return Special<float>{h_, &kBlockDamageRangedData}; }
    /// block_chance: 60.0
    Special<float> BlockChance() const noexcept { return Special<float>{h_, &kBlockChanceData}; }
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 4.5f
    static constexpr float kBonusHealthRegenLevels[] = {4.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_damage_melee: 50.0f
    static constexpr float kBlockDamageMeleeLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBlockDamageMeleeData = \
             {0x06A0323Du, 0x00000000u, { kBlockDamageMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_damage_ranged: 25.0f
    static constexpr float kBlockDamageRangedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBlockDamageRangedData = \
             {0x9405829Cu, 0x00000000u, { kBlockDamageRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_chance: 60.0f
    static constexpr float kBlockChanceLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBlockChanceData = \
             {0xD8EA3C17u, 0x00000000u, { kBlockChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VeilOfDiscord — `item_veil_of_discord`.
    /// Target: CNoTargetItem
class VeilOfDiscord : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::VeilOfDiscord;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// debuff_radius: 900.0
    Special<dota::Distance> DebuffRadius() const noexcept { return Special<dota::Distance>{h_, &kDebuffRadiusData}; }
    /// bonus_health: 175.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// spell_lifesteal: 18.0
    Special<float> SpellLifesteal() const noexcept { return Special<float>{h_, &kSpellLifestealData}; }
    /// spell_amp: 8.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// resist_debuff_duration: 16.0
    Special<dota::Duration> ResistDebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kResistDebuffDurationData}; }
    // kData debuff_radius: 900.0f
    static constexpr float kDebuffRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kDebuffRadiusData = \
             {0x634AE8CEu, 0x00000000u, { kDebuffRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 175.0f
    static constexpr float kBonusHealthLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_lifesteal: 18.0f
    static constexpr float kSpellLifestealLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kSpellLifestealData = \
             {0xADFEBF43u, 0x00000000u, { kSpellLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 8.0f
    static constexpr float kSpellAmpLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData resist_debuff_duration: 16.0f
    static constexpr float kResistDebuffDurationLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kResistDebuffDurationData = \
             {0x737FB277u, 0x00000000u, { kResistDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VengeancesShadow — `item_vengeances_shadow`.
    /// Target: CPassiveItem
class VengeancesShadow : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VengeancesShadow;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// VenomGland — `item_venom_gland`.
    /// Target: CPassiveItem
class VenomGland : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VenomGland;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VindicatorsAxe — `item_vindicators_axe`.
    /// Target: CPassiveItem
class VindicatorsAxe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VindicatorsAxe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 0.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_damage: 30.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_slow_resist: 0.0
    Special<float> BonusSlowResist() const noexcept { return Special<float>{h_, &kBonusSlowResistData}; }
    // kData bonus_attack_speed: 0.0f
    static constexpr float kBonusAttackSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 30.0f
    static constexpr float kBonusDamageLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_slow_resist: 0.0f
    static constexpr float kBonusSlowResistLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusSlowResistData = \
             {0x6DC492DBu, 0x00000000u, { kBonusSlowResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VitalityBooster — `item_vitality_booster`.
    /// Target: CPassiveItem
class VitalityBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VitalityBooster;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Vladmir — `item_vladmir`.
    /// Target: CPassiveItem
class Vladmir : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Vladmir;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// armor: 2.0
    Special<float> Armor() const noexcept { return Special<float>{h_, &kArmorData}; }
    /// mana_regen: 0.75
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// armor_aura: 1.0
    Special<float> ArmorAura() const noexcept { return Special<float>{h_, &kArmorAuraData}; }
    /// mana_regen_aura: 1.0
    Special<float> ManaRegenAura() const noexcept { return Special<float>{h_, &kManaRegenAuraData}; }
    /// lifesteal_aura: 20.0
    Special<float> LifestealAura() const noexcept { return Special<float>{h_, &kLifestealAuraData}; }
    /// damage_aura: 18.0
    Special<dota::Damage> DamageAura() const noexcept { return Special<dota::Damage>{h_, &kDamageAuraData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// lifesteal_creeps_tooltip: 12.0
    Special<float> LifestealCreepsTooltip() const noexcept { return Special<float>{h_, &kLifestealCreepsTooltipData}; }
    // kData armor: 2.0f
    static constexpr float kArmorLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kArmorData = \
             {0xF84984D4u, 0x00000000u, { kArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 0.75f
    static constexpr float kManaRegenLevels[] = {0.75f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor_aura: 1.0f
    static constexpr float kArmorAuraLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kArmorAuraData = \
             {0x3B39CE22u, 0x00000000u, { kArmorAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_aura: 1.0f
    static constexpr float kManaRegenAuraLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kManaRegenAuraData = \
             {0x191E64B2u, 0x00000000u, { kManaRegenAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal_aura: 20.0f
    static constexpr float kLifestealAuraLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kLifestealAuraData = \
             {0xF1A60C6Cu, 0x00000000u, { kLifestealAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_aura: 18.0f
    static constexpr float kDamageAuraLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kDamageAuraData = \
             {0x85A9B946u, 0x00000000u, { kDamageAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal_creeps_tooltip: 12.0f
    static constexpr float kLifestealCreepsTooltipLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kLifestealCreepsTooltipData = \
             {0x758E18C1u, 0x00000000u, { kLifestealCreepsTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VoidStone — `item_void_stone`.
    /// Target: CPassiveItem
class VoidStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VoidStone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana_regen: 1.75
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_mana_regen: 1.75f
    static constexpr float kBonusManaRegenLevels[] = {1.75f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// VoodooMask — `item_voodoo_mask`.
    /// Target: CPassiveItem
class VoodooMask : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::VoodooMask;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// spell_lifesteal: 15.0
    Special<float> SpellLifesteal() const noexcept { return Special<float>{h_, &kSpellLifestealData}; }
    // kData spell_lifesteal: 15.0f
    static constexpr float kSpellLifestealLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kSpellLifestealData = \
             {0xADFEBF43u, 0x00000000u, { kSpellLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WandOfSanctitude — `item_wand_of_sanctitude`.
    /// Target: CPassiveItem
class WandOfSanctitude : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WandOfSanctitude;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WandOfTheBrine — `item_wand_of_the_brine`.
    /// Target: CPassiveItem
class WandOfTheBrine : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WandOfTheBrine;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// WardDispenser — `item_ward_dispenser`.
    /// Target: CTargetedPointItem
class WardDispenser : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WardDispenser;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// bonus_health: 75.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// observer_cost: 75.0
    Special<float> ObserverCost() const noexcept { return Special<float>{h_, &kObserverCostData}; }
    /// sentry_cost: 100.0
    Special<float> SentryCost() const noexcept { return Special<float>{h_, &kSentryCostData}; }
    /// lifetime_observer: 360.0
    Special<dota::Duration> LifetimeObserver() const noexcept { return Special<dota::Duration>{h_, &kLifetimeObserverData}; }
    /// lifetime_sentry: 420.0
    Special<dota::Duration> LifetimeSentry() const noexcept { return Special<dota::Duration>{h_, &kLifetimeSentryData}; }
    /// observer_vision_range_tooltip: 1600.0
    Special<float> ObserverVisionRangeTooltip() const noexcept { return Special<float>{h_, &kObserverVisionRangeTooltipData}; }
    /// observer_duration_minutes_tooltip: 6.0
    Special<dota::Duration> ObserverDurationMinutesTooltip() const noexcept { return Special<dota::Duration>{h_, &kObserverDurationMinutesTooltipData}; }
    /// sentry_duration_minutes_tooltip: 8.0
    Special<dota::Duration> SentryDurationMinutesTooltip() const noexcept { return Special<dota::Duration>{h_, &kSentryDurationMinutesTooltipData}; }
    /// true_sight_range: 1050.0
    Special<dota::Distance> TrueSightRange() const noexcept { return Special<dota::Distance>{h_, &kTrueSightRangeData}; }
    /// cast_range_observer: 500.0
    Special<dota::Distance> CastRangeObserver() const noexcept { return Special<dota::Distance>{h_, &kCastRangeObserverData}; }
    /// cast_range_sentry: 500.0
    Special<dota::Distance> CastRangeSentry() const noexcept { return Special<dota::Distance>{h_, &kCastRangeSentryData}; }
    // kData bonus_health: 75.0f
    static constexpr float kBonusHealthLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData observer_cost: 75.0f
    static constexpr float kObserverCostLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kObserverCostData = \
             {0x2200D25Du, 0x00000000u, { kObserverCostLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData sentry_cost: 100.0f
    static constexpr float kSentryCostLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kSentryCostData = \
             {0x9F5519D6u, 0x00000000u, { kSentryCostLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifetime_observer: 360.0f
    static constexpr float kLifetimeObserverLevels[] = {360.0f};
    static constexpr ::dota::SpecialData kLifetimeObserverData = \
             {0x2431FC25u, 0x00000000u, { kLifetimeObserverLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifetime_sentry: 420.0f
    static constexpr float kLifetimeSentryLevels[] = {420.0f};
    static constexpr ::dota::SpecialData kLifetimeSentryData = \
             {0x3C7D1384u, 0x00000000u, { kLifetimeSentryLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData observer_vision_range_tooltip: 1600.0f
    static constexpr float kObserverVisionRangeTooltipLevels[] = {1600.0f};
    static constexpr ::dota::SpecialData kObserverVisionRangeTooltipData = \
             {0x990151DEu, 0x00000000u, { kObserverVisionRangeTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData observer_duration_minutes_tooltip: 6.0f
    static constexpr float kObserverDurationMinutesTooltipLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kObserverDurationMinutesTooltipData = \
             {0x6C2B8982u, 0x00000000u, { kObserverDurationMinutesTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData sentry_duration_minutes_tooltip: 8.0f
    static constexpr float kSentryDurationMinutesTooltipLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kSentryDurationMinutesTooltipData = \
             {0x0D04ACFDu, 0x00000000u, { kSentryDurationMinutesTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData true_sight_range: 1050.0f
    static constexpr float kTrueSightRangeLevels[] = {1050.0f};
    static constexpr ::dota::SpecialData kTrueSightRangeData = \
             {0x090B4691u, 0x00000000u, { kTrueSightRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_observer: 500.0f
    static constexpr float kCastRangeObserverLevels[] = {500.0f};
    static constexpr ::dota::SpecialData kCastRangeObserverData = \
             {0xDC12A3D7u, 0x00000000u, { kCastRangeObserverLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_sentry: 500.0f
    static constexpr float kCastRangeSentryLevels[] = {500.0f};
    static constexpr ::dota::SpecialData kCastRangeSentryData = \
             {0x0EE3C68Au, 0x00000000u, { kCastRangeSentryLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WardObserver — `item_ward_observer`.
    /// Target: CTargetedPointItem
class WardObserver : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WardObserver;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// lifetime: 360.0
    Special<dota::Duration> Lifetime() const noexcept { return Special<dota::Duration>{h_, &kLifetimeData}; }
    /// vision_range_tooltip: 1600.0
    Special<float> VisionRangeTooltip() const noexcept { return Special<float>{h_, &kVisionRangeTooltipData}; }
    /// health: 200.0
    Special<dota::Health> Health() const noexcept { return Special<dota::Health>{h_, &kHealthData}; }
    /// duration_minutes_tooltip: 6.0
    Special<dota::Duration> DurationMinutesTooltip() const noexcept { return Special<dota::Duration>{h_, &kDurationMinutesTooltipData}; }
    // kData lifetime: 360.0f
    static constexpr float kLifetimeLevels[] = {360.0f};
    static constexpr ::dota::SpecialData kLifetimeData = \
             {0x5212ABEEu, 0x00000000u, { kLifetimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_range_tooltip: 1600.0f
    static constexpr float kVisionRangeTooltipLevels[] = {1600.0f};
    static constexpr ::dota::SpecialData kVisionRangeTooltipData = \
             {0x1EFC16DBu, 0x00000000u, { kVisionRangeTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health: 200.0f
    static constexpr float kHealthLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kHealthData = \
             {0x6B98ED8Fu, 0x00000000u, { kHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration_minutes_tooltip: 6.0f
    static constexpr float kDurationMinutesTooltipLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationMinutesTooltipData = \
             {0xCD0A792Fu, 0x00000000u, { kDurationMinutesTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WardSentry — `item_ward_sentry`.
    /// Target: CTargetedPointItem
class WardSentry : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WardSentry;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// lifetime: 420.0
    Special<dota::Duration> Lifetime() const noexcept { return Special<dota::Duration>{h_, &kLifetimeData}; }
    /// vision_range: 0.0
    Special<dota::Distance> VisionRange() const noexcept { return Special<dota::Distance>{h_, &kVisionRangeData}; }
    /// true_sight_range: 1050.0
    Special<dota::Distance> TrueSightRange() const noexcept { return Special<dota::Distance>{h_, &kTrueSightRangeData}; }
    /// health: 200.0
    Special<dota::Health> Health() const noexcept { return Special<dota::Health>{h_, &kHealthData}; }
    /// duration_minutes_tooltip: 7.0
    Special<dota::Duration> DurationMinutesTooltip() const noexcept { return Special<dota::Duration>{h_, &kDurationMinutesTooltipData}; }
    // kData lifetime: 420.0f
    static constexpr float kLifetimeLevels[] = {420.0f};
    static constexpr ::dota::SpecialData kLifetimeData = \
             {0x5212ABEEu, 0x00000000u, { kLifetimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_range: 0.0f
    static constexpr float kVisionRangeLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kVisionRangeData = \
             {0xCC45C34Fu, 0x00000000u, { kVisionRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData true_sight_range: 1050.0f
    static constexpr float kTrueSightRangeLevels[] = {1050.0f};
    static constexpr ::dota::SpecialData kTrueSightRangeData = \
             {0x090B4691u, 0x00000000u, { kTrueSightRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health: 200.0f
    static constexpr float kHealthLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kHealthData = \
             {0x6B98ED8Fu, 0x00000000u, { kHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration_minutes_tooltip: 7.0f
    static constexpr float kDurationMinutesTooltipLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDurationMinutesTooltipData = \
             {0xCD0A792Fu, 0x00000000u, { kDurationMinutesTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Warhammer — `item_warhammer`.
    /// Target: CPassiveItem
class Warhammer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Warhammer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WeightedDice — `item_weighted_dice`.
    /// Target: CPassiveItem
class WeightedDice : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WeightedDice;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// roll_count: 2.0
    Special<float> RollCount() const noexcept { return Special<float>{h_, &kRollCountData}; }
    /// bonus_max_damage: 8.0
    Special<dota::Damage> BonusMaxDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusMaxDamageData}; }
    // kData roll_count: 2.0f
    static constexpr float kRollCountLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kRollCountData = \
             {0xF453C4D2u, 0x00000000u, { kRollCountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_max_damage: 8.0f
    static constexpr float kBonusMaxDamageLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusMaxDamageData = \
             {0x05E4B67Bu, 0x00000000u, { kBonusMaxDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WhisperOfTheDread — `item_whisper_of_the_dread`.
    /// Target: CPassiveItem
class WhisperOfTheDread : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WhisperOfTheDread;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// vision_penalty: 15.0
    Special<float> VisionPenalty() const noexcept { return Special<float>{h_, &kVisionPenaltyData}; }
    /// bonus_spell_damage: 10.0
    Special<dota::Damage> BonusSpellDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusSpellDamageData}; }
    /// bonus_mana: 0.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    // kData vision_penalty: 15.0f
    static constexpr float kVisionPenaltyLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kVisionPenaltyData = \
             {0x6D9964BFu, 0x00000000u, { kVisionPenaltyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_damage: 10.0f
    static constexpr float kBonusSpellDamageLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusSpellDamageData = \
             {0x5C53430Bu, 0x00000000u, { kBonusSpellDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 0.0f
    static constexpr float kBonusManaLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WindLace — `item_wind_lace`.
    /// Target: CPassiveItem
class WindLace : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WindLace;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// movement_speed: 15.0
    Special<float> MovementSpeed() const noexcept { return Special<float>{h_, &kMovementSpeedData}; }
    // kData movement_speed: 15.0f
    static constexpr float kMovementSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kMovementSpeedData = \
             {0x1F1A79C0u, 0x00000000u, { kMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WitchBlade — `item_witch_blade`.
    /// Target: CPassiveItem
class WitchBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WitchBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 40.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_intellect: 12.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_mana_regen: 1.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// int_damage_multiplier: 0.75
    Special<float> IntDamageMultiplier() const noexcept { return Special<float>{h_, &kIntDamageMultiplierData}; }
    /// slow: 25.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// slow_duration: 4.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// projectile_speed: 300.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    // kData bonus_attack_speed: 40.0f
    static constexpr float kBonusAttackSpeedLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 12.0f
    static constexpr float kBonusIntellectLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.5f
    static constexpr float kBonusManaRegenLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData int_damage_multiplier: 0.75f
    static constexpr float kIntDamageMultiplierLevels[] = {0.75f};
    static constexpr ::dota::SpecialData kIntDamageMultiplierData = \
             {0x22F1951Cu, 0x00000000u, { kIntDamageMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 25.0f
    static constexpr float kSlowLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 4.0f
    static constexpr float kSlowDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_speed: 300.0f
    static constexpr float kProjectileSpeedLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WitchesSwitch — `item_witches_switch`.
    /// Target: CPassiveItem
class WitchesSwitch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WitchesSwitch;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// WitlessShako — `item_witless_shako`.
    /// Target: CPassiveItem
class WitlessShako : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WitlessShako;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// max_health: 1350.0
    Special<float> MaxHealth() const noexcept { return Special<float>{h_, &kMaxHealthData}; }
    /// max_mana: 400.0
    Special<float> MaxMana() const noexcept { return Special<float>{h_, &kMaxManaData}; }
    // kData max_health: 1350.0f
    static constexpr float kMaxHealthLevels[] = {1350.0f};
    static constexpr ::dota::SpecialData kMaxHealthData = \
             {0x18486F38u, 0x00000000u, { kMaxHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_mana: 400.0f
    static constexpr float kMaxManaLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kMaxManaData = \
             {0x4A25BC2Du, 0x00000000u, { kMaxManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WizardGlass — `item_wizard_glass`.
    /// Target: CPassiveItem
class WizardGlass : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WizardGlass;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WizardHat — `item_wizard_hat`.
    /// Target: CPassiveItem
class WizardHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WizardHat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 125.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    // kData bonus_mana: 125.0f
    static constexpr float kBonusManaLevels[] = {125.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WoodlandStriders — `item_woodland_striders`.
    /// Target: CNoTargetItem
class WoodlandStriders : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::WoodlandStriders;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_movement_speed: 140.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// bonus_hp_regen: 60.0
    Special<float> BonusHpRegen() const noexcept { return Special<float>{h_, &kBonusHpRegenData}; }
    /// active_duration: 3.0
    Special<dota::Duration> ActiveDuration() const noexcept { return Special<dota::Duration>{h_, &kActiveDurationData}; }
    /// tree_duration: 15.0
    Special<dota::Duration> TreeDuration() const noexcept { return Special<dota::Duration>{h_, &kTreeDurationData}; }
    // kData bonus_movement_speed: 140.0f
    static constexpr float kBonusMovementSpeedLevels[] = {140.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp_regen: 60.0f
    static constexpr float kBonusHpRegenLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBonusHpRegenData = \
             {0x49954543u, 0x00000000u, { kBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_duration: 3.0f
    static constexpr float kActiveDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kActiveDurationData = \
             {0x6CBE4210u, 0x00000000u, { kActiveDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tree_duration: 15.0f
    static constexpr float kTreeDurationLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kTreeDurationData = \
             {0x04C122D2u, 0x00000000u, { kTreeDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WraithBand — `item_wraith_band`.
    /// Target: CPassiveItem
class WraithBand : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::WraithBand;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 5.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_strength: 2.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 2.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_attack_speed: 10.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData bonus_agility: 5.0f
    static constexpr float kBonusAgilityLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 2.0f
    static constexpr float kBonusStrengthLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 2.0f
    static constexpr float kBonusIntellectLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 10.0f
    static constexpr float kBonusAttackSpeedLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// WraithPact — `item_wraith_pact`.
    /// Target: CTargetedPointItem
class WraithPact : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::WraithPact;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    Handle Ward() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWard); } // m_hWard
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 250.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// armor_aura: 3.0
    Special<float> ArmorAura() const noexcept { return Special<float>{h_, &kArmorAuraData}; }
    /// mana_regen_aura: 2.0
    Special<float> ManaRegenAura() const noexcept { return Special<float>{h_, &kManaRegenAuraData}; }
    /// lifesteal_aura: 24.0
    Special<float> LifestealAura() const noexcept { return Special<float>{h_, &kLifestealAuraData}; }
    /// creep_lifesteal_reduction_pct: 50.0
    Special<dota::Percent> CreepLifestealReductionPct() const noexcept { return Special<dota::Percent>{h_, &kCreepLifestealReductionPctData}; }
    /// damage_aura: 18.0
    Special<dota::Damage> DamageAura() const noexcept { return Special<dota::Damage>{h_, &kDamageAuraData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// pact_aura_radius: 900.0
    Special<dota::Distance> PactAuraRadius() const noexcept { return Special<dota::Distance>{h_, &kPactAuraRadiusData}; }
    /// damage_penalty_aura: 30.0
    Special<dota::Damage> DamagePenaltyAura() const noexcept { return Special<dota::Damage>{h_, &kDamagePenaltyAuraData}; }
    /// aura_dps: 45.0
    Special<float> AuraDps() const noexcept { return Special<float>{h_, &kAuraDpsData}; }
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 250.0f
    static constexpr float kBonusManaLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor_aura: 3.0f
    static constexpr float kArmorAuraLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kArmorAuraData = \
             {0x3B39CE22u, 0x00000000u, { kArmorAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_aura: 2.0f
    static constexpr float kManaRegenAuraLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kManaRegenAuraData = \
             {0x191E64B2u, 0x00000000u, { kManaRegenAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal_aura: 24.0f
    static constexpr float kLifestealAuraLevels[] = {24.0f};
    static constexpr ::dota::SpecialData kLifestealAuraData = \
             {0xF1A60C6Cu, 0x00000000u, { kLifestealAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_lifesteal_reduction_pct: 50.0f
    static constexpr float kCreepLifestealReductionPctLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kCreepLifestealReductionPctData = \
             {0xB1DF765Au, 0x00000000u, { kCreepLifestealReductionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_aura: 18.0f
    static constexpr float kDamageAuraLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kDamageAuraData = \
             {0x85A9B946u, 0x00000000u, { kDamageAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData pact_aura_radius: 900.0f
    static constexpr float kPactAuraRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPactAuraRadiusData = \
             {0x79E7748Cu, 0x00000000u, { kPactAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_penalty_aura: 30.0f
    static constexpr float kDamagePenaltyAuraLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kDamagePenaltyAuraData = \
             {0x53E2D0B0u, 0x00000000u, { kDamagePenaltyAuraLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_dps: 45.0f
    static constexpr float kAuraDpsLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kAuraDpsData = \
             {0x0E8D62E4u, 0x00000000u, { kAuraDpsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Yasha — `item_yasha`.
    /// Target: CPassiveItem
class Yasha : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Yasha;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 16.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_attack_speed: 15.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// movement_speed_percent_bonus: 6.0
    Special<float> MovementSpeedPercentBonus() const noexcept { return Special<float>{h_, &kMovementSpeedPercentBonusData}; }
    // kData bonus_agility: 16.0f
    static constexpr float kBonusAgilityLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 15.0f
    static constexpr float kBonusAttackSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_percent_bonus: 6.0f
    static constexpr float kMovementSpeedPercentBonusLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPercentBonusData = \
             {0x51AF41CAu, 0x00000000u, { kMovementSpeedPercentBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// YashaAndKaya — `item_yasha_and_kaya`.
    /// Target: CPassiveItem
class YashaAndKaya : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::YashaAndKaya;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 16.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 16.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_attack_speed: 20.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// mana_regen_multiplier: 25.0
    Special<float> ManaRegenMultiplier() const noexcept { return Special<float>{h_, &kManaRegenMultiplierData}; }
    /// movement_speed_percent_bonus_melee: 10.0
    Special<float> MovementSpeedPercentBonusMelee() const noexcept { return Special<float>{h_, &kMovementSpeedPercentBonusMeleeData}; }
    /// movement_speed_percent_bonus: 10.0
    Special<float> MovementSpeedPercentBonus() const noexcept { return Special<float>{h_, &kMovementSpeedPercentBonusData}; }
    /// spell_amp: 10.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    /// cast_speed_pct: 25.0
    Special<dota::Percent> CastSpeedPct() const noexcept { return Special<dota::Percent>{h_, &kCastSpeedPctData}; }
    // kData bonus_agility: 16.0f
    static constexpr float kBonusAgilityLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 16.0f
    static constexpr float kBonusIntellectLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 20.0f
    static constexpr float kBonusAttackSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen_multiplier: 25.0f
    static constexpr float kManaRegenMultiplierLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kManaRegenMultiplierData = \
             {0xD6895E72u, 0x00000000u, { kManaRegenMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_percent_bonus_melee: 10.0f
    static constexpr float kMovementSpeedPercentBonusMeleeLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPercentBonusMeleeData = \
             {0x2A90EE01u, 0x00000000u, { kMovementSpeedPercentBonusMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_percent_bonus: 10.0f
    static constexpr float kMovementSpeedPercentBonusLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPercentBonusData = \
             {0x51AF41CAu, 0x00000000u, { kMovementSpeedPercentBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 10.0f
    static constexpr float kSpellAmpLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_speed_pct: 25.0f
    static constexpr float kCastSpeedPctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kCastSpeedPctData = \
             {0x071E6B4Eu, 0x00000000u, { kCastSpeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// AssaultCuirass — `item_assault_cuirass`.
    /// Target: CPassiveItem
class AssaultCuirass : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::AssaultCuirass;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BagOfGold — `item_bag_of_gold`.
    /// Target: CPassiveItem
class BagOfGold : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BagOfGold;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BerserkersHood — `item_berserkers_hood`.
    /// Target: CNoTargetItem
class BerserkersHood : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::BerserkersHood;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 7.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// view_angle_restriction: 30.0
    Special<float> ViewAngleRestriction() const noexcept { return Special<float>{h_, &kViewAngleRestrictionData}; }
    /// status_resistance: 30.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    /// bonus_attack_speed: 25.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    // kData duration: 7.0f
    static constexpr float kDurationLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData view_angle_restriction: 30.0f
    static constexpr float kViewAngleRestrictionLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kViewAngleRestrictionData = \
             {0xBB0EF78Du, 0x00000000u, { kViewAngleRestrictionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 30.0f
    static constexpr float kStatusResistanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 25.0f
    static constexpr float kBonusAttackSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Bloodslinger — `item_bloodslinger`.
    /// Target: CTargetedPointItem
class Bloodslinger : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::Bloodslinger;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// speed: 1400.0
    Special<float> Speed() const noexcept { return Special<float>{h_, &kSpeedData}; }
    /// radius: 300.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// movespeed_slow_min: -15.0
    Special<float> MovespeedSlowMin() const noexcept { return Special<float>{h_, &kMovespeedSlowMinData}; }
    /// movespeed_slow_max: -30.0
    Special<float> MovespeedSlowMax() const noexcept { return Special<float>{h_, &kMovespeedSlowMaxData}; }
    /// bonus_health: 100.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana_regen: 1.25
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_intellect: 8.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// damage_over_time: 15.0
    Special<float> DamageOverTime() const noexcept { return Special<float>{h_, &kDamageOverTimeData}; }
    /// impact_damage: 50.0
    Special<dota::Damage> ImpactDamage() const noexcept { return Special<dota::Damage>{h_, &kImpactDamageData}; }
    /// tick_rate: 1.0
    Special<float> TickRate() const noexcept { return Special<float>{h_, &kTickRateData}; }
    /// debuff_duration: 5.0
    Special<dota::Duration> DebuffDuration() const noexcept { return Special<dota::Duration>{h_, &kDebuffDurationData}; }
    // kData speed: 1400.0f
    static constexpr float kSpeedLevels[] = {1400.0f};
    static constexpr ::dota::SpecialData kSpeedData = \
             {0x7B80C780u, 0x00000000u, { kSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius: 300.0f
    static constexpr float kRadiusLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed_slow_min: -15.0f
    static constexpr float kMovespeedSlowMinLevels[] = {-15.0f};
    static constexpr ::dota::SpecialData kMovespeedSlowMinData = \
             {0x57CE6AFAu, 0x00000000u, { kMovespeedSlowMinLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed_slow_max: -30.0f
    static constexpr float kMovespeedSlowMaxLevels[] = {-30.0f};
    static constexpr ::dota::SpecialData kMovespeedSlowMaxData = \
             {0x41E1D010u, 0x00000000u, { kMovespeedSlowMaxLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 100.0f
    static constexpr float kBonusHealthLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.25f
    static constexpr float kBonusManaRegenLevels[] = {1.25f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 8.0f
    static constexpr float kBonusIntellectLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_over_time: 15.0f
    static constexpr float kDamageOverTimeLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kDamageOverTimeData = \
             {0x3463B721u, 0x00000000u, { kDamageOverTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_damage: 50.0f
    static constexpr float kImpactDamageLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kImpactDamageData = \
             {0xAB1AFCF9u, 0x00000000u, { kImpactDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tick_rate: 1.0f
    static constexpr float kTickRateLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kTickRateData = \
             {0xAB20B273u, 0x00000000u, { kTickRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData debuff_duration: 5.0f
    static constexpr float kDebuffDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDebuffDurationData = \
             {0xD61DFD08u, 0x00000000u, { kDebuffDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// BootsOfElven — `item_boots_of_elven`.
    /// Target: CPassiveItem
class BootsOfElven : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfElven;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BootsOfSpeed — `item_boots_of_speed`.
    /// Target: CPassiveItem
class BootsOfSpeed : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfSpeed;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// BootsOfTravel — `item_boots_of_travel`.
    /// Target: CPassiveItem
class BootsOfTravel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BootsOfTravel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    float TeleportTimeOverride() const noexcept { return ReadField<float>(schema::FieldId::m_flTeleportTimeOverride); } // m_flTeleportTimeOverride
    bool PendingSellExcessScrolls() const noexcept { return ReadField<bool>(schema::FieldId::m_bPendingSellExcessScrolls); } // m_bPendingSellExcessScrolls
    bool QueueSellScrolls() const noexcept { return ReadField<bool>(schema::FieldId::m_bQueueSellScrolls); } // m_bQueueSellScrolls
};

    /// BotChallengeMeteorStaff — `item_bot_challenge_meteor_staff`.
    /// Target: CPassiveItem
class BotChallengeMeteorStaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::BotChallengeMeteorStaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    WorldPos CastPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecCastPosition); } // m_vecCastPosition
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
};

    /// Caduceus — `item_caduceus`.
    /// Target: CTargetedUnitItem
class Caduceus : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Caduceus;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_strength: 8.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 8.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 20.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_health: 175.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_health_regen: 6.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 3.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_spell_damage: 175.0
    Special<dota::Damage> BonusSpellDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusSpellDamageData}; }
    /// slow: 40.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// slow_duration: 2.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// bonus_heal: 200.0
    Special<dota::Health> BonusHeal() const noexcept { return Special<dota::Health>{h_, &kBonusHealData}; }
    /// haste: 20.0
    Special<float> Haste() const noexcept { return Special<float>{h_, &kHasteData}; }
    /// haste_duration: 2.0
    Special<dota::Duration> HasteDuration() const noexcept { return Special<dota::Duration>{h_, &kHasteDurationData}; }
    /// enemy_proc_cooldown: 8.0
    Special<dota::Duration> EnemyProcCooldown() const noexcept { return Special<dota::Duration>{h_, &kEnemyProcCooldownData}; }
    /// ally_proc_cooldown: 8.0
    Special<dota::Duration> AllyProcCooldown() const noexcept { return Special<dota::Duration>{h_, &kAllyProcCooldownData}; }
    /// push_length: 600.0
    Special<dota::Distance> PushLength() const noexcept { return Special<dota::Distance>{h_, &kPushLengthData}; }
    /// push_time: 0.5
    Special<float> PushTime() const noexcept { return Special<float>{h_, &kPushTimeData}; }
    /// enemy_cast_range: 850.0
    Special<dota::Distance> EnemyCastRange() const noexcept { return Special<dota::Distance>{h_, &kEnemyCastRangeData}; }
    // kData bonus_strength: 8.0f
    static constexpr float kBonusStrengthLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 8.0f
    static constexpr float kBonusAgilityLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 20.0f
    static constexpr float kBonusIntellectLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 175.0f
    static constexpr float kBonusHealthLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 6.0f
    static constexpr float kBonusHealthRegenLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 3.0f
    static constexpr float kBonusManaRegenLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_damage: 175.0f
    static constexpr float kBonusSpellDamageLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusSpellDamageData = \
             {0x5C53430Bu, 0x00000000u, { kBonusSpellDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 40.0f
    static constexpr float kSlowLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 2.0f
    static constexpr float kSlowDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_heal: 200.0f
    static constexpr float kBonusHealLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusHealData = \
             {0x69B26B87u, 0x00000000u, { kBonusHealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData haste: 20.0f
    static constexpr float kHasteLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kHasteData = \
             {0x34F98570u, 0x00000000u, { kHasteLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData haste_duration: 2.0f
    static constexpr float kHasteDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kHasteDurationData = \
             {0xB1270F55u, 0x00000000u, { kHasteDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_proc_cooldown: 8.0f
    static constexpr float kEnemyProcCooldownLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kEnemyProcCooldownData = \
             {0xBD5F6E54u, 0x00000000u, { kEnemyProcCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ally_proc_cooldown: 8.0f
    static constexpr float kAllyProcCooldownLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kAllyProcCooldownData = \
             {0xFDC80350u, 0x00000000u, { kAllyProcCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_length: 600.0f
    static constexpr float kPushLengthLevels[] = {600.0f};
    static constexpr ::dota::SpecialData kPushLengthData = \
             {0xA5C4F3B2u, 0x00000000u, { kPushLengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_time: 0.5f
    static constexpr float kPushTimeLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kPushTimeData = \
             {0x3E278EFFu, 0x00000000u, { kPushTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_cast_range: 850.0f
    static constexpr float kEnemyCastRangeLevels[] = {850.0f};
    static constexpr ::dota::SpecialData kEnemyCastRangeData = \
             {0xA85AC309u, 0x00000000u, { kEnemyCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ClaszianTimepiece — `item_claszian_timepiece`.
    /// Target: CPassiveItem
class ClaszianTimepiece : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ClaszianTimepiece;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// cast_speed_pct: 25.0
    Special<dota::Percent> CastSpeedPct() const noexcept { return Special<dota::Percent>{h_, &kCastSpeedPctData}; }
    /// cooldown_slow_pct: 10.0
    Special<dota::Percent> CooldownSlowPct() const noexcept { return Special<dota::Percent>{h_, &kCooldownSlowPctData}; }
    /// stack_duration: 8.0
    Special<dota::Duration> StackDuration() const noexcept { return Special<dota::Duration>{h_, &kStackDurationData}; }
    // kData cast_speed_pct: 25.0f
    static constexpr float kCastSpeedPctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kCastSpeedPctData = \
             {0x071E6B4Eu, 0x00000000u, { kCastSpeedPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cooldown_slow_pct: 10.0f
    static constexpr float kCooldownSlowPctLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kCooldownSlowPctData = \
             {0xE24E3940u, 0x00000000u, { kCooldownSlowPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_duration: 8.0f
    static constexpr float kStackDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kStackDurationData = \
             {0x9C937840u, 0x00000000u, { kStackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// CraniumBasher — `item_cranium_basher`.
    /// Target: CPassiveItem
class CraniumBasher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CraniumBasher;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DagonUpgraded — `item_dagon_upgraded`.
    /// Target: CPassiveItem
class DagonUpgraded : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DagonUpgraded2 — `item_dagon_upgraded2`.
    /// Target: CPassiveItem
class DagonUpgraded2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DagonUpgraded3 — `item_dagon_upgraded3`.
    /// Target: CPassiveItem
class DagonUpgraded3 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded3;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};


} // namespace dota::items
