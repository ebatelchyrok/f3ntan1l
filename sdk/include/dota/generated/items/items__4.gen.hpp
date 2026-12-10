#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// NetherShawl — `item_nether_shawl`.
    /// Target: CPassiveItem
class NetherShawl : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NetherShawl;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_magic_resistance: 20.0
    Special<float> BonusMagicResistance() const noexcept { return Special<float>{h_, &kBonusMagicResistanceData}; }
    /// bonus_spell_amp: 6.0
    Special<float> BonusSpellAmp() const noexcept { return Special<float>{h_, &kBonusSpellAmpData}; }
    // kData bonus_magic_resistance: 20.0f
    static constexpr float kBonusMagicResistanceLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusMagicResistanceData = \
             {0xBBCE09F8u, 0x00000000u, { kBonusMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_amp: 6.0f
    static constexpr float kBonusSpellAmpLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusSpellAmpData = \
             {0x7C9E6470u, 0x00000000u, { kBonusSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// NinjaGear — `item_ninja_gear`.
    /// Target: CNoTargetItem
class NinjaGear : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::NinjaGear;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_agility: 0.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// passive_movement_bonus: 0.0
    Special<float> PassiveMovementBonus() const noexcept { return Special<float>{h_, &kPassiveMovementBonusData}; }
    /// visibility_radius: 1025.0
    Special<dota::Distance> VisibilityRadius() const noexcept { return Special<dota::Distance>{h_, &kVisibilityRadiusData}; }
    /// duration: 15.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_movement_speed: 15.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// secondary_application_radius: 0.0
    Special<dota::Distance> SecondaryApplicationRadius() const noexcept { return Special<dota::Distance>{h_, &kSecondaryApplicationRadiusData}; }
    // kData bonus_agility: 0.0f
    static constexpr float kBonusAgilityLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData passive_movement_bonus: 0.0f
    static constexpr float kPassiveMovementBonusLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kPassiveMovementBonusData = \
             {0xC0785E22u, 0x00000000u, { kPassiveMovementBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData visibility_radius: 1025.0f
    static constexpr float kVisibilityRadiusLevels[] = {1025.0f};
    static constexpr ::dota::SpecialData kVisibilityRadiusData = \
             {0xFD67729Cu, 0x00000000u, { kVisibilityRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 15.0f
    static constexpr float kDurationLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 15.0f
    static constexpr float kBonusMovementSpeedLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData secondary_application_radius: 0.0f
    static constexpr float kSecondaryApplicationRadiusLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kSecondaryApplicationRadiusData = \
             {0x7AC13513u, 0x00000000u, { kSecondaryApplicationRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// NullTalisman — `item_null_talisman`.
    /// Target: CPassiveItem
class NullTalisman : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NullTalisman;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 5.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_strength: 2.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 2.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_mana: 60.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_mana_regen: 1.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_intellect: 5.0f
    static constexpr float kBonusIntellectLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 2.0f
    static constexpr float kBonusStrengthLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 2.0f
    static constexpr float kBonusAgilityLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 60.0f
    static constexpr float kBonusManaLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.0f
    static constexpr float kBonusManaRegenLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Oakheart — `item_oakheart`.
    /// Target: CPassiveItem
class Oakheart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Oakheart;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// OblivionStaff — `item_oblivion_staff`.
    /// Target: CPassiveItem
class OblivionStaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OblivionStaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 10.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// bonus_attack_speed: 35.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// bonus_mana_regen: 1.25
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_intellect: 10.0f
    static constexpr float kBonusIntellectLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 35.0f
    static constexpr float kBonusAttackSpeedLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 1.25f
    static constexpr float kBonusManaRegenLevels[] = {1.25f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OccultBracelet — `item_occult_bracelet`.
    /// Target: CPassiveItem
class OccultBracelet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OccultBracelet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 0.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// mana_regen: 0.4
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// stack_limit: 8.0
    Special<float> StackLimit() const noexcept { return Special<float>{h_, &kStackLimitData}; }
    /// stack_duration: 6.0
    Special<dota::Duration> StackDuration() const noexcept { return Special<dota::Duration>{h_, &kStackDurationData}; }
    /// magic_resistance: 0.0
    Special<float> MagicResistance() const noexcept { return Special<float>{h_, &kMagicResistanceData}; }
    // kData bonus_all_stats: 0.0f
    static constexpr float kBonusAllStatsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 0.4f
    static constexpr float kManaRegenLevels[] = {0.4f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_limit: 8.0f
    static constexpr float kStackLimitLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kStackLimitData = \
             {0x95AE9363u, 0x00000000u, { kStackLimitLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData stack_duration: 6.0f
    static constexpr float kStackDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kStackDurationData = \
             {0x9C937840u, 0x00000000u, { kStackDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resistance: 0.0f
    static constexpr float kMagicResistanceLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMagicResistanceData = \
             {0x8ECB9A34u, 0x00000000u, { kMagicResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OceanHeart — `item_ocean_heart`.
    /// Target: CPassiveItem
class OceanHeart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OceanHeart;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// all_stats: 5.0
    Special<float> AllStats() const noexcept { return Special<float>{h_, &kAllStatsData}; }
    /// water_hp_regen: 10.0
    Special<float> WaterHpRegen() const noexcept { return Special<float>{h_, &kWaterHpRegenData}; }
    /// water_mp_regen: 5.0
    Special<float> WaterMpRegen() const noexcept { return Special<float>{h_, &kWaterMpRegenData}; }
    // kData all_stats: 5.0f
    static constexpr float kAllStatsLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kAllStatsData = \
             {0x76060370u, 0x00000000u, { kAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData water_hp_regen: 10.0f
    static constexpr float kWaterHpRegenLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kWaterHpRegenData = \
             {0x1E898F47u, 0x00000000u, { kWaterHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData water_mp_regen: 5.0f
    static constexpr float kWaterMpRegenLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kWaterMpRegenData = \
             {0x490078A2u, 0x00000000u, { kWaterMpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OctarineCore — `item_octarine_core`.
    /// Target: CPassiveItem
class OctarineCore : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OctarineCore;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 450.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 450.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_cooldown: 20.0
    Special<dota::Duration> BonusCooldown() const noexcept { return Special<dota::Duration>{h_, &kBonusCooldownData}; }
    /// bonus_mana_regen: 6.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_health: 450.0f
    static constexpr float kBonusHealthLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 450.0f
    static constexpr float kBonusManaLevels[] = {450.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_cooldown: 20.0f
    static constexpr float kBonusCooldownLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusCooldownData = \
             {0x9C003AACu, 0x00000000u, { kBonusCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 6.0f
    static constexpr float kBonusManaRegenLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Ofrenda — `item_ofrenda`.
    /// Target: CTargetedUnitItem
class Ofrenda : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Ofrenda;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// speed: 1000.0
    Special<float> Speed() const noexcept { return Special<float>{h_, &kSpeedData}; }
    // kData speed: 1000.0f
    static constexpr float kSpeedLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kSpeedData = \
             {0x7B80C780u, 0x00000000u, { kSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OfrendaPledge — `item_ofrenda_pledge`.
    /// Target: CTargetedPointItem
class OfrendaPledge : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::OfrendaPledge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// speed: 1200.0
    Special<float> Speed() const noexcept { return Special<float>{h_, &kSpeedData}; }
    /// radius: 600.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// linger_duration: 5.0
    Special<dota::Duration> LingerDuration() const noexcept { return Special<dota::Duration>{h_, &kLingerDurationData}; }
    // kData speed: 1200.0f
    static constexpr float kSpeedLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kSpeedData = \
             {0x7B80C780u, 0x00000000u, { kSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius: 600.0f
    static constexpr float kRadiusLevels[] = {600.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData linger_duration: 5.0f
    static constexpr float kLingerDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kLingerDurationData = \
             {0x3C250C27u, 0x00000000u, { kLingerDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OfrendaShovel — `item_ofrenda_shovel`.
    /// Target: CTargetedPointItem
class OfrendaShovel : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::OfrendaShovel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
};

    /// OgreAxe — `item_ogre_axe`.
    /// Target: CPassiveItem
class OgreAxe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OgreAxe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 10.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    // kData bonus_strength: 10.0f
    static constexpr float kBonusStrengthLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OgreSealTotem — `item_ogre_seal_totem`.
    /// Target: CNoTargetItem
class OgreSealTotem : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::OgreSealTotem;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// max_bounces: 2.0
    Special<float> MaxBounces() const noexcept { return Special<float>{h_, &kMaxBouncesData}; }
    /// radius: 275.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// leap_speed: 800.0
    Special<float> LeapSpeed() const noexcept { return Special<float>{h_, &kLeapSpeedData}; }
    /// leap_distance: 400.0
    Special<dota::Distance> LeapDistance() const noexcept { return Special<dota::Distance>{h_, &kLeapDistanceData}; }
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// movement_turn_rate: 75.0
    Special<float> MovementTurnRate() const noexcept { return Special<float>{h_, &kMovementTurnRateData}; }
    /// leap_acceleration: 1250.0
    Special<float> LeapAcceleration() const noexcept { return Special<float>{h_, &kLeapAccelerationData}; }
    /// flop_damage: 250.0
    Special<dota::Damage> FlopDamage() const noexcept { return Special<dota::Damage>{h_, &kFlopDamageData}; }
    /// slow_duration: 1.5
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// slow: -100.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    // kData max_bounces: 2.0f
    static constexpr float kMaxBouncesLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kMaxBouncesData = \
             {0x4E05BFB3u, 0x00000000u, { kMaxBouncesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius: 275.0f
    static constexpr float kRadiusLevels[] = {275.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData leap_speed: 800.0f
    static constexpr float kLeapSpeedLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kLeapSpeedData = \
             {0x0D6AC12Fu, 0x00000000u, { kLeapSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData leap_distance: 400.0f
    static constexpr float kLeapDistanceLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kLeapDistanceData = \
             {0x9D3FE48Fu, 0x00000000u, { kLeapDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_turn_rate: 75.0f
    static constexpr float kMovementTurnRateLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kMovementTurnRateData = \
             {0xB9A93B85u, 0x00000000u, { kMovementTurnRateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData leap_acceleration: 1250.0f
    static constexpr float kLeapAccelerationLevels[] = {1250.0f};
    static constexpr ::dota::SpecialData kLeapAccelerationData = \
             {0x05756658u, 0x00000000u, { kLeapAccelerationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData flop_damage: 250.0f
    static constexpr float kFlopDamageLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kFlopDamageData = \
             {0xC7407348u, 0x00000000u, { kFlopDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 1.5f
    static constexpr float kSlowDurationLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: -100.0f
    static constexpr float kSlowLevels[] = {-100.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OrbOfCorrosion — `item_orb_of_corrosion`.
    /// Target: CPassiveItem
class OrbOfCorrosion : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfCorrosion;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// corruption_armor: -2.0
    Special<float> CorruptionArmor() const noexcept { return Special<float>{h_, &kCorruptionArmorData}; }
    /// slow_melee: -8.0
    Special<float> SlowMelee() const noexcept { return Special<float>{h_, &kSlowMeleeData}; }
    /// slow_ranged: -16.0
    Special<float> SlowRanged() const noexcept { return Special<float>{h_, &kSlowRangedData}; }
    /// heal_reduction: 18.0
    Special<float> HealReduction() const noexcept { return Special<float>{h_, &kHealReductionData}; }
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// bonus_agility: 7.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData corruption_armor: -2.0f
    static constexpr float kCorruptionArmorLevels[] = {-2.0f};
    static constexpr ::dota::SpecialData kCorruptionArmorData = \
             {0x91F88DC0u, 0x00000000u, { kCorruptionArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_melee: -8.0f
    static constexpr float kSlowMeleeLevels[] = {-8.0f};
    static constexpr ::dota::SpecialData kSlowMeleeData = \
             {0xC8D911DBu, 0x00000000u, { kSlowMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_ranged: -16.0f
    static constexpr float kSlowRangedLevels[] = {-16.0f};
    static constexpr ::dota::SpecialData kSlowRangedData = \
             {0xC82BC862u, 0x00000000u, { kSlowRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_reduction: 18.0f
    static constexpr float kHealReductionLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kHealReductionData = \
             {0xC265C085u, 0x00000000u, { kHealReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 7.0f
    static constexpr float kBonusAgilityLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OrbOfDestruction — `item_orb_of_destruction`.
    /// Target: CPassiveItem
class OrbOfDestruction : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfDestruction;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// armor_reduction: 2.0
    Special<float> ArmorReduction() const noexcept { return Special<float>{h_, &kArmorReductionData}; }
    /// slow_melee: 8.0
    Special<float> SlowMelee() const noexcept { return Special<float>{h_, &kSlowMeleeData}; }
    /// slow_range: 4.0
    Special<dota::Distance> SlowRange() const noexcept { return Special<dota::Distance>{h_, &kSlowRangeData}; }
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData armor_reduction: 2.0f
    static constexpr float kArmorReductionLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kArmorReductionData = \
             {0x9B545FE6u, 0x00000000u, { kArmorReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_melee: 8.0f
    static constexpr float kSlowMeleeLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kSlowMeleeData = \
             {0xC8D911DBu, 0x00000000u, { kSlowMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_range: 4.0f
    static constexpr float kSlowRangeLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kSlowRangeData = \
             {0x39745B32u, 0x00000000u, { kSlowRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OrbOfFrost — `item_orb_of_frost`.
    /// Target: CPassiveItem
class OrbOfFrost : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfFrost;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// slow_melee: -6.0
    Special<float> SlowMelee() const noexcept { return Special<float>{h_, &kSlowMeleeData}; }
    /// slow_ranged: -13.0
    Special<float> SlowRanged() const noexcept { return Special<float>{h_, &kSlowRangedData}; }
    /// duration: 3.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// heal_reduction: 15.0
    Special<float> HealReduction() const noexcept { return Special<float>{h_, &kHealReductionData}; }
    // kData slow_melee: -6.0f
    static constexpr float kSlowMeleeLevels[] = {-6.0f};
    static constexpr ::dota::SpecialData kSlowMeleeData = \
             {0xC8D911DBu, 0x00000000u, { kSlowMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_ranged: -13.0f
    static constexpr float kSlowRangedLevels[] = {-13.0f};
    static constexpr ::dota::SpecialData kSlowRangedData = \
             {0xC82BC862u, 0x00000000u, { kSlowRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 3.0f
    static constexpr float kDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_reduction: 15.0f
    static constexpr float kHealReductionLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kHealReductionData = \
             {0xC265C085u, 0x00000000u, { kHealReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OrbOfVenom — `item_orb_of_venom`.
    /// Target: CPassiveItem
class OrbOfVenom : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfVenom;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage: 12.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// tick_interval: 1.0
    Special<dota::Duration> TickInterval() const noexcept { return Special<dota::Duration>{h_, &kTickIntervalData}; }
    /// poison_duration: 3.0
    Special<dota::Duration> PoisonDuration() const noexcept { return Special<dota::Duration>{h_, &kPoisonDurationData}; }
    // kData damage: 12.0f
    static constexpr float kDamageLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tick_interval: 1.0f
    static constexpr float kTickIntervalLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kTickIntervalData = \
             {0x1B25AAACu, 0x00000000u, { kTickIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData poison_duration: 3.0f
    static constexpr float kPoisonDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kPoisonDurationData = \
             {0xE090A316u, 0x00000000u, { kPoisonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OutworldStaff — `item_outworld_staff`.
    /// Target: CNoTargetItem
class OutworldStaff : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::OutworldStaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// invuln_duration: 0.7
    Special<dota::Duration> InvulnDuration() const noexcept { return Special<dota::Duration>{h_, &kInvulnDurationData}; }
    /// self_dmg_pct: 5.0
    Special<dota::Percent> SelfDmgPct() const noexcept { return Special<dota::Percent>{h_, &kSelfDmgPctData}; }
    // kData invuln_duration: 0.7f
    static constexpr float kInvulnDurationLevels[] = {0.7f};
    static constexpr ::dota::SpecialData kInvulnDurationData = \
             {0x7E35BFEAu, 0x00000000u, { kInvulnDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData self_dmg_pct: 5.0f
    static constexpr float kSelfDmgPctLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kSelfDmgPctData = \
             {0x352F50CCu, 0x00000000u, { kSelfDmgPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OverflowingElixir — `item_overflowing_elixir`.
    /// Target: CPassiveItem
class OverflowingElixir : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OverflowingElixir;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// OverwhelmingBlink — `item_overwhelming_blink`.
    /// Target: CTargetedPointItem
class OverwhelmingBlink : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::OverwhelmingBlink;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 800.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// duration: 4.5
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// damage_base: 100.0
    Special<dota::Damage> DamageBase() const noexcept { return Special<dota::Damage>{h_, &kDamageBaseData}; }
    /// damage_pct_instant: 50.0
    Special<float> DamagePctInstant() const noexcept { return Special<float>{h_, &kDamagePctInstantData}; }
    /// blink_range: 1200.0
    Special<dota::Distance> BlinkRange() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeData}; }
    /// blink_damage_cooldown: 3.0
    Special<dota::Duration> BlinkDamageCooldown() const noexcept { return Special<dota::Duration>{h_, &kBlinkDamageCooldownData}; }
    /// blink_range_clamp: 960.0
    Special<dota::Distance> BlinkRangeClamp() const noexcept { return Special<dota::Distance>{h_, &kBlinkRangeClampData}; }
    /// bonus_strength: 25.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// movement_slow: 35.0
    Special<float> MovementSlow() const noexcept { return Special<float>{h_, &kMovementSlowData}; }
    /// attack_slow: 70.0
    Special<float> AttackSlow() const noexcept { return Special<float>{h_, &kAttackSlowData}; }
    /// damage_pct_over_time: 100.0
    Special<float> DamagePctOverTime() const noexcept { return Special<float>{h_, &kDamagePctOverTimeData}; }
    // kData radius: 800.0f
    static constexpr float kRadiusLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 4.5f
    static constexpr float kDurationLevels[] = {4.5f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_base: 100.0f
    static constexpr float kDamageBaseLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kDamageBaseData = \
             {0x863F1BC0u, 0x00000000u, { kDamageBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_pct_instant: 50.0f
    static constexpr float kDamagePctInstantLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kDamagePctInstantData = \
             {0x6162F5A2u, 0x00000000u, { kDamagePctInstantLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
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
    // kData bonus_strength: 25.0f
    static constexpr float kBonusStrengthLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_slow: 35.0f
    static constexpr float kMovementSlowLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kMovementSlowData = \
             {0x2B8132F8u, 0x00000000u, { kMovementSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_slow: 70.0f
    static constexpr float kAttackSlowLevels[] = {70.0f};
    static constexpr ::dota::SpecialData kAttackSlowData = \
             {0x722EE54Fu, 0x00000000u, { kAttackSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_pct_over_time: 100.0f
    static constexpr float kDamagePctOverTimeLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kDamagePctOverTimeData = \
             {0x157AB319u, 0x00000000u, { kDamagePctOverTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Paintball — `item_paintball`.
    /// Target: CTargetedUnitItem
class Paintball : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Paintball;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// movespeed: 20.0
    Special<float> Movespeed() const noexcept { return Special<float>{h_, &kMovespeed_2Data}; }
    /// dps: 40.0
    Special<float> Dps() const noexcept { return Special<float>{h_, &kDpsData}; }
    /// duration: 7.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData movespeed: 20.0f
    static constexpr float kMovespeed_2Levels[] = {20.0f};
    static constexpr ::dota::SpecialData kMovespeed_2Data = \
             {0x9F49799Fu, 0x00000000u, { kMovespeed_2Levels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData dps: 40.0f
    static constexpr float kDpsLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kDpsData = \
             {0xE22A4DFEu, 0x00000000u, { kDpsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 7.0f
    static constexpr float kDurationLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PaladinSword — `item_paladin_sword`.
    /// Target: CPassiveItem
class PaladinSword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PaladinSword;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 16.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_lifesteal: 16.0
    Special<float> BonusLifesteal() const noexcept { return Special<float>{h_, &kBonusLifestealData}; }
    /// bonus_spell_lifesteal: 8.0
    Special<float> BonusSpellLifesteal() const noexcept { return Special<float>{h_, &kBonusSpellLifestealData}; }
    /// bonus_amp: 0.0
    Special<float> BonusAmp() const noexcept { return Special<float>{h_, &kBonusAmpData}; }
    /// creep_lifesteal_reduction_pct: 40.0
    Special<dota::Percent> CreepLifestealReductionPct() const noexcept { return Special<dota::Percent>{h_, &kCreepLifestealReductionPctData}; }
    // kData bonus_damage: 16.0f
    static constexpr float kBonusDamageLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_lifesteal: 16.0f
    static constexpr float kBonusLifestealLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusLifestealData = \
             {0x0F77B056u, 0x00000000u, { kBonusLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_lifesteal: 8.0f
    static constexpr float kBonusSpellLifestealLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusSpellLifestealData = \
             {0xF531C7E7u, 0x00000000u, { kBonusSpellLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_amp: 0.0f
    static constexpr float kBonusAmpLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAmpData = \
             {0x1276BA45u, 0x00000000u, { kBonusAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_lifesteal_reduction_pct: 40.0f
    static constexpr float kCreepLifestealReductionPctLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kCreepLifestealReductionPctData = \
             {0xB1DF765Au, 0x00000000u, { kCreepLifestealReductionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PanicButton — `item_panic_button`.
    /// Target: CPassiveItem
class PanicButton : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PanicButton;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// heal: 1500.0
    Special<dota::Health> Heal() const noexcept { return Special<dota::Health>{h_, &kHealData}; }
    /// health_threshold: 20.0
    Special<float> HealthThreshold() const noexcept { return Special<float>{h_, &kHealthThresholdData}; }
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal: 1500.0f
    static constexpr float kHealLevels[] = {1500.0f};
    static constexpr ::dota::SpecialData kHealData = \
             {0x3A69585Bu, 0x00000000u, { kHealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_threshold: 20.0f
    static constexpr float kHealthThresholdLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kHealthThresholdData = \
             {0x777D1563u, 0x00000000u, { kHealthThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Pavise — `item_pavise`.
    /// Target: CTargetedUnitItem
class Pavise : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::Pavise;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// bonus_mana: 175.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_health: 175.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// duration: 7.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// absorb_amount: 250.0
    Special<float> AbsorbAmount() const noexcept { return Special<float>{h_, &kAbsorbAmountData}; }
    // kData bonus_mana: 175.0f
    static constexpr float kBonusManaLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 175.0f
    static constexpr float kBonusHealthLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 7.0f
    static constexpr float kDurationLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData absorb_amount: 250.0f
    static constexpr float kAbsorbAmountLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kAbsorbAmountData = \
             {0xA7D226E9u, 0x00000000u, { kAbsorbAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PentaEdgedSword — `item_penta_edged_sword`.
    /// Target: CPassiveItem
class PentaEdgedSword : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PentaEdgedSword;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage: 45.0
    Special<dota::Damage> Damage() const noexcept { return Special<dota::Damage>{h_, &kDamageData}; }
    /// melee_attack_range: 100.0
    Special<dota::Distance> MeleeAttackRange() const noexcept { return Special<dota::Distance>{h_, &kMeleeAttackRangeData}; }
    /// maim_chance: 25.0
    Special<float> MaimChance() const noexcept { return Special<float>{h_, &kMaimChanceData}; }
    /// maim_slow_movement: 20.0
    Special<float> MaimSlowMovement() const noexcept { return Special<float>{h_, &kMaimSlowMovementData}; }
    /// maim_slow_attack: 60.0
    Special<float> MaimSlowAttack() const noexcept { return Special<float>{h_, &kMaimSlowAttackData}; }
    /// maim_duration: 3.0
    Special<dota::Duration> MaimDuration() const noexcept { return Special<dota::Duration>{h_, &kMaimDurationData}; }
    // kData damage: 45.0f
    static constexpr float kDamageLevels[] = {45.0f};
    static constexpr ::dota::SpecialData kDamageData = \
             {0x59E94C40u, 0x00000000u, { kDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData melee_attack_range: 100.0f
    static constexpr float kMeleeAttackRangeLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kMeleeAttackRangeData = \
             {0x495FB062u, 0x00000000u, { kMeleeAttackRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maim_chance: 25.0f
    static constexpr float kMaimChanceLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kMaimChanceData = \
             {0x9DD73B42u, 0x00000000u, { kMaimChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maim_slow_movement: 20.0f
    static constexpr float kMaimSlowMovementLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kMaimSlowMovementData = \
             {0xFDBA8151u, 0x00000000u, { kMaimSlowMovementLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maim_slow_attack: 60.0f
    static constexpr float kMaimSlowAttackLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kMaimSlowAttackData = \
             {0x068FCB38u, 0x00000000u, { kMaimSlowAttackLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData maim_duration: 3.0f
    static constexpr float kMaimDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kMaimDurationData = \
             {0x6E9AC7C6u, 0x00000000u, { kMaimDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Pers — `item_pers`.
    /// Target: CPassiveItem
class Pers : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Pers;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health_regen: 5.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 2.25
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_health_regen: 5.5f
    static constexpr float kBonusHealthRegenLevels[] = {5.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.25f
    static constexpr float kBonusManaRegenLevels[] = {2.25f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PhilosophersStone — `item_philosophers_stone`.
    /// Target: CPassiveItem
class PhilosophersStone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PhilosophersStone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_gpm: 75.0/100.0
    Special<float> BonusGpm() const noexcept { return Special<float>{h_, &kBonusGpmData}; }
    /// bonus_mana: 200.0/250.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_damage: -30.0/-60.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_gpm: 75.0f/100.0f
    static constexpr float kBonusGpmLevels[] = {75.0f, 100.0f};
    static constexpr ::dota::SpecialData kBonusGpmData = \
             {0x933566B1u, 0x00000000u, { kBonusGpmLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 200.0f/250.0f
    static constexpr float kBonusManaLevels[] = {200.0f, 250.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: -30.0f/-60.0f
    static constexpr float kBonusDamageLevels[] = {-30.0f, -60.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PhoenixAsh — `item_phoenix_ash`.
    /// Target: CPassiveItem
class PhoenixAsh : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PhoenixAsh;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// health_pct: 50.0
    Special<dota::Percent> HealthPct() const noexcept { return Special<dota::Percent>{h_, &kHealthPctData}; }
    // kData health_pct: 50.0f
    static constexpr float kHealthPctLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kHealthPctData = \
             {0xA9749B57u, 0x00000000u, { kHealthPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Phylactery — `item_phylactery`.
    /// Target: CPassiveItem
class Phylactery : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Phylactery;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 6.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health_regen: 5.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 2.25
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// slow: 40.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// bonus_spell_damage: 130.0
    Special<dota::Damage> BonusSpellDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusSpellDamageData}; }
    /// slow_duration: 2.0
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// kill_bonus_window: 0.0
    Special<float> KillBonusWindow() const noexcept { return Special<float>{h_, &kKillBonusWindowData}; }
    /// bonus_per_kill: 0.0
    Special<float> BonusPerKill() const noexcept { return Special<float>{h_, &kBonusPerKillData}; }
    /// max_kill_bonus: 0.0
    Special<float> MaxKillBonus() const noexcept { return Special<float>{h_, &kMaxKillBonusData}; }
    /// haste: 0.0
    Special<float> Haste() const noexcept { return Special<float>{h_, &kHasteData}; }
    /// haste_duration: 0.0
    Special<dota::Duration> HasteDuration() const noexcept { return Special<dota::Duration>{h_, &kHasteDurationData}; }
    /// bonus_heal: 0.0
    Special<dota::Health> BonusHeal() const noexcept { return Special<dota::Health>{h_, &kBonusHealData}; }
    // kData bonus_all_stats: 6.0f
    static constexpr float kBonusAllStatsLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 5.5f
    static constexpr float kBonusHealthRegenLevels[] = {5.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 2.25f
    static constexpr float kBonusManaRegenLevels[] = {2.25f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 40.0f
    static constexpr float kSlowLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_spell_damage: 130.0f
    static constexpr float kBonusSpellDamageLevels[] = {130.0f};
    static constexpr ::dota::SpecialData kBonusSpellDamageData = \
             {0x5C53430Bu, 0x00000000u, { kBonusSpellDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 2.0f
    static constexpr float kSlowDurationLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData kill_bonus_window: 0.0f
    static constexpr float kKillBonusWindowLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kKillBonusWindowData = \
             {0xDABC97C2u, 0x00000000u, { kKillBonusWindowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_per_kill: 0.0f
    static constexpr float kBonusPerKillLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusPerKillData = \
             {0xC969A5C1u, 0x00000000u, { kBonusPerKillLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_kill_bonus: 0.0f
    static constexpr float kMaxKillBonusLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kMaxKillBonusData = \
             {0x69A7553Eu, 0x00000000u, { kMaxKillBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData haste: 0.0f
    static constexpr float kHasteLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHasteData = \
             {0x34F98570u, 0x00000000u, { kHasteLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData haste_duration: 0.0f
    static constexpr float kHasteDurationLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kHasteDurationData = \
             {0xB1270F55u, 0x00000000u, { kHasteDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_heal: 0.0f
    static constexpr float kBonusHealLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealData = \
             {0x69B26B87u, 0x00000000u, { kBonusHealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PirateHat — `item_pirate_hat`.
    /// Target: CPassiveItem
class PirateHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PirateHat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// gold_steal_base: 150.0
    Special<float> GoldStealBase() const noexcept { return Special<float>{h_, &kGoldStealBaseData}; }
    /// gold_steal_kill: 400.0
    Special<float> GoldStealKill() const noexcept { return Special<float>{h_, &kGoldStealKillData}; }
    /// gold_steal_range: 2400.0
    Special<float> GoldStealRange() const noexcept { return Special<float>{h_, &kGoldStealRangeData}; }
    /// gold_loss_reduction: 100.0
    Special<float> GoldLossReduction() const noexcept { return Special<float>{h_, &kGoldLossReductionData}; }
    // kData gold_steal_base: 150.0f
    static constexpr float kGoldStealBaseLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kGoldStealBaseData = \
             {0x3256ABB5u, 0x00000000u, { kGoldStealBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData gold_steal_kill: 400.0f
    static constexpr float kGoldStealKillLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kGoldStealKillData = \
             {0xDCEB9650u, 0x00000000u, { kGoldStealKillLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData gold_steal_range: 2400.0f
    static constexpr float kGoldStealRangeLevels[] = {2400.0f};
    static constexpr ::dota::SpecialData kGoldStealRangeData = \
             {0x972D94E5u, 0x00000000u, { kGoldStealRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData gold_loss_reduction: 100.0f
    static constexpr float kGoldLossReductionLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kGoldLossReductionData = \
             {0xA6D0361Du, 0x00000000u, { kGoldLossReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Platemail — `item_platemail`.
    /// Target: CPassiveItem
class Platemail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Platemail;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// PocketRoshan — `item_pocket_roshan`.
    /// Target: CNoTargetItem
class PocketRoshan : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::PocketRoshan;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// summon_duration: 60.0
    Special<dota::Duration> SummonDuration() const noexcept { return Special<dota::Duration>{h_, &kSummonDurationData}; }
    // kData summon_duration: 60.0f
    static constexpr float kSummonDurationLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kSummonDurationData = \
             {0x078600BBu, 0x00000000u, { kSummonDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PocketTower — `item_pocket_tower`.
    /// Target: CTargetedPointItem
class PocketTower : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::PocketTower;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
};

    /// PogoStick — `item_pogo_stick`.
    /// Target: CNoTargetItem
class PogoStick : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::PogoStick;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// leap_distance: 350.0
    Special<dota::Distance> LeapDistance() const noexcept { return Special<dota::Distance>{h_, &kLeapDistanceData}; }
    /// leap_speed: 1300.0
    Special<float> LeapSpeed() const noexcept { return Special<float>{h_, &kLeapSpeedData}; }
    /// leap_acceleration: 20000.0
    Special<float> LeapAcceleration() const noexcept { return Special<float>{h_, &kLeapAccelerationData}; }
    /// bonus_mana: 0.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    // kData leap_distance: 350.0f
    static constexpr float kLeapDistanceLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kLeapDistanceData = \
             {0x9D3FE48Fu, 0x00000000u, { kLeapDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData leap_speed: 1300.0f
    static constexpr float kLeapSpeedLevels[] = {1300.0f};
    static constexpr ::dota::SpecialData kLeapSpeedData = \
             {0x0D6AC12Fu, 0x00000000u, { kLeapSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData leap_acceleration: 20000.0f
    static constexpr float kLeapAccelerationLevels[] = {20000.0f};
    static constexpr ::dota::SpecialData kLeapAccelerationData = \
             {0x05756658u, 0x00000000u, { kLeapAccelerationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 0.0f
    static constexpr float kBonusManaLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PointBooster — `item_point_booster`.
    /// Target: CPassiveItem
class PointBooster : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PointBooster;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 175.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_health: 175.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    // kData bonus_mana: 175.0f
    static constexpr float kBonusManaLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 175.0f
    static constexpr float kBonusHealthLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PolliwogCharm — `item_polliwog_charm`.
    /// Target: CTargetedUnitItem
class PolliwogCharm : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::PolliwogCharm;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// regen_boost: 8.0
    Special<float> RegenBoost() const noexcept { return Special<float>{h_, &kRegenBoostData}; }
    /// water_movespeed: 10.0
    Special<float> WaterMovespeed() const noexcept { return Special<float>{h_, &kWaterMovespeedData}; }
    /// duration: 14.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData regen_boost: 8.0f
    static constexpr float kRegenBoostLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kRegenBoostData = \
             {0x256A78B2u, 0x00000000u, { kRegenBoostLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData water_movespeed: 10.0f
    static constexpr float kWaterMovespeedLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kWaterMovespeedData = \
             {0x2964BDC7u, 0x00000000u, { kWaterMovespeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 14.0f
    static constexpr float kDurationLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PoorMansShield — `item_poor_mans_shield`.
    /// Target: CPassiveItem
class PoorMansShield : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PoorMansShield;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 0.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// damage_block_melee: 40.0
    Special<float> DamageBlockMelee() const noexcept { return Special<float>{h_, &kDamageBlockMeleeData}; }
    /// damage_block_ranged: 25.0
    Special<float> DamageBlockRanged() const noexcept { return Special<float>{h_, &kDamageBlockRangedData}; }
    /// block_chance: 50.0
    Special<float> BlockChance() const noexcept { return Special<float>{h_, &kBlockChanceData}; }
    /// block_chance_hero: 100.0
    Special<float> BlockChanceHero() const noexcept { return Special<float>{h_, &kBlockChanceHeroData}; }
    // kData bonus_agility: 0.0f
    static constexpr float kBonusAgilityLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_block_melee: 40.0f
    static constexpr float kDamageBlockMeleeLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kDamageBlockMeleeData = \
             {0x9FC455C1u, 0x00000000u, { kDamageBlockMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_block_ranged: 25.0f
    static constexpr float kDamageBlockRangedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kDamageBlockRangedData = \
             {0x55012E40u, 0x00000000u, { kDamageBlockRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_chance: 50.0f
    static constexpr float kBlockChanceLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBlockChanceData = \
             {0xD8EA3C17u, 0x00000000u, { kBlockChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData block_chance_hero: 100.0f
    static constexpr float kBlockChanceHeroLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBlockChanceHeroData = \
             {0xF3A82E18u, 0x00000000u, { kBlockChanceHeroLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PossessedMask — `item_possessed_mask`.
    /// Target: CPassiveItem
class PossessedMask : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PossessedMask;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// primary_attribute: 0.0
    Special<float> PrimaryAttribute() const noexcept { return Special<float>{h_, &kPrimaryAttributeData}; }
    /// lifesteal: 7.0
    Special<float> Lifesteal() const noexcept { return Special<float>{h_, &kLifestealData}; }
    // kData primary_attribute: 0.0f
    static constexpr float kPrimaryAttributeLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kPrimaryAttributeData = \
             {0xEAAD7AFEu, 0x00000000u, { kPrimaryAttributeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal: 7.0f
    static constexpr float kLifestealLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kLifestealData = \
             {0x5A55E652u, 0x00000000u, { kLifestealLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PrincesKnife — `item_princes_knife`.
    /// Target: CPassiveItem
class PrincesKnife : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PrincesKnife;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// duration: 1.5
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// movespeed: 140.0
    Special<float> Movespeed() const noexcept { return Special<float>{h_, &kMovespeed_2Data}; }
    /// projectile_bonus: 60.0
    Special<float> ProjectileBonus() const noexcept { return Special<float>{h_, &kProjectileBonusData}; }
    // kData duration: 1.5f
    static constexpr float kDurationLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movespeed: 140.0f
    static constexpr float kMovespeed_2Levels[] = {140.0f};
    static constexpr ::dota::SpecialData kMovespeed_2Data = \
             {0x9F49799Fu, 0x00000000u, { kMovespeed_2Levels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_bonus: 60.0f
    static constexpr float kProjectileBonusLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kProjectileBonusData = \
             {0x72861D72u, 0x00000000u, { kProjectileBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PsychicHeadband — `item_psychic_headband`.
    /// Target: CTargetedUnitItem
class PsychicHeadband : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::PsychicHeadband;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// push_length: 400.0
    Special<dota::Distance> PushLength() const noexcept { return Special<dota::Distance>{h_, &kPushLengthData}; }
    /// intelligence_pct: 0.0
    Special<dota::Percent> IntelligencePct() const noexcept { return Special<dota::Percent>{h_, &kIntelligencePctData}; }
    /// cast_range: 0.0
    Special<dota::Distance> CastRange() const noexcept { return Special<dota::Distance>{h_, &kCastRangeData}; }
    /// push_duration: 0.3
    Special<dota::Duration> PushDuration() const noexcept { return Special<dota::Duration>{h_, &kPushDurationData}; }
    // kData push_length: 400.0f
    static constexpr float kPushLengthLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kPushLengthData = \
             {0xA5C4F3B2u, 0x00000000u, { kPushLengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData intelligence_pct: 0.0f
    static constexpr float kIntelligencePctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kIntelligencePctData = \
             {0xF1A6BC62u, 0x00000000u, { kIntelligencePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range: 0.0f
    static constexpr float kCastRangeLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kCastRangeData = \
             {0x5B11AA98u, 0x00000000u, { kCastRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData push_duration: 0.3f
    static constexpr float kPushDurationLevels[] = {0.3f};
    static constexpr ::dota::SpecialData kPushDurationData = \
             {0xE36BB58Au, 0x00000000u, { kPushDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PupilsGift — `item_pupils_gift`.
    /// Target: CPassiveItem
class PupilsGift : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PupilsGift;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// secondary_stats: 15.0
    Special<float> SecondaryStats() const noexcept { return Special<float>{h_, &kSecondaryStatsData}; }
    // kData secondary_stats: 15.0f
    static constexpr float kSecondaryStatsLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kSecondaryStatsData = \
             {0x978772C9u, 0x00000000u, { kSecondaryStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// PyrrhicCloak — `item_pyrrhic_cloak`.
    /// Target: CTargetedUnitItem
class PyrrhicCloak : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::PyrrhicCloak;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// damage_pct: 75.0
    Special<dota::Percent> DamagePct() const noexcept { return Special<dota::Percent>{h_, &kDamagePctData}; }
    /// max_distance: 1200.0
    Special<dota::Distance> MaxDistance() const noexcept { return Special<dota::Distance>{h_, &kMaxDistanceData}; }
    /// damage_time: 6.0
    Special<float> DamageTime() const noexcept { return Special<float>{h_, &kDamageTimeData}; }
    // kData damage_pct: 75.0f
    static constexpr float kDamagePctLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kDamagePctData = \
             {0xB4086E48u, 0x00000000u, { kDamagePctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_distance: 1200.0f
    static constexpr float kMaxDistanceLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kMaxDistanceData = \
             {0xF7C1B7D9u, 0x00000000u, { kMaxDistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_time: 6.0f
    static constexpr float kDamageTimeLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDamageTimeData = \
             {0xD84A458Cu, 0x00000000u, { kDamageTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Quarterstaff — `item_quarterstaff`.
    /// Target: CPassiveItem
class Quarterstaff : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Quarterstaff;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_speed: 10.0
    Special<float> BonusSpeed() const noexcept { return Special<float>{h_, &kBonusSpeedData}; }
    /// bonus_damage: 10.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_speed: 10.0f
    static constexpr float kBonusSpeedLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusSpeedData = \
             {0x02770E7Cu, 0x00000000u, { kBonusSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 10.0f
    static constexpr float kBonusDamageLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// QuellingBlade — `item_quelling_blade`.
    /// Target: CTargetedUnitItem
class QuellingBlade : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::QuellingBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// damage_bonus: 8.0
    Special<dota::Damage> DamageBonus() const noexcept { return Special<dota::Damage>{h_, &kDamageBonusData}; }
    /// damage_bonus_ranged: 4.0
    Special<dota::Damage> DamageBonusRanged() const noexcept { return Special<dota::Damage>{h_, &kDamageBonusRangedData}; }
    /// quelling_range_tooltip: 350.0
    Special<float> QuellingRangeTooltip() const noexcept { return Special<float>{h_, &kQuellingRangeTooltipData}; }
    // kData damage_bonus: 8.0f
    static constexpr float kDamageBonusLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDamageBonusData = \
             {0xB909007Cu, 0x00000000u, { kDamageBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_bonus_ranged: 4.0f
    static constexpr float kDamageBonusRangedLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kDamageBonusRangedData = \
             {0x0A0C71A6u, 0x00000000u, { kDamageBonusRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData quelling_range_tooltip: 350.0f
    static constexpr float kQuellingRangeTooltipLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kQuellingRangeTooltipData = \
             {0x2E2399B8u, 0x00000000u, { kQuellingRangeTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// QuickeningCharm — `item_quickening_charm`.
    /// Target: CPassiveItem
class QuickeningCharm : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::QuickeningCharm;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_cooldown: 10.0
    Special<dota::Duration> BonusCooldown() const noexcept { return Special<dota::Duration>{h_, &kBonusCooldownData}; }
    /// bonus_health_regen: 10.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    // kData bonus_cooldown: 10.0f
    static constexpr float kBonusCooldownLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusCooldownData = \
             {0x9C003AACu, 0x00000000u, { kBonusCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 10.0f
    static constexpr float kBonusHealthRegenLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// QuicksilverAmulet — `item_quicksilver_amulet`.
    /// Target: CPassiveItem
class QuicksilverAmulet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::QuicksilverAmulet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// base_movement: 4.0
    Special<float> BaseMovement() const noexcept { return Special<float>{h_, &kBaseMovementData}; }
    /// base_attack: 18.0
    Special<float> BaseAttack() const noexcept { return Special<float>{h_, &kBaseAttackData}; }
    /// bonus_movement: 5.0
    Special<float> BonusMovement() const noexcept { return Special<float>{h_, &kBonusMovementData}; }
    /// bonus_attack: 20.0
    Special<float> BonusAttack() const noexcept { return Special<float>{h_, &kBonusAttackData}; }
    /// anim_increase: 40.0
    Special<float> AnimIncrease() const noexcept { return Special<float>{h_, &kAnimIncreaseData}; }
    /// projectile_increase: 40.0
    Special<float> ProjectileIncrease() const noexcept { return Special<float>{h_, &kProjectileIncreaseData}; }
    // kData base_movement: 4.0f
    static constexpr float kBaseMovementLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBaseMovementData = \
             {0x9E350B18u, 0x00000000u, { kBaseMovementLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData base_attack: 18.0f
    static constexpr float kBaseAttackLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kBaseAttackData = \
             {0x3EB440BDu, 0x00000000u, { kBaseAttackLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement: 5.0f
    static constexpr float kBonusMovementLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kBonusMovementData = \
             {0x72904514u, 0x00000000u, { kBonusMovementLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack: 20.0f
    static constexpr float kBonusAttackLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusAttackData = \
             {0x363F8259u, 0x00000000u, { kBonusAttackLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData anim_increase: 40.0f
    static constexpr float kAnimIncreaseLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kAnimIncreaseData = \
             {0x03708F05u, 0x00000000u, { kAnimIncreaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_increase: 40.0f
    static constexpr float kProjectileIncreaseLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kProjectileIncreaseData = \
             {0xFC451E2Fu, 0x00000000u, { kProjectileIncreaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Radiance — `item_radiance`.
    /// Target: CToggleItem
class Radiance : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Radiance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CToggleItem;
    using Base::Base;
    /// aura_radius: 650.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// bonus_damage: 55.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// aura_damage: 60.0
    Special<dota::Damage> AuraDamage() const noexcept { return Special<dota::Damage>{h_, &kAuraDamageData}; }
    /// aura_damage_illusions: 35.0
    Special<dota::Damage> AuraDamageIllusions() const noexcept { return Special<dota::Damage>{h_, &kAuraDamageIllusionsData}; }
    /// upgrade_day_vision: 250.0
    Special<float> UpgradeDayVision() const noexcept { return Special<float>{h_, &kUpgradeDayVisionData}; }
    /// evasion: 25.0
    Special<float> Evasion() const noexcept { return Special<float>{h_, &kEvasionData}; }
    /// blind_pct: 0.0
    Special<dota::Percent> BlindPct() const noexcept { return Special<dota::Percent>{h_, &kBlindPctData}; }
    /// illusion_multiplier_pct: 100.0
    Special<dota::Percent> IllusionMultiplierPct() const noexcept { return Special<dota::Percent>{h_, &kIllusionMultiplierPctData}; }
    // kData aura_radius: 650.0f
    static constexpr float kAuraRadiusLevels[] = {650.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 55.0f
    static constexpr float kBonusDamageLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_damage: 60.0f
    static constexpr float kAuraDamageLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kAuraDamageData = \
             {0x06A0AA82u, 0x00000000u, { kAuraDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_damage_illusions: 35.0f
    static constexpr float kAuraDamageIllusionsLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kAuraDamageIllusionsData = \
             {0x5EF2D555u, 0x00000000u, { kAuraDamageIllusionsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData upgrade_day_vision: 250.0f
    static constexpr float kUpgradeDayVisionLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kUpgradeDayVisionData = \
             {0x8792A9B3u, 0x00000000u, { kUpgradeDayVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData evasion: 25.0f
    static constexpr float kEvasionLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kEvasionData = \
             {0x51009780u, 0x00000000u, { kEvasionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData blind_pct: 0.0f
    static constexpr float kBlindPctLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBlindPctData = \
             {0x504C59ACu, 0x00000000u, { kBlindPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData illusion_multiplier_pct: 100.0f
    static constexpr float kIllusionMultiplierPctLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kIllusionMultiplierPctData = \
             {0xEF67D730u, 0x00000000u, { kIllusionMultiplierPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Rapier — `item_rapier`.
    /// Target: CToggleItem
class Rapier : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::Rapier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CToggleItem;
    using Base::Base;
    /// bonus_spell_amp: 25.0
    Special<float> BonusSpellAmp() const noexcept { return Special<float>{h_, &kBonusSpellAmpData}; }
    /// bonus_damage: 250.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_damage_base: 100.0
    Special<dota::Damage> BonusDamageBase() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageBaseData}; }
    // kData bonus_spell_amp: 25.0f
    static constexpr float kBonusSpellAmpLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusSpellAmpData = \
             {0x7C9E6470u, 0x00000000u, { kBonusSpellAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 250.0f
    static constexpr float kBonusDamageLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage_base: 100.0f
    static constexpr float kBonusDamageBaseLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kBonusDamageBaseData = \
             {0xFCE28154u, 0x00000000u, { kBonusDamageBaseLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Rattlecage — `item_rattlecage`.
    /// Target: CPassiveItem
class Rattlecage : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Rattlecage;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// radius: 600.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// slow_duration: 0.2
    Special<dota::Duration> SlowDuration() const noexcept { return Special<dota::Duration>{h_, &kSlowDurationData}; }
    /// damage_reset_interval: 7.0
    Special<dota::Duration> DamageResetInterval() const noexcept { return Special<dota::Duration>{h_, &kDamageResetIntervalData}; }
    /// damage_threshold: 220.0
    Special<float> DamageThreshold() const noexcept { return Special<float>{h_, &kDamageThresholdData}; }
    /// slow: 100.0
    Special<float> Slow() const noexcept { return Special<float>{h_, &kSlowData}; }
    /// projectile_speed: 1000.0
    Special<dota::Distance> ProjectileSpeed() const noexcept { return Special<dota::Distance>{h_, &kProjectileSpeedData}; }
    /// projectile_damage: 110.0
    Special<dota::Damage> ProjectileDamage() const noexcept { return Special<dota::Damage>{h_, &kProjectileDamageData}; }
    // kData radius: 600.0f
    static constexpr float kRadiusLevels[] = {600.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_duration: 0.2f
    static constexpr float kSlowDurationLevels[] = {0.2f};
    static constexpr ::dota::SpecialData kSlowDurationData = \
             {0x2DA615EDu, 0x00000000u, { kSlowDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_reset_interval: 7.0f
    static constexpr float kDamageResetIntervalLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kDamageResetIntervalData = \
             {0xD530E1B8u, 0x00000000u, { kDamageResetIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_threshold: 220.0f
    static constexpr float kDamageThresholdLevels[] = {220.0f};
    static constexpr ::dota::SpecialData kDamageThresholdData = \
             {0x9C00B610u, 0x00000000u, { kDamageThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow: 100.0f
    static constexpr float kSlowLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kSlowData = \
             {0x6D9542B8u, 0x00000000u, { kSlowLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_speed: 1000.0f
    static constexpr float kProjectileSpeedLevels[] = {1000.0f};
    static constexpr ::dota::SpecialData kProjectileSpeedData = \
             {0x5DD8707Au, 0x00000000u, { kProjectileSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData projectile_damage: 110.0f
    static constexpr float kProjectileDamageLevels[] = {110.0f};
    static constexpr ::dota::SpecialData kProjectileDamageData = \
             {0x4426D1EEu, 0x00000000u, { kProjectileDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Reaver — `item_reaver`.
    /// Target: CPassiveItem
class Reaver : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Reaver;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 25.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    // kData bonus_strength: 25.0f
    static constexpr float kBonusStrengthLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Refresher — `item_refresher`.
    /// Target: CNoTargetItem
class Refresher : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Refresher;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_health_regen: 14.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 7.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// max_level: 1.0
    Special<float> MaxLevel() const noexcept { return Special<float>{h_, &kMaxLevelData}; }
    /// cooldown_duration: 180.0
    Special<dota::Duration> CooldownDuration() const noexcept { return Special<dota::Duration>{h_, &kCooldownDurationData}; }
    /// refresh_items: 0.0
    Special<float> RefreshItems() const noexcept { return Special<float>{h_, &kRefreshItemsData}; }
    // kData bonus_health_regen: 14.0f
    static constexpr float kBonusHealthRegenLevels[] = {14.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 7.0f
    static constexpr float kBonusManaRegenLevels[] = {7.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_level: 1.0f
    static constexpr float kMaxLevelLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kMaxLevelData = \
             {0x82DC2AE0u, 0x00000000u, { kMaxLevelLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cooldown_duration: 180.0f
    static constexpr float kCooldownDurationLevels[] = {180.0f};
    static constexpr ::dota::SpecialData kCooldownDurationData = \
             {0x82B8507Du, 0x00000000u, { kCooldownDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData refresh_items: 0.0f
    static constexpr float kRefreshItemsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kRefreshItemsData = \
             {0x4177135Bu, 0x00000000u, { kRefreshItemsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RefresherShard — `item_refresher_shard`.
    /// Target: CNoTargetItem
class RefresherShard : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::RefresherShard;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_health_regen: 0.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// bonus_mana_regen: 0.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// refresh_items: 0.0
    Special<float> RefreshItems() const noexcept { return Special<float>{h_, &kRefreshItemsData}; }
    // kData bonus_health_regen: 0.0f
    static constexpr float kBonusHealthRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 0.0f
    static constexpr float kBonusManaRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData refresh_items: 0.0f
    static constexpr float kRefreshItemsLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kRefreshItemsData = \
             {0x4177135Bu, 0x00000000u, { kRefreshItemsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Relic — `item_relic`.
    /// Target: CPassiveItem
class Relic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Relic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 55.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData bonus_damage: 55.0f
    static constexpr float kBonusDamageLevels[] = {55.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RepairKit — `item_repair_kit`.
    /// Target: CTargetedUnitItem
class RepairKit : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::RepairKit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// duration: 30.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// heal_percent: 40.0
    Special<dota::Percent> HealPercent() const noexcept { return Special<dota::Percent>{h_, &kHealPercentData}; }
    /// armor_bonus: 10.0
    Special<float> ArmorBonus() const noexcept { return Special<float>{h_, &kArmorBonusData}; }
    /// hp_regen: 25.0
    Special<float> HpRegen() const noexcept { return Special<float>{h_, &kHpRegenData}; }
    // kData duration: 30.0f
    static constexpr float kDurationLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_percent: 40.0f
    static constexpr float kHealPercentLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kHealPercentData = \
             {0x2D45A1D5u, 0x00000000u, { kHealPercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor_bonus: 10.0f
    static constexpr float kArmorBonusLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kArmorBonusData = \
             {0xD8F413A0u, 0x00000000u, { kArmorBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen: 25.0f
    static constexpr float kHpRegenLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kHpRegenData = \
             {0xF9C6885Fu, 0x00000000u, { kHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RevenantsBrooch — `item_revenants_brooch`.
    /// Target: CPassiveItem
class RevenantsBrooch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RevenantsBrooch;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// crit_chance: 15.0
    Special<float> CritChance() const noexcept { return Special<float>{h_, &kCritChanceData}; }
    /// crit_multiplier: 50.0
    Special<float> CritMultiplier() const noexcept { return Special<float>{h_, &kCritMultiplierData}; }
    // kData crit_chance: 15.0f
    static constexpr float kCritChanceLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kCritChanceData = \
             {0xF6F797CEu, 0x00000000u, { kCritChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData crit_multiplier: 50.0f
    static constexpr float kCritMultiplierLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kCritMultiplierData = \
             {0x7C90F209u, 0x00000000u, { kCritMultiplierLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RingOfAquila — `item_ring_of_aquila`.
    /// Target: CToggleItem
class RingOfAquila : public CToggleItem {
public:
    static constexpr ItemId kId = ItemId::RingOfAquila;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CToggleItem;
    using Base::Base;
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// bonus_damage: 0.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// bonus_strength: 0.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 0.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// bonus_intellect: 0.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    /// aura_mana_regen: 1.75
    Special<float> AuraManaRegen() const noexcept { return Special<float>{h_, &kAuraManaRegenData}; }
    /// aura_bonus_armor: 3.0
    Special<float> AuraBonusArmor() const noexcept { return Special<float>{h_, &kAuraBonusArmorData}; }
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 0.0f
    static constexpr float kBonusDamageLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_strength: 0.0f
    static constexpr float kBonusStrengthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 0.0f
    static constexpr float kBonusAgilityLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_intellect: 0.0f
    static constexpr float kBonusIntellectLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_mana_regen: 1.75f
    static constexpr float kAuraManaRegenLevels[] = {1.75f};
    static constexpr ::dota::SpecialData kAuraManaRegenData = \
             {0x2A63AF5Eu, 0x00000000u, { kAuraManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_bonus_armor: 3.0f
    static constexpr float kAuraBonusArmorLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kAuraBonusArmorData = \
             {0x30B947AAu, 0x00000000u, { kAuraBonusArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RingOfBasilius — `item_ring_of_basilius`.
    /// Target: CPassiveItem
class RingOfBasilius : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfBasilius;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// mana_regen: 0.25
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// aura_mana_regen: 1.0
    Special<float> AuraManaRegen() const noexcept { return Special<float>{h_, &kAuraManaRegenData}; }
    /// aura_radius: 1200.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    // kData mana_regen: 0.25f
    static constexpr float kManaRegenLevels[] = {0.25f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_mana_regen: 1.0f
    static constexpr float kAuraManaRegenLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kAuraManaRegenData = \
             {0x2A63AF5Eu, 0x00000000u, { kAuraManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 1200.0f
    static constexpr float kAuraRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RingOfHealth — `item_ring_of_health`.
    /// Target: CPassiveItem
class RingOfHealth : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfHealth;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health_regen: 4.5
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    // kData bonus_health_regen: 4.5f
    static constexpr float kBonusHealthRegenLevels[] = {4.5f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RingOfProtection — `item_ring_of_protection`.
    /// Target: CPassiveItem
class RingOfProtection : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfProtection;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RingOfRegen — `item_ring_of_regen`.
    /// Target: CPassiveItem
class RingOfRegen : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfRegen;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health_regen: 1.25
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    // kData bonus_health_regen: 1.25f
    static constexpr float kBonusHealthRegenLevels[] = {1.25f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RingOfTarrasque — `item_ring_of_tarrasque`.
    /// Target: CPassiveItem
class RingOfTarrasque : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RingOfTarrasque;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health_regen: 12.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    // kData bonus_health_regen: 12.0f
    static constexpr float kBonusHealthRegenLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RippersLash — `item_rippers_lash`.
    /// Target: CTargetedPointItem
class RippersLash : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RippersLash;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// thorn_area: 200.0
    Special<float> ThornArea() const noexcept { return Special<float>{h_, &kThornAreaData}; }
    /// bonus_damage_hero: 16.0
    Special<dota::Damage> BonusDamageHero() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageHeroData}; }
    /// bonus_damage_creep: 4.0
    Special<dota::Damage> BonusDamageCreep() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageCreepData}; }
    /// duration: 10.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData thorn_area: 200.0f
    static constexpr float kThornAreaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kThornAreaData = \
             {0x54C0F79Au, 0x00000000u, { kThornAreaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage_hero: 16.0f
    static constexpr float kBonusDamageHeroLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusDamageHeroData = \
             {0xF2E8994Du, 0x00000000u, { kBonusDamageHeroLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage_creep: 4.0f
    static constexpr float kBonusDamageCreepLevels[] = {4.0f};
    static constexpr ::dota::SpecialData kBonusDamageCreepData = \
             {0x3012DED6u, 0x00000000u, { kBonusDamageCreepLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 10.0f
    static constexpr float kDurationLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter — `item_river_painter`.
    /// Target: CTargetedPointItem
class RiverPainter : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    int32_t RiverPaintColor() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRiverPaintColor); } // m_iRiverPaintColor
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter2 — `item_river_painter2`.
    /// Target: CTargetedPointItem
class RiverPainter2 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter3 — `item_river_painter3`.
    /// Target: CTargetedPointItem
class RiverPainter3 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter3;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter4 — `item_river_painter4`.
    /// Target: CTargetedPointItem
class RiverPainter4 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter4;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter5 — `item_river_painter5`.
    /// Target: CTargetedPointItem
class RiverPainter5 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter5;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter6 — `item_river_painter6`.
    /// Target: CTargetedPointItem
class RiverPainter6 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter6;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RiverPainter7 — `item_river_painter7`.
    /// Target: CTargetedPointItem
class RiverPainter7 : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RiverPainter7;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// paint_duration: 900.0
    Special<dota::Duration> PaintDuration() const noexcept { return Special<dota::Duration>{h_, &kPaintDurationData}; }
    // kData paint_duration: 900.0f
    static constexpr float kPaintDurationLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kPaintDurationData = \
             {0xEB4BE72Cu, 0x00000000u, { kPaintDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Robe — `item_robe`.
    /// Target: CPassiveItem
class Robe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Robe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_intellect: 6.0
    Special<float> BonusIntellect() const noexcept { return Special<float>{h_, &kBonusIntellectData}; }
    // kData bonus_intellect: 6.0f
    static constexpr float kBonusIntellectLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBonusIntellectData = \
             {0x41160197u, 0x00000000u, { kBonusIntellectLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RoshansBanner — `item_roshans_banner`.
    /// Target: CTargetedPointItem
class RoshansBanner : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::RoshansBanner;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 600.0/900.0/1200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// duration: 120.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// health: 6.0/8.0/10.0
    Special<dota::Health> Health() const noexcept { return Special<dota::Health>{h_, &kHealthData}; }
    /// health_tooltip: 6.0/8.0/10.0
    Special<float> HealthTooltip() const noexcept { return Special<float>{h_, &kHealthTooltipData}; }
    /// hp_bonus: 75.0
    Special<dota::Health> HpBonus() const noexcept { return Special<dota::Health>{h_, &kHpBonusData}; }
    /// damage_bonus: 50.0
    Special<dota::Damage> DamageBonus() const noexcept { return Special<dota::Damage>{h_, &kDamageBonusData}; }
    /// model_scale: 25.0
    Special<float> ModelScale() const noexcept { return Special<float>{h_, &kModelScaleData}; }
    /// buff_linger_duration: 0.1
    Special<dota::Duration> BuffLingerDuration() const noexcept { return Special<dota::Duration>{h_, &kBuffLingerDurationData}; }
    /// max_level: 3.0
    Special<float> MaxLevel() const noexcept { return Special<float>{h_, &kMaxLevelData}; }
    // kData radius: 600.0f/900.0f/1200.0f
    static constexpr float kRadiusLevels[] = {600.0f, 900.0f, 1200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 120.0f
    static constexpr float kDurationLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health: 6.0f/8.0f/10.0f
    static constexpr float kHealthLevels[] = {6.0f, 8.0f, 10.0f};
    static constexpr ::dota::SpecialData kHealthData = \
             {0x6B98ED8Fu, 0x00000000u, { kHealthLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_tooltip: 6.0f/8.0f/10.0f
    static constexpr float kHealthTooltipLevels[] = {6.0f, 8.0f, 10.0f};
    static constexpr ::dota::SpecialData kHealthTooltipData = \
             {0x6E10111Bu, 0x00000000u, { kHealthTooltipLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_bonus: 75.0f
    static constexpr float kHpBonusLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kHpBonusData = \
             {0x5541A801u, 0x00000000u, { kHpBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_bonus: 50.0f
    static constexpr float kDamageBonusLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kDamageBonusData = \
             {0xB909007Cu, 0x00000000u, { kDamageBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData model_scale: 25.0f
    static constexpr float kModelScaleLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kModelScaleData = \
             {0x2180145Fu, 0x00000000u, { kModelScaleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData buff_linger_duration: 0.1f
    static constexpr float kBuffLingerDurationLevels[] = {0.1f};
    static constexpr ::dota::SpecialData kBuffLingerDurationData = \
             {0x020A7E83u, 0x00000000u, { kBuffLingerDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_level: 3.0f
    static constexpr float kMaxLevelLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kMaxLevelData = \
             {0x82DC2AE0u, 0x00000000u, { kMaxLevelLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RoyalJelly — `item_royal_jelly`.
    /// Target: CTargetedUnitItem
class RoyalJelly : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::RoyalJelly;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// health_regen: 2.5
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// mana_regen: 1.25
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// regen_duration: 8.0
    Special<dota::Duration> RegenDuration() const noexcept { return Special<dota::Duration>{h_, &kRegenDurationData}; }
    /// max_charges: 10.0
    Special<float> MaxCharges() const noexcept { return Special<float>{h_, &kMaxChargesData}; }
    /// bonus_health: 50.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 50.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// use_cooldown: 12.0
    Special<dota::Duration> UseCooldown() const noexcept { return Special<dota::Duration>{h_, &kUseCooldownData}; }
    // kData health_regen: 2.5f
    static constexpr float kHealthRegenLevels[] = {2.5f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 1.25f
    static constexpr float kManaRegenLevels[] = {1.25f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData regen_duration: 8.0f
    static constexpr float kRegenDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kRegenDurationData = \
             {0x3C8A813Bu, 0x00000000u, { kRegenDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_charges: 10.0f
    static constexpr float kMaxChargesLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMaxChargesData = \
             {0x51CA0323u, 0x00000000u, { kMaxChargesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 50.0f
    static constexpr float kBonusHealthLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 50.0f
    static constexpr float kBonusManaLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData use_cooldown: 12.0f
    static constexpr float kUseCooldownLevels[] = {12.0f};
    static constexpr ::dota::SpecialData kUseCooldownData = \
             {0x24D2CC7Cu, 0x00000000u, { kUseCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// RoyaleWithCheese — `item_royale_with_cheese`.
    /// Target: CNoTargetItem
class RoyaleWithCheese : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::RoyaleWithCheese;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// health_restore: 3000.0
    Special<dota::Health> HealthRestore() const noexcept { return Special<dota::Health>{h_, &kHealthRestoreData}; }
    /// mana_restore: 2000.0
    Special<dota::Mana> ManaRestore() const noexcept { return Special<dota::Mana>{h_, &kManaRestoreData}; }
    /// shield: 500.0
    Special<float> Shield() const noexcept { return Special<float>{h_, &kShieldData}; }
    /// regen: 100.0
    Special<float> Regen() const noexcept { return Special<float>{h_, &kRegenData}; }
    /// idle: 5.0
    Special<float> Idle() const noexcept { return Special<float>{h_, &kIdleData}; }
    /// duration: 5.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData health_restore: 3000.0f
    static constexpr float kHealthRestoreLevels[] = {3000.0f};
    static constexpr ::dota::SpecialData kHealthRestoreData = \
             {0x31FA1732u, 0x00000000u, { kHealthRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_restore: 2000.0f
    static constexpr float kManaRestoreLevels[] = {2000.0f};
    static constexpr ::dota::SpecialData kManaRestoreData = \
             {0xF1149417u, 0x00000000u, { kManaRestoreLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData shield: 500.0f
    static constexpr float kShieldLevels[] = {500.0f};
    static constexpr ::dota::SpecialData kShieldData = \
             {0x337519B0u, 0x00000000u, { kShieldLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData regen: 100.0f
    static constexpr float kRegenLevels[] = {100.0f};
    static constexpr ::dota::SpecialData kRegenData = \
             {0x00FF331Au, 0x00000000u, { kRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData idle: 5.0f
    static constexpr float kIdleLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kIdleData = \
             {0xC301CF93u, 0x00000000u, { kIdleLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 5.0f
    static constexpr float kDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SafetyBubble — `item_safety_bubble`.
    /// Target: CPassiveItem
class SafetyBubble : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SafetyBubble;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    bool Unequipped() const noexcept { return ReadField<bool>(schema::FieldId::m_bUnequipped); } // m_bUnequipped
    /// shield: 125.0
    Special<float> Shield() const noexcept { return Special<float>{h_, &kShieldData}; }
    /// restore_time: 8.0
    Special<dota::Duration> RestoreTime() const noexcept { return Special<dota::Duration>{h_, &kRestoreTimeData}; }
    /// bonus_hp_regen: 0.0
    Special<float> BonusHpRegen() const noexcept { return Special<float>{h_, &kBonusHpRegenData}; }
    // kData shield: 125.0f
    static constexpr float kShieldLevels[] = {125.0f};
    static constexpr ::dota::SpecialData kShieldData = \
             {0x337519B0u, 0x00000000u, { kShieldLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData restore_time: 8.0f
    static constexpr float kRestoreTimeLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kRestoreTimeData = \
             {0x67DEC2EBu, 0x00000000u, { kRestoreTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp_regen: 0.0f
    static constexpr float kBonusHpRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHpRegenData = \
             {0x49954543u, 0x00000000u, { kBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SamplePicker — `item_sample_picker`.
    /// Target: CPassiveItem
class SamplePicker : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SamplePicker;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// SamuraiTabi — `item_samurai_tabi`.
    /// Target: CPassiveItem
class SamuraiTabi : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SamuraiTabi;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Sange — `item_sange`.
    /// Target: CPassiveItem
class Sange : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Sange;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 16.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// slow_resistance: 25.0
    Special<float> SlowResistance() const noexcept { return Special<float>{h_, &kSlowResistanceData}; }
    /// hp_regen_amp: 16.0
    Special<float> HpRegenAmp() const noexcept { return Special<float>{h_, &kHpRegenAmpData}; }
    // kData bonus_strength: 16.0f
    static constexpr float kBonusStrengthLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_resistance: 25.0f
    static constexpr float kSlowResistanceLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kSlowResistanceData = \
             {0xC9C052E0u, 0x00000000u, { kSlowResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen_amp: 16.0f
    static constexpr float kHpRegenAmpLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kHpRegenAmpData = \
             {0x997AD6BEu, 0x00000000u, { kHpRegenAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SangeAndYasha — `item_sange_and_yasha`.
    /// Target: CPassiveItem
class SangeAndYasha : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SangeAndYasha;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_strength: 16.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_agility: 16.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    /// status_resistance: 16.0
    Special<float> StatusResistance() const noexcept { return Special<float>{h_, &kStatusResistanceData}; }
    /// bonus_attack_speed: 20.0
    Special<float> BonusAttackSpeed() const noexcept { return Special<float>{h_, &kBonusAttackSpeedData}; }
    /// movement_speed_percent_bonus_melee: 10.0
    Special<float> MovementSpeedPercentBonusMelee() const noexcept { return Special<float>{h_, &kMovementSpeedPercentBonusMeleeData}; }
    /// movement_speed_percent_bonus: 10.0
    Special<float> MovementSpeedPercentBonus() const noexcept { return Special<float>{h_, &kMovementSpeedPercentBonusData}; }
    /// hp_regen_amp: 20.0
    Special<float> HpRegenAmp() const noexcept { return Special<float>{h_, &kHpRegenAmpData}; }
    /// slow_resistance: 30.0
    Special<float> SlowResistance() const noexcept { return Special<float>{h_, &kSlowResistanceData}; }
    // kData bonus_strength: 16.0f
    static constexpr float kBonusStrengthLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_agility: 16.0f
    static constexpr float kBonusAgilityLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData status_resistance: 16.0f
    static constexpr float kStatusResistanceLevels[] = {16.0f};
    static constexpr ::dota::SpecialData kStatusResistanceData = \
             {0xD14EF6F5u, 0x00000000u, { kStatusResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_attack_speed: 20.0f
    static constexpr float kBonusAttackSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kBonusAttackSpeedData = \
             {0x0D1C77E5u, 0x00000000u, { kBonusAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_percent_bonus_melee: 10.0f
    static constexpr float kMovementSpeedPercentBonusMeleeLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPercentBonusMeleeData = \
             {0x2A90EE01u, 0x00000000u, { kMovementSpeedPercentBonusMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_percent_bonus: 10.0f
    static constexpr float kMovementSpeedPercentBonusLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kMovementSpeedPercentBonusData = \
             {0x51AF41CAu, 0x00000000u, { kMovementSpeedPercentBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen_amp: 20.0f
    static constexpr float kHpRegenAmpLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kHpRegenAmpData = \
             {0x997AD6BEu, 0x00000000u, { kHpRegenAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData slow_resistance: 30.0f
    static constexpr float kSlowResistanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kSlowResistanceData = \
             {0xC9C052E0u, 0x00000000u, { kSlowResistanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Satanic — `item_satanic`.
    /// Target: CNoTargetItem
class Satanic : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::Satanic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// bonus_strength: 25.0
    Special<float> BonusStrength() const noexcept { return Special<float>{h_, &kBonusStrengthData}; }
    /// bonus_damage: 25.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// lifesteal_percent: 25.0
    Special<dota::Percent> LifestealPercent() const noexcept { return Special<dota::Percent>{h_, &kLifestealPercentData}; }
    /// unholy_lifesteal_percent: 145.0
    Special<dota::Percent> UnholyLifestealPercent() const noexcept { return Special<dota::Percent>{h_, &kUnholyLifestealPercentData}; }
    /// unholy_lifesteal_total_tooltip: 175.0
    Special<float> UnholyLifestealTotalTooltip() const noexcept { return Special<float>{h_, &kUnholyLifestealTotalTooltipData}; }
    /// unholy_duration: 6.0
    Special<dota::Duration> UnholyDuration() const noexcept { return Special<dota::Duration>{h_, &kUnholyDurationData}; }
    // kData bonus_strength: 25.0f
    static constexpr float kBonusStrengthLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusStrengthData = \
             {0x4CF3EAC4u, 0x00000000u, { kBonusStrengthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 25.0f
    static constexpr float kBonusDamageLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData lifesteal_percent: 25.0f
    static constexpr float kLifestealPercentLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kLifestealPercentData = \
             {0x24F0CD0Cu, 0x00000000u, { kLifestealPercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_lifesteal_percent: 145.0f
    static constexpr float kUnholyLifestealPercentLevels[] = {145.0f};
    static constexpr ::dota::SpecialData kUnholyLifestealPercentData = \
             {0x83928238u, 0x00000000u, { kUnholyLifestealPercentLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_lifesteal_total_tooltip: 175.0f
    static constexpr float kUnholyLifestealTotalTooltipLevels[] = {175.0f};
    static constexpr ::dota::SpecialData kUnholyLifestealTotalTooltipData = \
             {0x110DE057u, 0x00000000u, { kUnholyLifestealTotalTooltipLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData unholy_duration: 6.0f
    static constexpr float kUnholyDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kUnholyDurationData = \
             {0x4814ECD1u, 0x00000000u, { kUnholyDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Satchel — `item_satchel`.
    /// Target: CPassiveItem
class Satchel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Satchel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// SearingSignet — `item_searing_signet`.
    /// Target: CPassiveItem
class SearingSignet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SearingSignet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// damage_threshold: 60.0
    Special<float> DamageThreshold() const noexcept { return Special<float>{h_, &kDamageThresholdData}; }
    /// burn_damage: 75.0
    Special<dota::Damage> BurnDamage() const noexcept { return Special<dota::Damage>{h_, &kBurnDamageData}; }
    /// burn_duration: 6.0
    Special<dota::Duration> BurnDuration() const noexcept { return Special<dota::Duration>{h_, &kBurnDurationData}; }
    /// burn_tickrate: 0.25
    Special<float> BurnTickrate() const noexcept { return Special<float>{h_, &kBurnTickrateData}; }
    /// creep_penalty: 50.0
    Special<float> CreepPenalty() const noexcept { return Special<float>{h_, &kCreepPenaltyData}; }
    /// max_range: 2000.0
    Special<dota::Distance> MaxRange() const noexcept { return Special<dota::Distance>{h_, &kMaxRangeData}; }
    // kData damage_threshold: 60.0f
    static constexpr float kDamageThresholdLevels[] = {60.0f};
    static constexpr ::dota::SpecialData kDamageThresholdData = \
             {0x9C00B610u, 0x00000000u, { kDamageThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_damage: 75.0f
    static constexpr float kBurnDamageLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kBurnDamageData = \
             {0xB9BFBBC0u, 0x00000000u, { kBurnDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_duration: 6.0f
    static constexpr float kBurnDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kBurnDurationData = \
             {0x8EB7B88Du, 0x00000000u, { kBurnDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData burn_tickrate: 0.25f
    static constexpr float kBurnTickrateLevels[] = {0.25f};
    static constexpr ::dota::SpecialData kBurnTickrateData = \
             {0xA631D596u, 0x00000000u, { kBurnTickrateLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData creep_penalty: 50.0f
    static constexpr float kCreepPenaltyLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kCreepPenaltyData = \
             {0x2E241778u, 0x00000000u, { kCreepPenaltyLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_range: 2000.0f
    static constexpr float kMaxRangeLevels[] = {2000.0f};
    static constexpr ::dota::SpecialData kMaxRangeData = \
             {0xE67D713Fu, 0x00000000u, { kMaxRangeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SeedsOfSerenity — `item_seeds_of_serenity`.
    /// Target: CTargetedPointItem
class SeedsOfSerenity : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SeedsOfSerenity;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 400.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_health_regen: 0.0
    Special<float> BonusHealthRegen() const noexcept { return Special<float>{h_, &kBonusHealthRegenData}; }
    /// aura_health_regen: 3.0
    Special<float> AuraHealthRegen() const noexcept { return Special<float>{h_, &kAuraHealthRegenData}; }
    /// aura_health_regen_pct: 25.0
    Special<dota::Percent> AuraHealthRegenPct() const noexcept { return Special<dota::Percent>{h_, &kAuraHealthRegenPctData}; }
    /// duration: 8.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData radius: 400.0f
    static constexpr float kRadiusLevels[] = {400.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health_regen: 0.0f
    static constexpr float kBonusHealthRegenLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthRegenData = \
             {0xCB817FB5u, 0x00000000u, { kBonusHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen: 3.0f
    static constexpr float kAuraHealthRegenLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kAuraHealthRegenData = \
             {0x9A07839Fu, 0x00000000u, { kAuraHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_health_regen_pct: 25.0f
    static constexpr float kAuraHealthRegenPctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kAuraHealthRegenPctData = \
             {0xF176D847u, 0x00000000u, { kAuraHealthRegenPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 8.0f
    static constexpr float kDurationLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SeerStone — `item_seer_stone`.
    /// Target: CTargetedPointItem
class SeerStone : public CTargetedPointItem {
public:
    static constexpr ItemId kId = ItemId::SeerStone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedPointItem;
    using Base::Base;
    /// radius: 800.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// cast_range_bonus: 350.0
    Special<dota::Distance> CastRangeBonus() const noexcept { return Special<dota::Distance>{h_, &kCastRangeBonusData}; }
    /// vision_bonus: 350.0
    Special<float> VisionBonus() const noexcept { return Special<float>{h_, &kVisionBonusData}; }
    /// mana_regen: 10.0
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    /// duration: 6.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData radius: 800.0f
    static constexpr float kRadiusLevels[] = {800.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_range_bonus: 350.0f
    static constexpr float kCastRangeBonusLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kCastRangeBonusData = \
             {0xC6E269C4u, 0x00000000u, { kCastRangeBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_bonus: 350.0f
    static constexpr float kVisionBonusLevels[] = {350.0f};
    static constexpr ::dota::SpecialData kVisionBonusData = \
             {0x322A04C5u, 0x00000000u, { kVisionBonusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 10.0f
    static constexpr float kManaRegenLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 6.0f
    static constexpr float kDurationLevels[] = {6.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SerratedShiv — `item_serrated_shiv`.
    /// Target: CPassiveItem
class SerratedShiv : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SerratedShiv;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// proc_chance: 30.0
    Special<float> ProcChance() const noexcept { return Special<float>{h_, &kProcChanceData}; }
    /// hp_dmg: 10.0
    Special<float> HpDmg() const noexcept { return Special<float>{h_, &kHpDmgData}; }
    /// hp_dmg_rosh: 200.0
    Special<float> HpDmgRosh() const noexcept { return Special<float>{h_, &kHpDmgRoshData}; }
    // kData proc_chance: 30.0f
    static constexpr float kProcChanceLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kProcChanceData = \
             {0xD0C88BA2u, 0x00000000u, { kProcChanceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_dmg: 10.0f
    static constexpr float kHpDmgLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kHpDmgData = \
             {0x4BFE492Au, 0x00000000u, { kHpDmgLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_dmg_rosh: 200.0f
    static constexpr float kHpDmgRoshLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kHpDmgRoshData = \
             {0x5D8858DBu, 0x00000000u, { kHpDmgRoshLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ShadowAmulet — `item_shadow_amulet`.
    /// Target: CTargetedUnitItem
class ShadowAmulet : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::ShadowAmulet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    float LastTimeCast() const noexcept { return ReadField<float>(schema::FieldId::m_flLastTimeCast); } // m_flLastTimeCast
    /// fade_time: 1.25
    Special<dota::Duration> FadeTime() const noexcept { return Special<dota::Duration>{h_, &kFadeTimeData}; }
    /// movement_speed_reduction: 35.0
    Special<float> MovementSpeedReduction() const noexcept { return Special<float>{h_, &kMovementSpeedReductionData}; }
    /// fade_duration: 3.5
    Special<dota::Duration> FadeDuration() const noexcept { return Special<dota::Duration>{h_, &kFadeDurationData}; }
    // kData fade_time: 1.25f
    static constexpr float kFadeTimeLevels[] = {1.25f};
    static constexpr ::dota::SpecialData kFadeTimeData = \
             {0xA989B025u, 0x00000000u, { kFadeTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData movement_speed_reduction: 35.0f
    static constexpr float kMovementSpeedReductionLevels[] = {35.0f};
    static constexpr ::dota::SpecialData kMovementSpeedReductionData = \
             {0x06185F1Au, 0x00000000u, { kMovementSpeedReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData fade_duration: 3.5f
    static constexpr float kFadeDurationLevels[] = {3.5f};
    static constexpr ::dota::SpecialData kFadeDurationData = \
             {0x1F792DCCu, 0x00000000u, { kFadeDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Shawl — `item_shawl`.
    /// Target: CPassiveItem
class Shawl : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Shawl;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_magical_armor: 10.0
    Special<float> BonusMagicalArmor() const noexcept { return Special<float>{h_, &kBonusMagicalArmorData}; }
    /// tooltip_resist: 10.0
    Special<float> TooltipResist() const noexcept { return Special<float>{h_, &kTooltipResistData}; }
    // kData bonus_magical_armor: 10.0f
    static constexpr float kBonusMagicalArmorLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kBonusMagicalArmorData = \
             {0x684FBC75u, 0x00000000u, { kBonusMagicalArmorLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tooltip_resist: 10.0f
    static constexpr float kTooltipResistLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kTooltipResistData = \
             {0x1FF8B2BFu, 0x00000000u, { kTooltipResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SistersShroud — `item_sisters_shroud`.
    /// Target: CPassiveItem
class SistersShroud : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SistersShroud;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// hp_threshold: 50.0
    Special<float> HpThreshold() const noexcept { return Special<float>{h_, &kHpThresholdData}; }
    /// evasion_max: 150.0
    Special<float> EvasionMax() const noexcept { return Special<float>{h_, &kEvasionMaxData}; }
    /// evasion_loss: 75.0
    Special<float> EvasionLoss() const noexcept { return Special<float>{h_, &kEvasionLossData}; }
    /// max_duration: 5.0
    Special<dota::Duration> MaxDuration() const noexcept { return Special<dota::Duration>{h_, &kMaxDurationData}; }
    // kData hp_threshold: 50.0f
    static constexpr float kHpThresholdLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kHpThresholdData = \
             {0x39620339u, 0x00000000u, { kHpThresholdLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData evasion_max: 150.0f
    static constexpr float kEvasionMaxLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kEvasionMaxData = \
             {0x73DBA0B1u, 0x00000000u, { kEvasionMaxLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData evasion_loss: 75.0f
    static constexpr float kEvasionLossLevels[] = {75.0f};
    static constexpr ::dota::SpecialData kEvasionLossData = \
             {0x4E12EFA2u, 0x00000000u, { kEvasionLossLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_duration: 5.0f
    static constexpr float kMaxDurationLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kMaxDurationData = \
             {0xDD212BCEu, 0x00000000u, { kMaxDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Skadi — `item_skadi`.
    /// Target: CPassiveItem
class Skadi : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Skadi;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_all_stats: 32.0
    Special<float> BonusAllStats() const noexcept { return Special<float>{h_, &kBonusAllStatsData}; }
    /// bonus_health: 0.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana: 0.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// cold_slow_melee: -20.0
    Special<float> ColdSlowMelee() const noexcept { return Special<float>{h_, &kColdSlowMeleeData}; }
    /// cold_attack_slow_melee: -25.0
    Special<float> ColdAttackSlowMelee() const noexcept { return Special<float>{h_, &kColdAttackSlowMeleeData}; }
    /// cold_slow_ranged: -40.0
    Special<float> ColdSlowRanged() const noexcept { return Special<float>{h_, &kColdSlowRangedData}; }
    /// cold_attack_slow_ranged: -25.0
    Special<float> ColdAttackSlowRanged() const noexcept { return Special<float>{h_, &kColdAttackSlowRangedData}; }
    /// cold_duration: 3.0
    Special<dota::Duration> ColdDuration() const noexcept { return Special<dota::Duration>{h_, &kColdDurationData}; }
    /// restoration_reduction: 50.0
    Special<float> RestorationReduction() const noexcept { return Special<float>{h_, &kRestorationReductionData}; }
    // kData bonus_all_stats: 32.0f
    static constexpr float kBonusAllStatsLevels[] = {32.0f};
    static constexpr ::dota::SpecialData kBonusAllStatsData = \
             {0xB1F37C2Cu, 0x00000000u, { kBonusAllStatsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 0.0f
    static constexpr float kBonusHealthLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana: 0.0f
    static constexpr float kBonusManaLevels[] = {0.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cold_slow_melee: -20.0f
    static constexpr float kColdSlowMeleeLevels[] = {-20.0f};
    static constexpr ::dota::SpecialData kColdSlowMeleeData = \
             {0x39DC52E6u, 0x00000000u, { kColdSlowMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cold_attack_slow_melee: -25.0f
    static constexpr float kColdAttackSlowMeleeLevels[] = {-25.0f};
    static constexpr ::dota::SpecialData kColdAttackSlowMeleeData = \
             {0x0E587657u, 0x00000000u, { kColdAttackSlowMeleeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cold_slow_ranged: -40.0f
    static constexpr float kColdSlowRangedLevels[] = {-40.0f};
    static constexpr ::dota::SpecialData kColdSlowRangedData = \
             {0x905521DDu, 0x00000000u, { kColdSlowRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cold_attack_slow_ranged: -25.0f
    static constexpr float kColdAttackSlowRangedLevels[] = {-25.0f};
    static constexpr ::dota::SpecialData kColdAttackSlowRangedData = \
             {0xBD800C4Eu, 0x00000000u, { kColdAttackSlowRangedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cold_duration: 3.0f
    static constexpr float kColdDurationLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kColdDurationData = \
             {0xD34342B0u, 0x00000000u, { kColdDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData restoration_reduction: 50.0f
    static constexpr float kRestorationReductionLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kRestorationReductionData = \
             {0x87A1CBF1u, 0x00000000u, { kRestorationReductionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SlimeVial — `item_slime_vial`.
    /// Target: CPassiveItem
class SlimeVial : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SlimeVial;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Slippers — `item_slippers`.
    /// Target: CPassiveItem
class Slippers : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Slippers;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_agility: 3.0
    Special<float> BonusAgility() const noexcept { return Special<float>{h_, &kBonusAgilityData}; }
    // kData bonus_agility: 3.0f
    static constexpr float kBonusAgilityLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusAgilityData = \
             {0x4600CE84u, 0x00000000u, { kBonusAgilityLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SmokeOfDeceit — `item_smoke_of_deceit`.
    /// Target: CNoTargetItem
class SmokeOfDeceit : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::SmokeOfDeceit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// application_radius: 1200.0
    Special<dota::Distance> ApplicationRadius() const noexcept { return Special<dota::Distance>{h_, &kApplicationRadiusData}; }
    /// visibility_radius: 1025.0
    Special<dota::Distance> VisibilityRadius() const noexcept { return Special<dota::Distance>{h_, &kVisibilityRadiusData}; }
    /// bonus_movement_speed: 25.0
    Special<float> BonusMovementSpeed() const noexcept { return Special<float>{h_, &kBonusMovementSpeedData}; }
    /// duration: 50.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    /// second_cast_cooldown: 2.0
    Special<dota::Duration> SecondCastCooldown() const noexcept { return Special<dota::Duration>{h_, &kSecondCastCooldownData}; }
    /// secondary_application_radius: 300.0
    Special<dota::Distance> SecondaryApplicationRadius() const noexcept { return Special<dota::Distance>{h_, &kSecondaryApplicationRadiusData}; }
    // kData application_radius: 1200.0f
    static constexpr float kApplicationRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kApplicationRadiusData = \
             {0x93E77DBCu, 0x00000000u, { kApplicationRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData visibility_radius: 1025.0f
    static constexpr float kVisibilityRadiusLevels[] = {1025.0f};
    static constexpr ::dota::SpecialData kVisibilityRadiusData = \
             {0xFD67729Cu, 0x00000000u, { kVisibilityRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_movement_speed: 25.0f
    static constexpr float kBonusMovementSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kBonusMovementSpeedData = \
             {0x8687002Cu, 0x00000000u, { kBonusMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 50.0f
    static constexpr float kDurationLevels[] = {50.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData second_cast_cooldown: 2.0f
    static constexpr float kSecondCastCooldownLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kSecondCastCooldownData = \
             {0x4DA093FFu, 0x00000000u, { kSecondCastCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData secondary_application_radius: 300.0f
    static constexpr float kSecondaryApplicationRadiusLevels[] = {300.0f};
    static constexpr ::dota::SpecialData kSecondaryApplicationRadiusData = \
             {0x7AC13513u, 0x00000000u, { kSecondaryApplicationRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// SobiMask — `item_sobi_mask`.
    /// Target: CPassiveItem
class SobiMask : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::SobiMask;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana_regen: 0.7
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_mana_regen: 0.7f
    static constexpr float kBonusManaRegenLevels[] = {0.7f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};


} // namespace dota::items
