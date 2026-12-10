#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// CasterRapier — `item_caster_rapier`.
    /// Target: CPassiveItem
class CasterRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CasterRapier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_spell_amp: 50.0
    Special<float> BonusSpellAmp() const noexcept { return Special<float>{h_, &kBonusSpellAmpData}; }
    /// cast_range_limit: 2000.0
    Special<dota::Distance> CastRangeLimit() const noexcept { return Special<dota::Distance>{h_, &kCastRangeLimitData}; }
    /// backstab_duration: 3.0
    Special<dota::Duration> BackstabDuration() const noexcept { return Special<dota::Duration>{h_, &kBackstabDurationData}; }
    // kData bonus_spell_amp: 50.0f
    static constexpr float kBonusSpellAmpLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusSpellAmpData = \
             {0x7C9E6470u, 0x00000000u, { kBonusSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_limit: 2000.0f
    static constexpr float kCastRangeLimitLevels[] = {2000.0f};
    static constexpr ::dota::SpecialData kCastRangeLimitData = \
             {0x58D225B4u, 0x00000000u, { kCastRangeLimitLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData backstab_duration: 3.0f
    static constexpr float kBackstabDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBackstabDurationData = \
             {0x7746A73Bu, 0x00000000u, { kBackstabDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// CeremonialRobe — `item_ceremonial_robe`.
    /// Target: CPassiveItem
class CeremonialRobe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CeremonialRobe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 0.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// aura_radius: 850.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// status_resistance: 10.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    /// magic_resistance: 10.0
    Special<float> MagicResistance() const noexcept { return Special<float>{h_, &kMagicResistanceData}; }
    // kData bonus_mana: 0.0f
    static constexpr float kBonusManaLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 850.0f
    static constexpr float kAuraRadiusLevels[] = {850.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 10.0f
    static constexpr float kStatusResistanceLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance: 10.0f
    static constexpr float kMagicResistanceLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMagicResistanceData = \
             {0x8ECB9A34u, 0x00000000u, { kMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Chainmail — `item_chainmail`.
    /// Target: CPassiveItem
class Chainmail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Chainmail;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// ChasmStone — `item_chasm_stone`.
    /// Target: CPassiveItem
class ChasmStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ChasmStone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// aoe_bonus: 40.0
    Special<dota::Distance> AoeBonus() const noexcept { return Special<dota::Distance>{h_, &kAoeBonusData}; }
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aoe_bonus: 40.0f
    static constexpr float kAoeBonusLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kAoeBonusData = \
             {0x087C33E0u, 0x00000000u, { kAoeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Cheese — `item_cheese`.
    /// Target: CNoTargetItem
class Cheese : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Cheese;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// mana_restore: 1500.0
    Special<dota::Mana> ManaRestore() const noexcept { return Special<dota::Mana>{h_, &kManaRestoreData}; }
    /// health_restore: 2500.0
    Special<dota::Health> HealthRestore() const noexcept { return Special<dota::Health>{h_, &kHealthRestoreData}; }
    // kData mana_restore: 1500.0f
    static constexpr float kManaRestoreLevels[] = {1500.0f};
    static constexpr ::dota::SpecialData kManaRestoreData = \
             {0xF1149417u, 0x00000000u, { kManaRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_restore: 2500.0f
    static constexpr float kHealthRestoreLevels[] = {2500.0f};
    static constexpr ::dota::SpecialData kHealthRestoreData = \
             {0x31FA1732u, 0x00000000u, { kHealthRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ChippedVest — `item_chipped_vest`.
    /// Target: CPassiveItem
class ChippedVest : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ChippedVest;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// hp_regen: 0.0
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    /// damage_return_hero: 40.0
    Special<dota::Damage> DamageReturnHero() const noexcept { return Special<dota::Damage>{h_, &kDamageReturnHeroData}; }
    /// damage_return_creep: 20.0
    Special<dota::Damage> DamageReturnCreep() const noexcept { return Special<dota::Damage>{h_, &kDamageReturnCreepData}; }
    // kData hp_regen: 0.0f
    static constexpr float kHpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_return_hero: 40.0f
    static constexpr float kDamageReturnHeroLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kDamageReturnHeroData = \
             {0xAF523398u, 0x00000000u, { kDamageReturnHeroLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_return_creep: 20.0f
    static constexpr float kDamageReturnCreepLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDamageReturnCreepData = \
             {0x215A6F59u, 0x00000000u, { kDamageReturnCreepLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Circlet — `item_circlet`.
    /// Target: CPassiveItem
class Circlet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Circlet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 2.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    // kData bonus_all_stats: 2.0f
    static constexpr float kBonusAllStatsLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Clarity — `item_clarity`.
    /// Target: CTargetedUnitItem
class Clarity : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Clarity;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// mana_regen: 6.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// buff_duration: 25.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    // kData mana_regen: 6.0f
    static constexpr float kManaRegenLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 25.0f
    static constexpr float kShieldDurationLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Claymore — `item_claymore`.
    /// Target: CPassiveItem
class Claymore : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Claymore;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 20.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_damage: 20.0f
    static constexpr float kBonusDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Cloak — `item_cloak`.
    /// Target: CPassiveItem
class Cloak : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Cloak;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_magical_armor: 18.0
    Special<float> BonusMagicalArmor() const noexcept { return Special<float>{h_, &kBonusMagicalArmorData}; }
    /// tooltip_resist: 18.0
    Special<float> TooltipResist() const noexcept { return Special<float>{h_, &kTooltipResistData}; }
    // kData bonus_magical_armor: 18.0f
    static constexpr float kBonusMagicalArmorLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kBonusMagicalArmorData = \
             {0x684FBC75u, 0x00000000u, { kBonusMagicalArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_resist: 18.0f
    static constexpr float kTooltipResistLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kTooltipResistData = \
             {0x1FF8B2BFu, 0x00000000u, { kTooltipResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// CloakOfFlames — `item_cloak_of_flames`.
    /// Target: CPassiveItem
class CloakOfFlames : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::CloakOfFlames;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// radius: 375.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// damage: 40.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// armor: 0.0
    Special<float> Armor() const noexcept { return Special<float>{h_, &kArmorData}; }
    /// magic_resistance: 0.0
    Special<float> MagicResistance() const noexcept { return Special<float>{h_, &kMagicResistanceData}; }
    /// damage_illusions: 25.0
    Special<dota::Damage> DamageIllusions() const noexcept { return Special<dota::Damage>{h_, &kDamageIllusionsData}; }
    // kData radius: 375.0f
    static constexpr float kRadiusLevels[] = {375.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 40.0f
    static constexpr float kDamageLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor: 0.0f
    static constexpr float kArmorLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kArmorData = \
             {0xF84984D4u, 0x00000000u, { kArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance: 0.0f
    static constexpr float kMagicResistanceLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMagicResistanceData = \
             {0x8ECB9A34u, 0x00000000u, { kMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_illusions: 25.0f
    static constexpr float kDamageIllusionsLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageIllusionsData = \
             {0xA06A7B9Fu, 0x00000000u, { kDamageIllusionsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ClumsyNet — `item_clumsy_net`.
    /// Target: CTargetedUnitItem
class ClumsyNet : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ClumsyNet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// duration: 1.75
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// all_stats: 0.0
    Special<float> AllStats() const noexcept { return Special<float>{h_, &kAllStatsData}; }
    /// mana_regen: 0.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    // kData duration: 1.75f
    static constexpr float kDurationLevels[] = {1.75f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData all_stats: 0.0f
    static constexpr float kAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAllStatsData = \
             {0x76060370u, 0x00000000u, { kAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 0.0f
    static constexpr float kManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ComboBreaker — `item_combo_breaker`.
    /// Target: CPassiveItem
class ComboBreaker : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ComboBreaker;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// ConsecratedWraps — `item_consecrated_wraps`.
    /// Target: CPassiveItem
class ConsecratedWraps : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ConsecratedWraps;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    bool Spent() const noexcept { return ReadField<bool>(schema::FieldId::m_bSpent); } // m_bSpent
    /// bonus_spell_resist: 12.0
    Special<float> BonusSpellResist() const noexcept { return Special<float>{h_, &kBonusSpellResistData}; }
    /// bonus_all_stats: 5.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// movement_speed_pct_on_stack_gain: 15.0
    Special<float> MovementSpeedPctOnStackGain() const noexcept { return Special<float>{h_, &kMovementSpeedPctOnStackGainData}; }
    /// stack_threshold_damage: 0.0
    Special<float> StackThresholdDamage() const noexcept { return Special<float>{h_, &kStackThresholdDamageData}; }
    /// duration: 5.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// barrier_per_stack: 120.0
    Special<float> BarrierPerStack() const noexcept { return Special<float>{h_, &kBarrierPerStackData}; }
    /// max_barrier_tooltip: 360.0
    Special<float> MaxBarrierTooltip() const noexcept { return Special<float>{h_, &kMaxBarrierTooltipData}; }
    /// damage_must_be_player_owned_or_roshan: 1.0
    Special<dota::Damage> DamageMustBePlayerOwnedOrRoshan() const noexcept { return Special<dota::Damage>{h_, &kDamageMustBePlayerOwnedOrRoshanData}; }
    // kData bonus_spell_resist: 12.0f
    static constexpr float kBonusSpellResistLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusSpellResistData = \
             {0xBE841B34u, 0x00000000u, { kBonusSpellResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 5.0f
    static constexpr float kBonusAllStatsLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_pct_on_stack_gain: 15.0f
    static constexpr float kMovementSpeedPctOnStackGainLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPctOnStackGainData = \
             {0xFB32742Bu, 0x00000000u, { kMovementSpeedPctOnStackGainLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_threshold_damage: 0.0f
    static constexpr float kStackThresholdDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kStackThresholdDamageData = \
             {0x69367415u, 0x00000000u, { kStackThresholdDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 5.0f
    static constexpr float kDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_per_stack: 120.0f
    static constexpr float kBarrierPerStackLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kBarrierPerStackData = \
             {0x7B0930B3u, 0x00000000u, { kBarrierPerStackLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_barrier_tooltip: 360.0f
    static constexpr float kMaxBarrierTooltipLevels[] = {360.0f};
    static constexpr ::dota::SpecialData kMaxBarrierTooltipData = \
             {0x31A6ACD9u, 0x00000000u, { kMaxBarrierTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_must_be_player_owned_or_roshan: 1.0f
    static constexpr float kDamageMustBePlayerOwnedOrRoshanLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kDamageMustBePlayerOwnedOrRoshanData = \
             {0x9AAD1C20u, 0x00000000u, { kDamageMustBePlayerOwnedOrRoshanLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Cornucopia — `item_cornucopia`.
    /// Target: CPassiveItem
class Cornucopia : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Cornucopia;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health_regen: 5.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 2.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_damage: 7.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_health_regen: 5.0f
    static constexpr float kBonusHealthRegenLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.0f
    static constexpr float kBonusManaRegenLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 7.0f
    static constexpr float kBonusDamageLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Courier — `item_courier`.
    /// Target: CNoTargetItem
class Courier : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Courier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// CraggyCoat — `item_craggy_coat`.
    /// Target: CNoTargetItem
class CraggyCoat : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::CraggyCoat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// armor_bonus: 0.0
    Special<float> ArmorBonus() const noexcept { return Special<float>{h_, &kArmorBonusData}; }
    /// move_speed: 20.0
    Special<float> MoveSpeed() const noexcept { return Special<float>{h_, &kMoveSpeedData}; }
    /// active_armor: 6.0
    Special<float> ActiveArmor() const noexcept { return Special<float>{h_, &kActiveArmorData}; }
    /// active_duration: 6.0
    Special<dota::Duration> ActiveDuration() const noexcept { return Special<dota::Duration>{h_, &kActiveDurationData}; }
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    // kData armor_bonus: 0.0f
    static constexpr float kArmorBonusLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kArmorBonusData = \
             {0xD8F413A0u, 0x00000000u, { kArmorBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData move_speed: 20.0f
    static constexpr float kMoveSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kMoveSpeedData = \
             {0xFA93E32Cu, 0x00000000u, { kMoveSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_armor: 6.0f
    static constexpr float kActiveArmorLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kActiveArmorData = \
             {0xA0FF4697u, 0x00000000u, { kActiveArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_duration: 6.0f
    static constexpr float kActiveDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kActiveDurationData = \
             {0x6CBE4210u, 0x00000000u, { kActiveDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// CrellasCrozier — `item_crellas_crozier`.
    /// Target: CNoTargetItem
class CrellasCrozier : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::CrellasCrozier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_all_stats: 6.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 450.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// duration: 4.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// extra_spell_damage_percent: -30.0
    Special<dota::Percent> ExtraSpellDamagePercent() const noexcept { return Special<dota::Percent>{h_, &kExtraSpellDamagePercentData}; }
    /// radius: 900.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// health_steal: 30.0
    Special<float> HealthSteal() const noexcept { return Special<float>{h_, &kHealthStealData}; }
    /// interval: 1.0
    Special<dota::Duration> Interval() const noexcept { return Special<dota::Duration>{h_, &kIntervalData}; }
    /// active_radius: 900.0
    Special<dota::Distance> ActiveRadius() const noexcept { return Special<dota::Distance>{h_, &kActiveRadiusData}; }
    /// movespeed_steal_pct: 6.0
    Special<dota::Percent> MovespeedStealPct() const noexcept { return Special<dota::Percent>{h_, &kMovespeedStealPctData}; }
    /// active_health_steal: 90.0
    Special<float> ActiveHealthSteal() const noexcept { return Special<float>{h_, &kActiveHealthStealData}; }
    /// stack_duration: 2.0
    Special<dota::Duration> StackDuration() const noexcept { return Special<dota::Duration>{h_, &kStackDurationData}; }
    // kData bonus_all_stats: 6.0f
    static constexpr float kBonusAllStatsLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 450.0f
    static constexpr float kBonusHealthLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 450.0f
    static constexpr float kBonusManaLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.0f
    static constexpr float kDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData extra_spell_damage_percent: -30.0f
    static constexpr float kExtraSpellDamagePercentLevels[] = {-30.0f};
    static constexpr ::dota::SpecialData kExtraSpellDamagePercentData = \
             {0xAFC9D6DEu, 0x00000000u, { kExtraSpellDamagePercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius: 900.0f
    static constexpr float kRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_steal: 30.0f
    static constexpr float kHealthStealLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kHealthStealData = \
             {0x06C37D3Bu, 0x00000000u, { kHealthStealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData interval: 1.0f
    static constexpr float kIntervalLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kIntervalData = \
             {0xCEDD8578u, 0x00000000u, { kIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_radius: 900.0f
    static constexpr float kActiveRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kActiveRadiusData = \
             {0x18B12456u, 0x00000000u, { kActiveRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed_steal_pct: 6.0f
    static constexpr float kMovespeedStealPctLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kMovespeedStealPctData = \
             {0xF5294103u, 0x00000000u, { kMovespeedStealPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_health_steal: 90.0f
    static constexpr float kActiveHealthStealLevels[] = {90.0f};
    static constexpr ::dota::SpecialData kActiveHealthStealData = \
             {0x4D240B3Eu, 0x00000000u, { kActiveHealthStealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_duration: 2.0f
    static constexpr float kStackDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kStackDurationData = \
             {0x9C937840u, 0x00000000u, { kStackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// CripplingCrossbow — `item_crippling_crossbow`.
    /// Target: CTargetedUnitItem
class CripplingCrossbow : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::CripplingCrossbow;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// damage: 25.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// projectile_speed: 1400.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    /// heal_reduce: 40.0
    Special<float> HealReduce() const noexcept { return Special<float>{h_, &kHealReduceData}; }
    /// duration: 4.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData damage: 25.0f
    static constexpr float kDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_speed: 1400.0f
    static constexpr float kProjectileSpeedLevels[] = {1400.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_reduce: 40.0f
    static constexpr float kHealReduceLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kHealReduceData = \
             {0xF047021Au, 0x00000000u, { kHealReduceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.0f
    static constexpr float kDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Crown — `item_crown`.
    /// Target: CPassiveItem
class Crown : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Crown;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 4.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    // kData bonus_all_stats: 4.0f
    static constexpr float kBonusAllStatsLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Cyclone — `item_cyclone`.
    /// Target: CTargetedUnitItem
class Cyclone : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Cyclone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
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

    /// DaggerOfRistul — `item_dagger_of_ristul`.
    /// Target: CNoTargetItem
class DaggerOfRistul : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::DaggerOfRistul;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// aspd: 0.0
    Special<float> Aspd() const noexcept { return Special<float>{h_, &kAspdData}; }
    /// bonus_damage: 30.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// duration: 10.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// health_sacrifice: 0.0
    Special<dota::Health> HealthSacrifice() const noexcept { return Special<dota::Health>{h_, &kHealthSacrificeData}; }
    // kData aspd: 0.0f
    static constexpr float kAspdLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kAspdData = \
             {0xFAECE119u, 0x00000000u, { kAspdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 30.0f
    static constexpr float kBonusDamageLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 10.0f
    static constexpr float kDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_sacrifice: 0.0f
    static constexpr float kHealthSacrificeLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHealthSacrificeData = \
             {0x31462D69u, 0x00000000u, { kHealthSacrificeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Dagon2 — `dagon2`.
    /// Target: CTargetedUnitItem
class Dagon2 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// damage: 400.0/500.0/600.0/700.0/800.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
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
    // kData damage: 400.0f/500.0f/600.0f/700.0f/800.0f
    static constexpr float kDamageLevels[] = {400.0f, 500.0f, 600.0f, 700.0f, 800.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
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

    /// Dagon3 — `dagon3`.
    /// Target: CTargetedUnitItem
class Dagon3 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon3;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_all_stats: 6.0/7.0/8.0/9.0/10.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 200.0/210.0/220.0/230.0/240.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 350.0/375.0/400.0/425.0/450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// damage: 400.0/500.0/600.0/700.0/800.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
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
    // kData damage: 400.0f/500.0f/600.0f/700.0f/800.0f
    static constexpr float kDamageLevels[] = {400.0f, 500.0f, 600.0f, 700.0f, 800.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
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

    /// Dagon4 — `dagon4`.
    /// Target: CTargetedUnitItem
class Dagon4 : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Dagon4;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_all_stats: 6.0/7.0/8.0/9.0/10.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 200.0/210.0/220.0/230.0/240.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 350.0/375.0/400.0/425.0/450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// damage: 400.0/500.0/600.0/700.0/800.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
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
    // kData damage: 400.0f/500.0f/600.0f/700.0f/800.0f
    static constexpr float kDamageLevels[] = {400.0f, 500.0f, 600.0f, 700.0f, 800.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 5 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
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

    /// DandelionAmulet — `item_dandelion_amulet`.
    /// Target: CPassiveItem
class DandelionAmulet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DandelionAmulet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// move_speed: 0.0
    Special<float> MoveSpeed() const noexcept { return Special<float>{h_, &kMoveSpeedData}; }
    /// mana: 0.0
    Special<dota::Mana> Mana() const noexcept { return Special<dota::Mana>{h_, &kManaData}; }
    /// magic_block: 300.0
    Special<float> MagicBlock() const noexcept { return Special<float>{h_, &kMagicBlockData}; }
    /// min_damage: 75.0
    Special<dota::Damage> MinDamage() const noexcept { return Special<dota::Damage>{h_, &kMinDamageData}; }
    // kData move_speed: 0.0f
    static constexpr float kMoveSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMoveSpeedData = \
             {0xFA93E32Cu, 0x00000000u, { kMoveSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana: 0.0f
    static constexpr float kManaLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kManaData = \
             {0xD997830Au, 0x00000000u, { kManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_block: 300.0f
    static constexpr float kMagicBlockLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kMagicBlockData = \
             {0xFE51F95Eu, 0x00000000u, { kMagicBlockLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData min_damage: 75.0f
    static constexpr float kMinDamageLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kMinDamageData = \
             {0xFDFEC7B9u, 0x00000000u, { kMinDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DefiantShell — `item_defiant_shell`.
    /// Target: CPassiveItem
class DefiantShell : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DefiantShell;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// counter_damage: 80.0
    Special<dota::Damage> CounterDamage() const noexcept { return Special<dota::Damage>{h_, &kCounterDamageData}; }
    // kData counter_damage: 80.0f
    static constexpr float kCounterDamageLevels[] = {80.0f};
    static constexpr ::dota::SpecialData kCounterDamageData = \
             {0xA5723225u, 0x00000000u, { kCounterDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DemonEdge — `item_demon_edge`.
    /// Target: CPassiveItem
class DemonEdge : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DemonEdge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 40.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_damage: 40.0f
    static constexpr float kBonusDamageLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Demonicon — `item_demonicon`.
    /// Target: CNoTargetItem
class Demonicon : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Demonicon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 0.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// summon_duration: 65.0
    Special<dota::Duration> SummonDuration() const noexcept { return Special<dota::Duration>{h_, &kSummonDurationData}; }
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 0.0f
    static constexpr float kBonusIntellectLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData summon_duration: 65.0f
    static constexpr float kSummonDurationLevels[] = {65.0f};
    static constexpr ::dota::SpecialData kSummonDurationData = \
             {0x078600BBu, 0x00000000u, { kSummonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Desolator — `item_desolator`.
    /// Target: CPassiveItem
class Desolator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Desolator;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 55.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// corruption_armor: -6.0
    Special<float> CorruptionArmor() const noexcept { return Special<float>{h_, &kCorruptionArmorData}; }
    /// corruption_duration: 7.0
    Special<dota::Duration> CorruptionDuration() const noexcept { return Special<dota::Duration>{h_, &kCorruptionDurationData}; }
    /// bonus_damage_per_kill: 2.0
    Special<float> BonusDamagePerKill() const noexcept { return Special<float>{h_, &kBonusDamagePerKillData}; }
    /// bonus_damage_per_assist: 1.0
    Special<float> BonusDamagePerAssist() const noexcept { return Special<float>{h_, &kBonusDamagePerAssistData}; }
    /// max_damage: 30.0
    Special<dota::Damage> MaxDamage() const noexcept { return Special<dota::Damage>{h_, &kMaxDamageData}; }
    // kData bonus_damage: 55.0f
    static constexpr float kBonusDamageLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData corruption_armor: -6.0f
    static constexpr float kCorruptionArmorLevels[] = {-6.0f};
    static constexpr ::dota::SpecialData kCorruptionArmorData = \
             {0x91F88DC0u, 0x00000000u, { kCorruptionArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData corruption_duration: 7.0f
    static constexpr float kCorruptionDurationLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kCorruptionDurationData = \
             {0xF80E5109u, 0x00000000u, { kCorruptionDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage_per_kill: 2.0f
    static constexpr float kBonusDamagePerKillLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusDamagePerKillData = \
             {0xCB99C019u, 0x00000000u, { kBonusDamagePerKillLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage_per_assist: 1.0f
    static constexpr float kBonusDamagePerAssistLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBonusDamagePerAssistData = \
             {0x2E20554Eu, 0x00000000u, { kBonusDamagePerAssistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_damage: 30.0f
    static constexpr float kMaxDamageLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kMaxDamageData = \
             {0x930C5D7Fu, 0x00000000u, { kMaxDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Desolator2 — `desolator2`.
    /// Target: CPassiveItem
class Desolator2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Desolator2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Devastator — `item_devastator`.
    /// Target: CPassiveItem
class Devastator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Devastator;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 40.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_attack_speed: 40.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_mana_regen: 1.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// projectile_speed: 300.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    /// int_damage_multiplier: 0.85
    Special<float> IntDamageMultiplier() const noexcept { return Special<float>{h_, &kIntDamageMultiplierData}; }
    /// slow: 25.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// slow_duration: 4.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// active_mres_reduction: 15.0
    Special<float> ActiveMresReduction() const noexcept { return Special<float>{h_, &kActiveMresReductionData}; }
    /// reduction_duration: 4.0
    Special<dota::Duration> ReductionDuration() const noexcept { return Special<dota::Duration>{h_, &kReductionDurationData}; }
    /// passive_cooldown: 4.0
    Special<dota::Duration> PassiveCooldown() const noexcept { return Special<dota::Duration>{h_, &kPassiveCooldownData}; }
    /// building_effectiveness_pct: 40.0
    Special<dota::Percent> BuildingEffectivenessPct() const noexcept { return Special<dota::Percent>{h_, &kBuildingEffectivenessPctData}; }
    // kData bonus_intellect: 40.0f
    static constexpr float kBonusIntellectLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 40.0f
    static constexpr float kBonusAttackSpeedLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.5f
    static constexpr float kBonusManaRegenLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_speed: 300.0f
    static constexpr float kProjectileSpeedLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData int_damage_multiplier: 0.85f
    static constexpr float kIntDamageMultiplierLevels[] = {0.85f};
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
    // kData active_mres_reduction: 15.0f
    static constexpr float kActiveMresReductionLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kActiveMresReductionData = \
             {0x114A34E9u, 0x00000000u, { kActiveMresReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData reduction_duration: 4.0f
    static constexpr float kReductionDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kReductionDurationData = \
             {0x2389CEE3u, 0x00000000u, { kReductionDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData passive_cooldown: 4.0f
    static constexpr float kPassiveCooldownLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kPassiveCooldownData = \
             {0xDDCC5666u, 0x00000000u, { kPassiveCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData building_effectiveness_pct: 40.0f
    static constexpr float kBuildingEffectivenessPctLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBuildingEffectivenessPctData = \
             {0xDFC2E7E0u, 0x00000000u, { kBuildingEffectivenessPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DezunBloodrite — `item_dezun_bloodrite`.
    /// Target: CPassiveItem
class DezunBloodrite : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DezunBloodrite;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// health_pct: 25.0
    Special<dota::Percent> HealthPct() const noexcept { return Special<dota::Percent>{h_, &kHealthPctData}; }
    /// aoe_pct: 20.0
    Special<dota::Percent> AoePct() const noexcept { return Special<dota::Percent>{h_, &kAoePctData}; }
    // kData health_pct: 25.0f
    static constexpr float kHealthPctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kHealthPctData = \
             {0xA9749B57u, 0x00000000u, { kHealthPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aoe_pct: 20.0f
    static constexpr float kAoePctLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kAoePctData = \
             {0x4BFE7D4Cu, 0x00000000u, { kAoePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Diadem — `item_diadem`.
    /// Target: CPassiveItem
class Diadem : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Diadem;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 6.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    // kData bonus_all_stats: 6.0f
    static constexpr float kBonusAllStatsLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DiffusalBlade — `item_diffusal_blade`.
    /// Target: CTargetedUnitItem
class DiffusalBlade : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::DiffusalBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_agility: 15.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// feedback_mana_burn: 40.0
    Special<dota::Mana> FeedbackManaBurn() const noexcept { return Special<dota::Mana>{h_, &kFeedbackManaBurnData}; }
    /// purge_rate: 5.0
    Special<float> PurgeRate() const noexcept { return Special<float>{h_, &kPurgeRateData}; }
    /// purge_root_duration: 3.0
    Special<dota::Duration> PurgeRootDuration() const noexcept { return Special<dota::Duration>{h_, &kPurgeRootDurationData}; }
    /// purge_slow_duration: 4.0
    Special<dota::Duration> PurgeSlowDuration() const noexcept { return Special<dota::Duration>{h_, &kPurgeSlowDurationData}; }
    /// damage_per_burn: 1.0
    Special<float> DamagePerBurn() const noexcept { return Special<float>{h_, &kDamagePerBurnData}; }
    // kData bonus_agility: 15.0f
    static constexpr float kBonusAgilityLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData feedback_mana_burn: 40.0f
    static constexpr float kFeedbackManaBurnLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kFeedbackManaBurnData = \
             {0xF7BB48E8u, 0x00000000u, { kFeedbackManaBurnLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData purge_rate: 5.0f
    static constexpr float kPurgeRateLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kPurgeRateData = \
             {0xDB082C93u, 0x00000000u, { kPurgeRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData purge_root_duration: 3.0f
    static constexpr float kPurgeRootDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kPurgeRootDurationData = \
             {0x963AEF1Eu, 0x00000000u, { kPurgeRootDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData purge_slow_duration: 4.0f
    static constexpr float kPurgeSlowDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kPurgeSlowDurationData = \
             {0x831A51C9u, 0x00000000u, { kPurgeSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_per_burn: 1.0f
    static constexpr float kDamagePerBurnLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kDamagePerBurnData = \
             {0x6907E04Cu, 0x00000000u, { kDamagePerBurnLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DimensionalDoorway — `item_dimensional_doorway`.
    /// Target: CPassiveItem
class DimensionalDoorway : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DimensionalDoorway;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Disperser — `item_disperser`.
    /// Target: CTargetedUnitItem
class Disperser : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Disperser;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// bonus_agility: 40.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// feedback_mana_burn: 40.0
    Special<dota::Mana> FeedbackManaBurn() const noexcept { return Special<dota::Mana>{h_, &kFeedbackManaBurnData}; }
    /// purge_rate: 5.0
    Special<float> PurgeRate() const noexcept { return Special<float>{h_, &kPurgeRateData}; }
    /// purge_root_duration: 3.0
    Special<dota::Duration> PurgeRootDuration() const noexcept { return Special<dota::Duration>{h_, &kPurgeRootDurationData}; }
    /// damage_per_burn: 1.0
    Special<float> DamagePerBurn() const noexcept { return Special<float>{h_, &kDamagePerBurnData}; }
    /// enemy_effect_duration: 4.0
    Special<dota::Duration> EnemyEffectDuration() const noexcept { return Special<dota::Duration>{h_, &kEnemyEffectDurationData}; }
    /// ally_effect_duration: 4.0
    Special<dota::Duration> AllyEffectDuration() const noexcept { return Special<dota::Duration>{h_, &kAllyEffectDurationData}; }
    /// movement_speed_buff_rate: 4.0
    Special<float> MovementSpeedBuffRate() const noexcept { return Special<float>{h_, &kMovementSpeedBuffRateData}; }
    /// phase_movement_speed: 100.0
    Special<float> PhaseMovementSpeed() const noexcept { return Special<float>{h_, &kPhaseMovementSpeedData}; }
    /// slow_resist: 40.0
    Special<float> SlowResist() const noexcept { return Special<float>{h_, &kSlowResistData}; }
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 40.0f
    static constexpr float kBonusAgilityLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData feedback_mana_burn: 40.0f
    static constexpr float kFeedbackManaBurnLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kFeedbackManaBurnData = \
             {0xF7BB48E8u, 0x00000000u, { kFeedbackManaBurnLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData purge_rate: 5.0f
    static constexpr float kPurgeRateLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kPurgeRateData = \
             {0xDB082C93u, 0x00000000u, { kPurgeRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData purge_root_duration: 3.0f
    static constexpr float kPurgeRootDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kPurgeRootDurationData = \
             {0x963AEF1Eu, 0x00000000u, { kPurgeRootDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_per_burn: 1.0f
    static constexpr float kDamagePerBurnLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kDamagePerBurnData = \
             {0x6907E04Cu, 0x00000000u, { kDamagePerBurnLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData enemy_effect_duration: 4.0f
    static constexpr float kEnemyEffectDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kEnemyEffectDurationData = \
             {0xB084CE62u, 0x00000000u, { kEnemyEffectDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData ally_effect_duration: 4.0f
    static constexpr float kAllyEffectDurationLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kAllyEffectDurationData = \
             {0x8D64F4CEu, 0x00000000u, { kAllyEffectDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_buff_rate: 4.0f
    static constexpr float kMovementSpeedBuffRateLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kMovementSpeedBuffRateData = \
             {0x4711AEC3u, 0x00000000u, { kMovementSpeedBuffRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData phase_movement_speed: 100.0f
    static constexpr float kPhaseMovementSpeedLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kPhaseMovementSpeedData = \
             {0x115441A0u, 0x00000000u, { kPhaseMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_resist: 40.0f
    static constexpr float kSlowResistLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kSlowResistData = \
             {0x2DB94B77u, 0x00000000u, { kSlowResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DivineRegalia — `item_divine_regalia`.
    /// Target: CPassiveItem
class DivineRegalia : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DivineRegalia;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// outgoing_damage: 25.0
    Special<dota::Damage> OutgoingDamage() const noexcept { return Special<dota::Damage>{h_, &kOutgoingDamageData}; }
    // kData outgoing_damage: 25.0f
    static constexpr float kOutgoingDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kOutgoingDamageData = \
             {0xA34DD64Du, 0x00000000u, { kOutgoingDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DivineRegaliaBroken — `item_divine_regalia_broken`.
    /// Target: CPassiveItem
class DivineRegaliaBroken : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DivineRegaliaBroken;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DormantCurio — `item_dormant_curio`.
    /// Target: CPassiveItem
class DormantCurio : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DormantCurio;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// item_potency: 30.0
    Special<float> ItemPotency() const noexcept { return Special<float>{h_, &kItemPotencyData}; }
    // kData item_potency: 30.0f
    static constexpr float kItemPotencyLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kItemPotencyData = \
             {0x926F3C65u, 0x00000000u, { kItemPotencyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Doubloon — `item_doubloon`.
    /// Target: CToggleItem
class Doubloon : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Doubloon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CToggleItem;
    using Base::Base;
    /// conversion_pct: 30.0
    Special<dota::Percent> ConversionPct() const noexcept { return Special<dota::Percent>{h_, &kConversionPctData}; }
    /// bonus_health_regen: 0.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 0.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// regen_bonus_pct: 0.0
    Special<dota::Percent> RegenBonusPct() const noexcept { return Special<dota::Percent>{h_, &kRegenBonusPctData}; }
    // kData conversion_pct: 30.0f
    static constexpr float kConversionPctLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kConversionPctData = \
             {0x645D387Du, 0x00000000u, { kConversionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 0.0f
    static constexpr float kBonusHealthRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 0.0f
    static constexpr float kBonusManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData regen_bonus_pct: 0.0f
    static constexpr float kRegenBonusPctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kRegenBonusPctData = \
             {0x406AE672u, 0x00000000u, { kRegenBonusPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DragonLance — `item_dragon_lance`.
    /// Target: CPassiveItem
class DragonLance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DragonLance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 15.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_strength: 10.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// base_attack_range: 130.0
    Special<dota::Distance> BaseAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBaseAttackRangeData}; }
    /// base_attack_range_melee: 25.0
    Special<dota::Distance> BaseAttackRangeMelee() const noexcept { return Special<dota::Distance>{h_, &kBaseAttackRangeMeleeData}; }
    // kData bonus_agility: 15.0f
    static constexpr float kBonusAgilityLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 10.0f
    static constexpr float kBonusStrengthLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_attack_range: 130.0f
    static constexpr float kBaseAttackRangeLevels[] = {130.0f};
    static constexpr ::dota::SpecialData kBaseAttackRangeData = \
             {0x94DC13F3u, 0x00000000u, { kBaseAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_attack_range_melee: 25.0f
    static constexpr float kBaseAttackRangeMeleeLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBaseAttackRangeMeleeData = \
             {0x813496B0u, 0x00000000u, { kBaseAttackRangeMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DragonScale — `item_dragon_scale`.
    /// Target: CPassiveItem
class DragonScale : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DragonScale;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage_per_sec: 22.0
    Special<float> DamagePerSec() const noexcept { return Special<float>{h_, &kDamagePerSecData}; }
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData damage_per_sec: 22.0f
    static constexpr float kDamagePerSecLevels[] = {22.0f};
    static constexpr ::dota::SpecialData kDamagePerSecData = \
             {0xB682D846u, 0x00000000u, { kDamagePerSecLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// DuelistGloves — `item_duelist_gloves`.
    /// Target: CPassiveItem
class DuelistGloves : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DuelistGloves;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// radius: 1200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// bonus_attack_speed: 26.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData radius: 1200.0f
    static constexpr float kRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 26.0f
    static constexpr float kBonusAttackSpeedLevels[] = {26.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Dust — `item_dust`.
    /// Target: CNoTargetItem
class Dust : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Dust;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// radius: 1050.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// damage: 25.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// duration: 12.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// movespeed: -20.0
    Special<float> Movespeed() const noexcept { return Special<float>{h_, &kMovespeed_2Data}; }
    /// linger_duration: 8.0
    Special<dota::Duration> LingerDuration() const noexcept { return Special<dota::Duration>{h_, &kLingerDurationData}; }
    // kData radius: 1050.0f
    static constexpr float kRadiusLevels[] = {1050.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage: 25.0f
    static constexpr float kDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 12.0f
    static constexpr float kDurationLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed: -20.0f
    static constexpr float kMovespeed_2Levels[] = {-20.0f};
    static constexpr ::dota::SpecialData kMovespeed_2Data = \
             {0x9F49799Fu, 0x00000000u, { kMovespeed_2Levels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData linger_duration: 8.0f
    static constexpr float kLingerDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kLingerDurationData = \
             {0x3C250C27u, 0x00000000u, { kLingerDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Eagle — `item_eagle`.
    /// Target: CPassiveItem
class Eagle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Eagle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 25.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    // kData bonus_agility: 25.0f
    static constexpr float kBonusAgilityLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EchoSabre — `item_echo_sabre`.
    /// Target: CPassiveItem
class EchoSabre : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EchoSabre;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 20.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_strength: 15.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_mana_regen: 1.75
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// movement_slow: 100.0
    Special<float> MovementSlow() const noexcept { return Special<float>{h_, &kMovementSlowData}; }
    /// slow_duration: 0.8
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    // kData bonus_damage: 20.0f
    static constexpr float kBonusDamageLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 15.0f
    static constexpr float kBonusStrengthLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.75f
    static constexpr float kBonusManaRegenLevels[] = {1.75f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_slow: 100.0f
    static constexpr float kMovementSlowLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kMovementSlowData = \
             {0x2B8132F8u, 0x00000000u, { kMovementSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 0.8f
    static constexpr float kSlowDurationLevels[] = {0.8f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Elixer — `item_elixer`.
    /// Target: CTargetedUnitItem
class Elixer : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Elixer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// health: 500.0
    Special<dota::Health> Health() const noexcept { return Special<dota::Health>{h_, &kHealthData}; }
    /// mana: 250.0
    Special<dota::Mana> Mana() const noexcept { return Special<dota::Mana>{h_, &kManaData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData health: 500.0f
    static constexpr float kHealthLevels[] = {500.0f};
    static constexpr ::dota::SpecialData kHealthData = \
             {0x6B98ED8Fu, 0x00000000u, { kHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana: 250.0f
    static constexpr float kManaLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kManaData = \
             {0xD997830Au, 0x00000000u, { kManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ElvenTunic — `item_elven_tunic`.
    /// Target: CPassiveItem
class ElvenTunic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ElvenTunic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_speed: 26.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    /// evasion: 16.0
    Special<float> Evasion() const noexcept { return Special<float>{h_, &kEvasionData}; }
    /// movment: 7.0
    Special<float> Movment() const noexcept { return Special<float>{h_, &kMovmentData}; }
    // kData attack_speed: 26.0f
    static constexpr float kAttackSpeedLevels[] = {26.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData evasion: 16.0f
    static constexpr float kEvasionLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kEvasionData = \
             {0x51009780u, 0x00000000u, { kEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movment: 7.0f
    static constexpr float kMovmentLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kMovmentData = \
             {0xAC070381u, 0x00000000u, { kMovmentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnchantedMango — `item_enchanted_mango`.
    /// Target: CNoTargetItem
class EnchantedMango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::EnchantedMango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// replenish_amount: 100.0
    Special<float> ReplenishAmount() const noexcept { return Special<float>{h_, &kReplenishAmountData}; }
    /// hp_regen: 0.4
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    // kData replenish_amount: 100.0f
    static constexpr float kReplenishAmountLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kReplenishAmountData = \
             {0x1CDC8E8Eu, 0x00000000u, { kReplenishAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen: 0.4f
    static constexpr float kHpRegenLevels[] = {0.4f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnchantedQuiver — `item_enchanted_quiver`.
    /// Target: CPassiveItem
class EnchantedQuiver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnchantedQuiver;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_range: 0.0
    Special<dota::Distance> BonusAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBonusAttackRangeData}; }
    /// bonus_damage: 250.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// active_bonus_attack_range: 350.0
    Special<dota::Distance> ActiveBonusAttackRange() const noexcept { return Special<dota::Distance>{h_, &kActiveBonusAttackRangeData}; }
    // kData bonus_attack_range: 0.0f
    static constexpr float kBonusAttackRangeLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAttackRangeData = \
             {0x7457FB7Fu, 0x00000000u, { kBonusAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 250.0f
    static constexpr float kBonusDamageLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_bonus_attack_range: 350.0f
    static constexpr float kActiveBonusAttackRangeLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kActiveBonusAttackRangeData = \
             {0xCA07B9DEu, 0x00000000u, { kActiveBonusAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnergyBooster — `item_energy_booster`.
    /// Target: CPassiveItem
class EnergyBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnergyBooster;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 250.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    // kData bonus_mana: 250.0f
    static constexpr float kBonusManaLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementAlert — `item_enhancement_alert`.
    /// Target: CPassiveItem
class EnhancementAlert : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementAlert;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_speed: 8.0/18.0/28.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_night_vision: 0.0/150.0/200.0
    Special<float> BonusNightVision() const noexcept { return Special<float>{h_, &kBonusNightVisionData}; }
    /// bonus_attack_range: 0.0/0.0/80.0
    Special<dota::Distance> BonusAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBonusAttackRangeData}; }
    /// bonus_attack_range_melee: 0.0/0.0/40.0
    Special<dota::Distance> BonusAttackRangeMelee() const noexcept { return Special<dota::Distance>{h_, &kBonusAttackRangeMeleeData}; }
    // kData bonus_attack_speed: 8.0f/18.0f/28.0f
    static constexpr float kBonusAttackSpeedLevels[] = {8.0f, 18.0f, 28.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_night_vision: 0.0f/150.0f/200.0f
    static constexpr float kBonusNightVisionLevels[] = {0.0f, 150.0f, 200.0f};
    static constexpr ::dota::SpecialData kBonusNightVisionData = \
             {0xD1C6832Eu, 0x00000000u, { kBonusNightVisionLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_range: 0.0f/0.0f/80.0f
    static constexpr float kBonusAttackRangeLevels[] = {0.0f, 0.0f, 80.0f};
    static constexpr ::dota::SpecialData kBonusAttackRangeData = \
             {0x7457FB7Fu, 0x00000000u, { kBonusAttackRangeLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_range_melee: 0.0f/0.0f/40.0f
    static constexpr float kBonusAttackRangeMeleeLevels[] = {0.0f, 0.0f, 40.0f};
    static constexpr ::dota::SpecialData kBonusAttackRangeMeleeData = \
             {0x743BDABCu, 0x00000000u, { kBonusAttackRangeMeleeLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementAudacious — `item_enhancement_audacious`.
    /// Target: CPassiveItem
class EnhancementAudacious : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementAudacious;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_speed: 100.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    /// magic_damage: 80.0
    Special<dota::Damage> MagicDamage() const noexcept { return Special<dota::Damage>{h_, &kMagicDamageData}; }
    /// incoming_damage: 10.0
    Special<float> IncomingDamage() const noexcept { return Special<float>{h_, &kIncomingDamageData}; }
    // kData attack_speed: 100.0f
    static constexpr float kAttackSpeedLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_damage: 80.0f
    static constexpr float kMagicDamageLevels[] = {80.0f};
    static constexpr ::dota::SpecialData kMagicDamageData = \
             {0x801E99A4u, 0x00000000u, { kMagicDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData incoming_damage: 10.0f
    static constexpr float kIncomingDamageLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kIncomingDamageData = \
             {0x5420A48Fu, 0x00000000u, { kIncomingDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementBoundless — `item_enhancement_boundless`.
    /// Target: CPassiveItem
class EnhancementBoundless : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementBoundless;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_attack_range: 150.0
    Special<dota::Distance> BonusAttackRange() const noexcept { return Special<dota::Distance>{h_, &kBonusAttackRangeData}; }
    /// bonus_cast_range: 275.0
    Special<dota::Distance> BonusCastRange() const noexcept { return Special<dota::Distance>{h_, &kBonusCastRangeData}; }
    // kData bonus_attack_range: 150.0f
    static constexpr float kBonusAttackRangeLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kBonusAttackRangeData = \
             {0x7457FB7Fu, 0x00000000u, { kBonusAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_cast_range: 275.0f
    static constexpr float kBonusCastRangeLevels[] = {275.0f};
    static constexpr ::dota::SpecialData kBonusCastRangeData = \
             {0xABCBAB9Cu, 0x00000000u, { kBonusCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementBrawny — `item_enhancement_brawny`.
    /// Target: CPassiveItem
class EnhancementBrawny : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementBrawny;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// health_bonus: 110.0/170.0/230.0
    Special<dota::Health> HealthBonus() const noexcept { return Special<dota::Health>{h_, &kHealthBonusData}; }
    /// health_regen: 0.0/4.0/8.0
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// lifesteal: 0.0/0.0/16.0
    Special<float> Lifesteal() const noexcept { return Special<float>{h_, &kLifestealData}; }
    // kData health_bonus: 110.0f/170.0f/230.0f
    static constexpr float kHealthBonusLevels[] = {110.0f, 170.0f, 230.0f};
    static constexpr ::dota::SpecialData kHealthBonusData = \
             {0x190D9107u, 0x00000000u, { kHealthBonusLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_regen: 0.0f/4.0f/8.0f
    static constexpr float kHealthRegenLevels[] = {0.0f, 4.0f, 8.0f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal: 0.0f/0.0f/16.0f
    static constexpr float kLifestealLevels[] = {0.0f, 0.0f, 16.0f};
    static constexpr ::dota::SpecialData kLifestealData = \
             {0x5A55E652u, 0x00000000u, { kLifestealLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementCrude — `item_enhancement_crude`.
    /// Target: CPassiveItem
class EnhancementCrude : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementCrude;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// health_restoration: 10.0/15.0
    Special<float> HealthRestoration() const noexcept { return Special<float>{h_, &kHealthRestorationData}; }
    /// bat_reduce: 7.0/12.0
    Special<float> BatReduce() const noexcept { return Special<float>{h_, &kBatReduceData}; }
    /// intelligence_pct: -9.0
    Special<dota::Percent> IntelligencePct() const noexcept { return Special<dota::Percent>{h_, &kIntelligencePctData}; }
    // kData health_restoration: 10.0f/15.0f
    static constexpr float kHealthRestorationLevels[] = {10.0f, 15.0f};
    static constexpr ::dota::SpecialData kHealthRestorationData = \
             {0x2A406298u, 0x00000000u, { kHealthRestorationLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bat_reduce: 7.0f/12.0f
    static constexpr float kBatReduceLevels[] = {7.0f, 12.0f};
    static constexpr ::dota::SpecialData kBatReduceData = \
             {0xC64297B7u, 0x00000000u, { kBatReduceLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData intelligence_pct: -9.0f
    static constexpr float kIntelligencePctLevels[] = {-9.0f};
    static constexpr ::dota::SpecialData kIntelligencePctData = \
             {0xF1A6BC62u, 0x00000000u, { kIntelligencePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementFeverish — `item_enhancement_feverish`.
    /// Target: CPassiveItem
class EnhancementFeverish : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementFeverish;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// cooldown_reduction: 15.0
    Special<dota::Duration> CooldownReduction() const noexcept { return Special<dota::Duration>{h_, &kCooldownReductionData}; }
    /// max_mana: 20.0
    Special<float> MaxMana() const noexcept { return Special<float>{h_, &kMaxManaData}; }
    // kData cooldown_reduction: 15.0f
    static constexpr float kCooldownReductionLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kCooldownReductionData = \
             {0x993A4A22u, 0x00000000u, { kCooldownReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_mana: 20.0f
    static constexpr float kMaxManaLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kMaxManaData = \
             {0x4A25BC2Du, 0x00000000u, { kMaxManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementFleetfooted — `item_enhancement_fleetfooted`.
    /// Target: CPassiveItem
class EnhancementFleetfooted : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementFleetfooted;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// movespeed: 115.0
    Special<float> Movespeed() const noexcept { return Special<float>{h_, &kMovespeed_2Data}; }
    // kData movespeed: 115.0f
    static constexpr float kMovespeed_2Levels[] = {115.0f};
    static constexpr ::dota::SpecialData kMovespeed_2Data = \
             {0x9F49799Fu, 0x00000000u, { kMovespeed_2Levels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementGreedy — `item_enhancement_greedy`.
    /// Target: CPassiveItem
class EnhancementGreedy : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementGreedy;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_gpm: 80.0
    Special<float> BonusGpm() const noexcept { return Special<float>{h_, &kBonusGpmData}; }
    /// bonus_mana: 200.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_damage: -70.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_gpm: 80.0f
    static constexpr float kBonusGpmLevels[] = {80.0f};
    static constexpr ::dota::SpecialData kBonusGpmData = \
             {0x933566B1u, 0x00000000u, { kBonusGpmLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 200.0f
    static constexpr float kBonusManaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: -70.0f
    static constexpr float kBonusDamageLevels[] = {-70.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementKeenEyed — `item_enhancement_keen_eyed`.
    /// Target: CPassiveItem
class EnhancementKeenEyed : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementKeenEyed;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// cast_range_bonus: 100.0/120.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    /// bonus_mana_regen: 1.0/2.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// mana_reduction_pct: 10.0/14.0
    Special<dota::Percent> ManaReductionPct() const noexcept { return Special<dota::Percent>{h_, &kManaReductionPctData}; }
    // kData cast_range_bonus: 100.0f/120.0f
    static constexpr float kCastRangeBonusLevels[] = {100.0f, 120.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.0f/2.0f
    static constexpr float kBonusManaRegenLevels[] = {1.0f, 2.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_reduction_pct: 10.0f/14.0f
    static constexpr float kManaReductionPctLevels[] = {10.0f, 14.0f};
    static constexpr ::dota::SpecialData kManaReductionPctData = \
             {0x638619A8u, 0x00000000u, { kManaReductionPctLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementMystical — `item_enhancement_mystical`.
    /// Target: CPassiveItem
class EnhancementMystical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementMystical;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// mana_regen: 0.8/2.0/3.2
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// magic_res: 0.0/12.0/15.0
    Special<float> MagicRes() const noexcept { return Special<float>{h_, &kMagicResData}; }
    /// manacost_reduction: 0.0/0.0/15.0
    Special<float> ManacostReduction() const noexcept { return Special<float>{h_, &kManacostReductionData}; }
    // kData mana_regen: 0.8f/2.0f/3.2f
    static constexpr float kManaRegenLevels[] = {0.8f, 2.0f, 3.2f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_res: 0.0f/12.0f/15.0f
    static constexpr float kMagicResLevels[] = {0.0f, 12.0f, 15.0f};
    static constexpr ::dota::SpecialData kMagicResData = \
             {0xAFF7E70Du, 0x00000000u, { kMagicResLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData manacost_reduction: 0.0f/0.0f/15.0f
    static constexpr float kManacostReductionLevels[] = {0.0f, 0.0f, 15.0f};
    static constexpr ::dota::SpecialData kManacostReductionData = \
             {0xA9545665u, 0x00000000u, { kManacostReductionLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementQuickened — `item_enhancement_quickened`.
    /// Target: CPassiveItem
class EnhancementQuickened : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementQuickened;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// movement_speed: 14.0/22.0/30.0
    Special<float> MovementSpeed() const noexcept { return Special<float>{h_, &kMovementSpeedData}; }
    /// max_mana: 0.0/130.0/200.0
    Special<float> MaxMana() const noexcept { return Special<float>{h_, &kMaxManaData}; }
    /// evasion: 0.0/0.0/15.0
    Special<float> Evasion() const noexcept { return Special<float>{h_, &kEvasionData}; }
    // kData movement_speed: 14.0f/22.0f/30.0f
    static constexpr float kMovementSpeedLevels[] = {14.0f, 22.0f, 30.0f};
    static constexpr ::dota::SpecialData kMovementSpeedData = \
             {0x1F1A79C0u, 0x00000000u, { kMovementSpeedLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_mana: 0.0f/130.0f/200.0f
    static constexpr float kMaxManaLevels[] = {0.0f, 130.0f, 200.0f};
    static constexpr ::dota::SpecialData kMaxManaData = \
             {0x4A25BC2Du, 0x00000000u, { kMaxManaLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData evasion: 0.0f/0.0f/15.0f
    static constexpr float kEvasionLevels[] = {0.0f, 0.0f, 15.0f};
    static constexpr ::dota::SpecialData kEvasionData = \
             {0x51009780u, 0x00000000u, { kEvasionLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementTimeless — `item_enhancement_timeless`.
    /// Target: CPassiveItem
class EnhancementTimeless : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTimeless;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// debuff_amp: 15.0
    Special<float> DebuffAmp() const noexcept { return Special<float>{h_, &kDebuffAmpData}; }
    /// spell_amp: 10.0
    Special<float> SpellAmp() const noexcept { return Special<float>{h_, &kSpellAmpData}; }
    // kData debuff_amp: 15.0f
    static constexpr float kDebuffAmpLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kDebuffAmpData = \
             {0x26923BB6u, 0x00000000u, { kDebuffAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_amp: 10.0f
    static constexpr float kSpellAmpLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kSpellAmpData = \
             {0x70D53AE4u, 0x00000000u, { kSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementTitanic — `item_enhancement_titanic`.
    /// Target: CPassiveItem
class EnhancementTitanic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTitanic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// base_attack_damage: 10.0/15.0
    Special<dota::Damage> BaseAttackDamage() const noexcept { return Special<dota::Damage>{h_, &kBaseAttackDamageData}; }
    /// status_resistance: 11.0/13.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    /// attack_speed: -9.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    // kData base_attack_damage: 10.0f/15.0f
    static constexpr float kBaseAttackDamageLevels[] = {10.0f, 15.0f};
    static constexpr ::dota::SpecialData kBaseAttackDamageData = \
             {0x19D0A123u, 0x00000000u, { kBaseAttackDamageLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 11.0f/13.0f
    static constexpr float kStatusResistanceLevels[] = {11.0f, 13.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_speed: -9.0f
    static constexpr float kAttackSpeedLevels[] = {-9.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementVampiric — `item_enhancement_vampiric`.
    /// Target: CPassiveItem
class EnhancementVampiric : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementVampiric;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_lifesteal: 30.0
    Special<float> AttackLifesteal() const noexcept { return Special<float>{h_, &kAttackLifestealData}; }
    /// spell_lifesteal: 20.0
    Special<float> SpellLifesteal() const noexcept { return Special<float>{h_, &kSpellLifestealData}; }
    /// bonus_night_vision: 300.0
    Special<float> BonusNightVision() const noexcept { return Special<float>{h_, &kBonusNightVisionData}; }
    // kData attack_lifesteal: 30.0f
    static constexpr float kAttackLifestealLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kAttackLifestealData = \
             {0x196D6A0Fu, 0x00000000u, { kAttackLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData spell_lifesteal: 20.0f
    static constexpr float kSpellLifestealLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kSpellLifestealData = \
             {0xADFEBF43u, 0x00000000u, { kSpellLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_night_vision: 300.0f
    static constexpr float kBonusNightVisionLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kBonusNightVisionData = \
             {0xD1C6832Eu, 0x00000000u, { kBonusNightVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementVast — `item_enhancement_vast`.
    /// Target: CPassiveItem
class EnhancementVast : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementVast;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_range: 60.0/90.0/120.0
    Special<dota::Distance> AttackRange() const noexcept { return Special<dota::Distance>{h_, &kAttackRangeData}; }
    /// bonus_damage: 6.0/10.0/14.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData attack_range: 60.0f/90.0f/120.0f
    static constexpr float kAttackRangeLevels[] = {60.0f, 90.0f, 120.0f};
    static constexpr ::dota::SpecialData kAttackRangeData = \
             {0x0B1B9033u, 0x00000000u, { kAttackRangeLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 6.0f/10.0f/14.0f
    static constexpr float kBonusDamageLevels[] = {6.0f, 10.0f, 14.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementWise — `item_enhancement_wise`.
    /// Target: CPassiveItem
class EnhancementWise : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementWise;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_xpm: 1000.0
    Special<float> BonusXpm() const noexcept { return Special<float>{h_, &kBonusXpmData}; }
    /// max_mana_pct: 15.0
    Special<dota::Percent> MaxManaPct() const noexcept { return Special<dota::Percent>{h_, &kMaxManaPctData}; }
    // kData bonus_xpm: 1000.0f
    static constexpr float kBonusXpmLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kBonusXpmData = \
             {0xC278EFF4u, 0x00000000u, { kBonusXpmLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_mana_pct: 15.0f
    static constexpr float kMaxManaPctLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kMaxManaPctData = \
             {0x419AAC15u, 0x00000000u, { kMaxManaPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EssenceDistiller — `item_essence_distiller`.
    /// Target: CTargetedPointOrUnitItem
class EssenceDistiller : public CTargetedPointOrUnitItem {
public:
    static constexpr ItemId kId = ItemId::EssenceDistiller;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointOrUnitItem;
    using Base::Base;
    /// mana_regen: 1.5
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// bonus_all_stats: 3.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_mana: 150.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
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
    /// ground_duration: 15.0
    Special<dota::Duration> GroundDuration() const noexcept { return Special<dota::Duration>{h_, &kGroundDurationData}; }
    /// latch_range: 450.0
    Special<dota::Distance> LatchRange() const noexcept { return Special<dota::Distance>{h_, &kLatchRangeData}; }
    /// latch_vision: 450.0
    Special<float> LatchVision() const noexcept { return Special<float>{h_, &kLatchVisionData}; }
    /// linger_after_latch_duration: 0.5
    Special<dota::Duration> LingerAfterLatchDuration() const noexcept { return Special<dota::Duration>{h_, &kLingerAfterLatchDurationData}; }
    // kData mana_regen: 1.5f
    static constexpr float kManaRegenLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_all_stats: 3.0f
    static constexpr float kBonusAllStatsLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 150.0f
    static constexpr float kBonusManaLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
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
    // kData ground_duration: 15.0f
    static constexpr float kGroundDurationLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kGroundDurationData = \
             {0xBC4DC567u, 0x00000000u, { kGroundDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData latch_range: 450.0f
    static constexpr float kLatchRangeLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kLatchRangeData = \
             {0xAE710933u, 0x00000000u, { kLatchRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData latch_vision: 450.0f
    static constexpr float kLatchVisionLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kLatchVisionData = \
             {0x398EAE7Eu, 0x00000000u, { kLatchVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData linger_after_latch_duration: 0.5f
    static constexpr float kLingerAfterLatchDurationLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kLingerAfterLatchDurationData = \
             {0xD36A24B7u, 0x00000000u, { kLingerAfterLatchDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EssenceRing — `item_essence_ring`.
    /// Target: CNoTargetItem
class EssenceRing : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::EssenceRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// health_gain: 240.0
    Special<dota::Health> HealthGain() const noexcept { return Special<dota::Health>{h_, &kHealthGainData}; }
    /// bonus_int: 0.0
    Special<float> BonusInt() const noexcept { return Special<float>{h_, &kBonusIntData}; }
    /// mp_regen: 0.0
    Special<float> MpRegen() const noexcept { return Special<float>{h_, &kMpRegenData}; }
    /// health_gain_duration: 14.0
    Special<dota::Duration> HealthGainDuration() const noexcept { return Special<dota::Duration>{h_, &kHealthGainDurationData}; }
    // kData health_gain: 240.0f
    static constexpr float kHealthGainLevels[] = {240.0f};
    static constexpr ::dota::SpecialData kHealthGainData = \
             {0xA8ED4A73u, 0x00000000u, { kHealthGainLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_int: 0.0f
    static constexpr float kBonusIntLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntData = \
             {0x738697A2u, 0x00000000u, { kBonusIntLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mp_regen: 0.0f
    static constexpr float kMpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMpRegenData = \
             {0x6537E69Au, 0x00000000u, { kMpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_gain_duration: 14.0f
    static constexpr float kHealthGainDurationLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kHealthGainDurationData = \
             {0x4CC9016Cu, 0x00000000u, { kHealthGainDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EternalShroud — `item_eternal_shroud`.
    /// Target: CPassiveItem
class EternalShroud : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EternalShroud;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_spell_resist: 20.0
    Special<float> BonusSpellResist() const noexcept { return Special<float>{h_, &kBonusSpellResistData}; }
    /// bonus_strength: 10.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_health: 250.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// stack_threshold: 300.0
    Special<float> StackThreshold() const noexcept { return Special<float>{h_, &kStackThresholdData}; }
    /// stack_duration: 5.0
    Special<dota::Duration> StackDuration() const noexcept { return Special<dota::Duration>{h_, &kStackDurationData}; }
    /// stack_resist: 3.5
    Special<float> StackResist() const noexcept { return Special<float>{h_, &kStackResistData}; }
    /// mana_restore_pct: 25.0
    Special<dota::Percent> ManaRestorePct() const noexcept { return Special<dota::Percent>{h_, &kManaRestorePctData}; }
    /// max_stacks: 6.0
    Special<float> MaxStacks() const noexcept { return Special<float>{h_, &kMaxStacksData}; }
    // kData bonus_spell_resist: 20.0f
    static constexpr float kBonusSpellResistLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusSpellResistData = \
             {0xBE841B34u, 0x00000000u, { kBonusSpellResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 10.0f
    static constexpr float kBonusStrengthLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 250.0f
    static constexpr float kBonusHealthLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_threshold: 300.0f
    static constexpr float kStackThresholdLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kStackThresholdData = \
             {0x90036F93u, 0x00000000u, { kStackThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_duration: 5.0f
    static constexpr float kStackDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kStackDurationData = \
             {0x9C937840u, 0x00000000u, { kStackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_resist: 3.5f
    static constexpr float kStackResistLevels[] = {3.5f};
    static constexpr ::dota::SpecialData kStackResistData = \
             {0xE0295962u, 0x00000000u, { kStackResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_restore_pct: 25.0f
    static constexpr float kManaRestorePctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kManaRestorePctData = \
             {0xE914312Fu, 0x00000000u, { kManaRestorePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_stacks: 6.0f
    static constexpr float kMaxStacksLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kMaxStacksData = \
             {0xAC040483u, 0x00000000u, { kMaxStacksLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ExMachina — `item_ex_machina`.
    /// Target: CNoTargetItem
class ExMachina : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ExMachina;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// EyeOfTheVizier — `item_eye_of_the_vizier`.
    /// Target: CPassiveItem
class EyeOfTheVizier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EyeOfTheVizier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// cast_range_bonus: 125.0/135.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    /// bonus_mana_regen: 1.0/1.5
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// mana_reduction_pct: 15.0
    Special<dota::Percent> ManaReductionPct() const noexcept { return Special<dota::Percent>{h_, &kManaReductionPctData}; }
    // kData cast_range_bonus: 125.0f/135.0f
    static constexpr float kCastRangeBonusLevels[] = {125.0f, 135.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.0f/1.5f
    static constexpr float kBonusManaRegenLevels[] = {1.0f, 1.5f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_reduction_pct: 15.0f
    static constexpr float kManaReductionPctLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kManaReductionPctData = \
             {0x638619A8u, 0x00000000u, { kManaReductionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FadedBroach — `item_faded_broach`.
    /// Target: CPassiveItem
class FadedBroach : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FadedBroach;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 150.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_movement_speed: 15.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    // kData bonus_mana: 150.0f
    static constexpr float kBonusManaLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 15.0f
    static constexpr float kBonusMovementSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FaerieFire — `item_faerie_fire`.
    /// Target: CNoTargetItem
class FaerieFire : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FaerieFire;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// hp_restore: 85.0
    Special<dota::Health> HpRestore() const noexcept { return Special<dota::Health>{h_, &kHpRestoreData}; }
    /// bonus_damage: 2.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData hp_restore: 85.0f
    static constexpr float kHpRestoreLevels[] = {85.0f};
    static constexpr ::dota::SpecialData kHpRestoreData = \
             {0x15FB3C1Cu, 0x00000000u, { kHpRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 2.0f
    static constexpr float kBonusDamageLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FalconBlade — `item_falcon_blade`.
    /// Target: CPassiveItem
class FalconBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FalconBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 200.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana_regen: 1.8
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_damage: 14.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_health: 200.0f
    static constexpr float kBonusHealthLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.8f
    static constexpr float kBonusManaRegenLevels[] = {1.8f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 14.0f
    static constexpr float kBonusDamageLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FallenSky — `item_fallen_sky`.
    /// Target: CTargetedPointItem
class FallenSky : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::FallenSky;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// impact_radius: 315.0
    Special<dota::Distance> ImpactRadius() const noexcept { return Special<dota::Distance>{h_, &kImpactRadiusData}; }
    /// impact_damage_units: 150.0
    Special<dota::Damage> ImpactDamageUnits() const noexcept { return Special<dota::Damage>{h_, &kImpactDamageUnitsData}; }
    /// impact_damage_buildings: 110.0
    Special<dota::Damage> ImpactDamageBuildings() const noexcept { return Special<dota::Damage>{h_, &kImpactDamageBuildingsData}; }
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_intellect: 0.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_health_regen: 0.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 0.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// burn_dps_buildings: 60.0
    Special<float> BurnDpsBuildings() const noexcept { return Special<float>{h_, &kBurnDpsBuildingsData}; }
    /// burn_dps_units: 60.0
    Special<float> BurnDpsUnits() const noexcept { return Special<float>{h_, &kBurnDpsUnitsData}; }
    /// burn_duration: 6.0
    Special<dota::Duration> BurnDuration() const noexcept { return Special<dota::Duration>{h_, &kBurnDurationData}; }
    /// burn_interval: 1.0
    Special<dota::Duration> BurnInterval() const noexcept { return Special<dota::Duration>{h_, &kBurnIntervalData}; }
    /// land_time: 1.0
    Special<dota::Duration> LandTime() const noexcept { return Special<dota::Duration>{h_, &kLandTimeData}; }
    /// max_duration: 2.5
    Special<dota::Duration> MaxDuration() const noexcept { return Special<dota::Duration>{h_, &kMaxDurationData}; }
    /// blink_damage_cooldown: 3.0
    Special<dota::Duration> BlinkDamageCooldown() const noexcept { return Special<dota::Duration>{h_, &kBlinkDamageCooldownData}; }
    // kData impact_radius: 315.0f
    static constexpr float kImpactRadiusLevels[] = {315.0f};
    static constexpr ::dota::SpecialData kImpactRadiusData = \
             {0xD3B518EEu, 0x00000000u, { kImpactRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_damage_units: 150.0f
    static constexpr float kImpactDamageUnitsLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kImpactDamageUnitsData = \
             {0x1B73C1E5u, 0x00000000u, { kImpactDamageUnitsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData impact_damage_buildings: 110.0f
    static constexpr float kImpactDamageBuildingsLevels[] = {110.0f};
    static constexpr ::dota::SpecialData kImpactDamageBuildingsData = \
             {0xE0E7003Fu, 0x00000000u, { kImpactDamageBuildingsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 0.0f
    static constexpr float kBonusIntellectLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 0.0f
    static constexpr float kBonusHealthRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 0.0f
    static constexpr float kBonusManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_dps_buildings: 60.0f
    static constexpr float kBurnDpsBuildingsLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBurnDpsBuildingsData = \
             {0x75AF70BCu, 0x00000000u, { kBurnDpsBuildingsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_dps_units: 60.0f
    static constexpr float kBurnDpsUnitsLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBurnDpsUnitsData = \
             {0x00A1274Eu, 0x00000000u, { kBurnDpsUnitsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_duration: 6.0f
    static constexpr float kBurnDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBurnDurationData = \
             {0x8EB7B88Du, 0x00000000u, { kBurnDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_interval: 1.0f
    static constexpr float kBurnIntervalLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBurnIntervalData = \
             {0x2DF440F8u, 0x00000000u, { kBurnIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData land_time: 1.0f
    static constexpr float kLandTimeLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kLandTimeData = \
             {0xF2351A30u, 0x00000000u, { kLandTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_duration: 2.5f
    static constexpr float kMaxDurationLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kMaxDurationData = \
             {0xDD212BCEu, 0x00000000u, { kMaxDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blink_damage_cooldown: 3.0f
    static constexpr float kBlinkDamageCooldownLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBlinkDamageCooldownData = \
             {0x3A857681u, 0x00000000u, { kBlinkDamageCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Famango — `item_famango`.
    /// Target: CNoTargetItem
class Famango : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Famango;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// replenish_amount: 125.0
    Special<float> ReplenishAmount() const noexcept { return Special<float>{h_, &kReplenishAmountData}; }
    // kData replenish_amount: 125.0f
    static constexpr float kReplenishAmountLevels[] = {125.0f};
    static constexpr ::dota::SpecialData kReplenishAmountData = \
             {0x1CDC8E8Eu, 0x00000000u, { kReplenishAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Flask — `item_flask`.
    /// Target: CTargetedUnitItem
class Flask : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Flask;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// health_regen: 30.0
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// buff_duration: 13.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    /// break_on_hero_damage: 1.0
    Special<dota::Damage> BreakOnHeroDamage() const noexcept { return Special<dota::Damage>{h_, &kBreakOnHeroDamageData}; }
    // kData health_regen: 30.0f
    static constexpr float kHealthRegenLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_duration: 13.0f
    static constexpr float kShieldDurationLevels[] = {13.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData break_on_hero_damage: 1.0f
    static constexpr float kBreakOnHeroDamageLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBreakOnHeroDamageData = \
             {0x0D663747u, 0x00000000u, { kBreakOnHeroDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FlayersBota — `item_flayers_bota`.
    /// Target: CNoTargetItem
class FlayersBota : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FlayersBota;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// duration: 9.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// base_damage: 15.0
    Special<dota::Damage> BaseDamage() const noexcept { return Special<dota::Damage>{h_, &kBaseDamageData}; }
    /// attack_speed: 30.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    /// death_radius: 1500.0
    Special<dota::Distance> DeathRadius() const noexcept { return Special<dota::Distance>{h_, &kDeathRadiusData}; }
    // kData duration: 9.0f
    static constexpr float kDurationLevels[] = {9.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_damage: 15.0f
    static constexpr float kBaseDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBaseDamageData = \
             {0x0AC5F700u, 0x00000000u, { kBaseDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_speed: 30.0f
    static constexpr float kAttackSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData death_radius: 1500.0f
    static constexpr float kDeathRadiusLevels[] = {1500.0f};
    static constexpr ::dota::SpecialData kDeathRadiusData = \
             {0xD318E694u, 0x00000000u, { kDeathRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Flicker — `item_flicker`.
    /// Target: CNoTargetItem
class Flicker : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Flicker;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// max_range: 600.0
    Special<dota::Distance> MaxRange() const noexcept { return Special<dota::Distance>{h_, &kMaxRangeData}; }
    /// min_range: 200.0
    Special<dota::Distance> MinRange() const noexcept { return Special<dota::Distance>{h_, &kMinRangeData}; }
    /// bonus_movement_speed: 0.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    // kData max_range: 600.0f
    static constexpr float kMaxRangeLevels[] = {600.0f};
    static constexpr ::dota::SpecialData kMaxRangeData = \
             {0xE67D713Fu, 0x00000000u, { kMaxRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData min_range: 200.0f
    static constexpr float kMinRangeLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kMinRangeData = \
             {0x09C8558Du, 0x00000000u, { kMinRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 0.0f
    static constexpr float kBonusMovementSpeedLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FluffyHat — `item_fluffy_hat`.
    /// Target: CPassiveItem
class FluffyHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FluffyHat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 125.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    // kData bonus_health: 125.0f
    static constexpr float kBonusHealthLevels[] = {125.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FlyingCourier — `item_flying_courier`.
    /// Target: CNoTargetItem
class FlyingCourier : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::FlyingCourier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
};

    /// ForagersHealth — `item_foragers_health`.
    /// Target: CTargetedUnitItem
class ForagersHealth : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ForagersHealth;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// buff_duration: 10.0
    Special<dota::Duration> BuffDuration() const noexcept { return Special<dota::Duration>{h_, &kShieldDurationData}; }
    /// health_regen_pct: 1.0
    Special<dota::Percent> HealthRegenPct() const noexcept { return Special<dota::Percent>{h_, &kHealthRegenPctData}; }
    /// break_on_hero_damage: 1.0
    Special<dota::Damage> BreakOnHeroDamage() const noexcept { return Special<dota::Damage>{h_, &kBreakOnHeroDamageData}; }
    /// bonus_damage: 2.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData buff_duration: 10.0f
    static constexpr float kShieldDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kShieldDurationData = \
             {0xEA2CC6A9u, 0x00000000u, { kShieldDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_regen_pct: 1.0f
    static constexpr float kHealthRegenPctLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kHealthRegenPctData = \
             {0x4219CEF1u, 0x00000000u, { kHealthRegenPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData break_on_hero_damage: 1.0f
    static constexpr float kBreakOnHeroDamageLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBreakOnHeroDamageData = \
             {0x0D663747u, 0x00000000u, { kBreakOnHeroDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 2.0f
    static constexpr float kBonusDamageLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ForagersMana — `item_foragers_mana`.
    /// Target: CNoTargetItem
class ForagersMana : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ForagersMana;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_int: 2.0
    Special<float> BonusInt() const noexcept { return Special<float>{h_, &kBonusIntData}; }
    /// replenish_amount: 50.0
    Special<float> ReplenishAmount() const noexcept { return Special<float>{h_, &kReplenishAmountData}; }
    /// mana_pct: 5.0
    Special<dota::Percent> ManaPct() const noexcept { return Special<dota::Percent>{h_, &kManaPctData}; }
    // kData bonus_int: 2.0f
    static constexpr float kBonusIntLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusIntData = \
             {0x738697A2u, 0x00000000u, { kBonusIntLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData replenish_amount: 50.0f
    static constexpr float kReplenishAmountLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kReplenishAmountData = \
             {0x1CDC8E8Eu, 0x00000000u, { kReplenishAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_pct: 5.0f
    static constexpr float kManaPctLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kManaPctData = \
             {0xCAE4239Au, 0x00000000u, { kManaPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ForagersStats — `item_foragers_stats`.
    /// Target: CNoTargetItem
class ForagersStats : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ForagersStats;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_stat: 1.0
    Special<float> BonusStat() const noexcept { return Special<float>{h_, &kBonusStatData}; }
    /// bonus_stat_uni: 0.4
    Special<float> BonusStatUni() const noexcept { return Special<float>{h_, &kBonusStatUniData}; }
    // kData bonus_stat: 1.0f
    static constexpr float kBonusStatLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBonusStatData = \
             {0xDC16E923u, 0x00000000u, { kBonusStatLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_stat_uni: 0.4f
    static constexpr float kBonusStatUniLevels[] = {0.4f};
    static constexpr ::dota::SpecialData kBonusStatUniData = \
             {0x76CC3D2Au, 0x00000000u, { kBonusStatUniLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ForceBoots — `item_force_boots`.
    /// Target: CTargetedUnitItem
class ForceBoots : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ForceBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_movement_speed: 115.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// push_length: 750.0
    Special<dota::Distance> PushLength() const noexcept { return Special<dota::Distance>{h_, &kPushLengthData}; }
    /// push_duration: 0.5
    Special<dota::Duration> PushDuration() const noexcept { return Special<dota::Duration>{h_, &kPushDurationData}; }
    /// hp_regen: 30.0
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    // kData bonus_movement_speed: 115.0f
    static constexpr float kBonusMovementSpeedLevels[] = {115.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_length: 750.0f
    static constexpr float kPushLengthLevels[] = {750.0f};
    static constexpr ::dota::SpecialData kPushLengthData = \
             {0xA5C4F3B2u, 0x00000000u, { kPushLengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_duration: 0.5f
    static constexpr float kPushDurationLevels[] = {0.5f};
    static constexpr ::dota::SpecialData kPushDurationData = \
             {0xE36BB58Au, 0x00000000u, { kPushDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen: 30.0f
    static constexpr float kHpRegenLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ForceField — `item_force_field`.
    /// Target: CNoTargetItem
class ForceField : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::ForceField;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_aoe_radius: 1200.0
    Special<dota::Distance> BonusAoeRadius() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeRadiusData}; }
    /// bonus_aoe_armor: 4.0
    Special<float> BonusAoeArmor() const noexcept { return Special<float>{h_, &kBonusAoeArmorData}; }
    /// self_armor: 0.0
    Special<float> SelfArmor() const noexcept { return Special<float>{h_, &kSelfArmorData}; }
    /// self_mres: 0.0
    Special<float> SelfMres() const noexcept { return Special<float>{h_, &kSelfMresData}; }
    /// bonus_aoe_mres: 8.0
    Special<dota::Distance> BonusAoeMres() const noexcept { return Special<dota::Distance>{h_, &kBonusAoeMresData}; }
    /// active_reflection_pct: 25.0
    Special<dota::Percent> ActiveReflectionPct() const noexcept { return Special<dota::Percent>{h_, &kActiveReflectionPctData}; }
    // kData bonus_aoe_radius: 1200.0f
    static constexpr float kBonusAoeRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kBonusAoeRadiusData = \
             {0x8503A563u, 0x00000000u, { kBonusAoeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe_armor: 4.0f
    static constexpr float kBonusAoeArmorLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusAoeArmorData = \
             {0x01F9D5C4u, 0x00000000u, { kBonusAoeArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData self_armor: 0.0f
    static constexpr float kSelfArmorLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kSelfArmorData = \
             {0x8A30276Fu, 0x00000000u, { kSelfArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData self_mres: 0.0f
    static constexpr float kSelfMresLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kSelfMresData = \
             {0x8A8740AFu, 0x00000000u, { kSelfMresLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_aoe_mres: 8.0f
    static constexpr float kBonusAoeMresLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusAoeMresData = \
             {0x2AEDCB46u, 0x00000000u, { kBonusAoeMresLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData active_reflection_pct: 25.0f
    static constexpr float kActiveReflectionPctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kActiveReflectionPctData = \
             {0x7914AD35u, 0x00000000u, { kActiveReflectionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// FortitudeRing — `item_fortitude_ring`.
    /// Target: CPassiveItem
class FortitudeRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::FortitudeRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// FusionRune — `item_fusion_rune`.
    /// Target: CTargetedUnitItem
class FusionRune : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::FusionRune;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// duration: 50.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData duration: 50.0f
    static constexpr float kDurationLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GaleGuard — `item_gale_guard`.
    /// Target: CNoTargetItem
class GaleGuard : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::GaleGuard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// barrier_duration: 10.0
    Special<dota::Duration> BarrierDuration() const noexcept { return Special<dota::Duration>{h_, &kBarrierDurationData}; }
    /// barrier_amount: 225.0
    Special<float> BarrierAmount() const noexcept { return Special<float>{h_, &kBarrierAmountData}; }
    /// barrier_pct: 75.0
    Special<dota::Percent> BarrierPct() const noexcept { return Special<dota::Percent>{h_, &kBarrierPctData}; }
    /// slow_resist: 50.0
    Special<float> SlowResist() const noexcept { return Special<float>{h_, &kSlowResistData}; }
    // kData barrier_duration: 10.0f
    static constexpr float kBarrierDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBarrierDurationData = \
             {0x4A45A125u, 0x00000000u, { kBarrierDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_amount: 225.0f
    static constexpr float kBarrierAmountLevels[] = {225.0f};
    static constexpr ::dota::SpecialData kBarrierAmountData = \
             {0x3E634F21u, 0x00000000u, { kBarrierAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData barrier_pct: 75.0f
    static constexpr float kBarrierPctLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kBarrierPctData = \
             {0xBCC18168u, 0x00000000u, { kBarrierPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_resist: 50.0f
    static constexpr float kSlowResistLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kSlowResistData = \
             {0x2DB94B77u, 0x00000000u, { kSlowResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Gauntlets — `item_gauntlets`.
    /// Target: CPassiveItem
class Gauntlets : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Gauntlets;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 3.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    // kData bonus_strength: 3.0f
    static constexpr float kBonusStrengthLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};


} // namespace dota::items
