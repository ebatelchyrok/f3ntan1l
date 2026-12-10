#pragma once

// shard of the items.gen.hpp umbrella

#include "dota/ability_base.hpp"
#include "dota/async.hpp"

namespace dota::items {

    /// DagonUpgraded4 — `item_dagon_upgraded4`.
    /// Target: CPassiveItem
class DagonUpgraded4 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded4;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DagonUpgraded5 — `item_dagon_upgraded5`.
    /// Target: CPassiveItem
class DagonUpgraded5 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded5;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DataDriven — `item_data_driven`.
    /// Target: CPassiveItem
class DataDriven : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DataDriven;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    bool ProcsMagicStick() const noexcept { return ReadField<bool>(schema::FieldId::m_bProcsMagicStick); } // m_bProcsMagicStick
    bool IsSharedWithTeammates() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsSharedWithTeammates); } // m_bIsSharedWithTeammates
    bool CastFilterRejectCaster() const noexcept { return ReadField<bool>(schema::FieldId::m_bCastFilterRejectCaster); } // m_bCastFilterRejectCaster
    float AnimationPlaybackRate() const noexcept { return ReadField<float>(schema::FieldId::m_fAnimationPlaybackRate); } // m_fAnimationPlaybackRate
    float AOERadius() const noexcept { return ReadField<float>(schema::FieldId::m_fAOERadius); } // m_fAOERadius
};

    /// DeathGoldDropped — `item_death_gold_dropped`.
    /// Target: CPassiveItem
class DeathGoldDropped : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DeathGoldDropped;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DiffusalBladeLevel2 — `item_diffusal_blade_level2`.
    /// Target: CPassiveItem
class DiffusalBladeLevel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DiffusalBladeLevel2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DivineRapier — `item_divine_rapier`.
    /// Target: CPassiveItem
class DivineRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DivineRapier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DustofAppearance — `item_dustof_appearance`.
    /// Target: CPassiveItem
class DustofAppearance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DustofAppearance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// DynamiteJacket — `item_dynamite_jacket`.
    /// Target: CPassiveItem
class DynamiteJacket : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DynamiteJacket;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// EagleEye — `item_eagle_eye`.
    /// Target: CPassiveItem
class EagleEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EagleEye;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTempViewer); } // m_iTempViewer
    int32_t Team() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTeam); } // m_iTeam
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
};

    /// Eaglehorn — `item_eaglehorn`.
    /// Target: CPassiveItem
class Eaglehorn : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Eaglehorn;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// EldwurmsEdda — `item_eldwurms_edda`.
    /// Target: CPassiveItem
class EldwurmsEdda : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EldwurmsEdda;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// intellect_pct: 25.0
    Special<dota::Percent> IntellectPct() const noexcept { return Special<dota::Percent>{h_, &kIntellectPctData}; }
    // kData intellect_pct: 25.0f
    static constexpr float kIntellectPctLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kIntellectPctData = \
             {0x4DFF39E3u, 0x00000000u, { kIntellectPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EmptyBottle — `item_empty_bottle`.
    /// Target: CPassiveItem
class EmptyBottle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EmptyBottle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t StoredRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStoredRuneType); } // m_iStoredRuneType
    float StoredRuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneTime); } // m_fStoredRuneTime
    float StoredRuneSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneSpawnTime); } // m_fStoredRuneSpawnTime
};

    /// EnhancementDominant — `item_enhancement_dominant`.
    /// Target: CPassiveItem
class EnhancementDominant : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementDominant;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// attack_speed: 25.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    /// magic_resist: 15.0
    Special<float> MagicResist() const noexcept { return Special<float>{h_, &kMagicResistData}; }
    /// bonus_health: 205.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    // kData attack_speed: 25.0f
    static constexpr float kAttackSpeedLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData magic_resist: 15.0f
    static constexpr float kMagicResistLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kMagicResistData = \
             {0x7D84C53Bu, 0x00000000u, { kMagicResistLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_health: 205.0f
    static constexpr float kBonusHealthLevels[] = {205.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementFierce — `item_enhancement_fierce`.
    /// Target: CPassiveItem
class EnhancementFierce : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementFierce;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// movement_speed: 30.0
    Special<float> MovementSpeed() const noexcept { return Special<float>{h_, &kMovementSpeedData}; }
    /// bonus_night_vision: 250.0
    Special<float> BonusNightVision() const noexcept { return Special<float>{h_, &kBonusNightVisionData}; }
    /// bonus_damage: 15.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    // kData movement_speed: 30.0f
    static constexpr float kMovementSpeedLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kMovementSpeedData = \
             {0x1F1A79C0u, 0x00000000u, { kMovementSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_night_vision: 250.0f
    static constexpr float kBonusNightVisionLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kBonusNightVisionData = \
             {0xD1C6832Eu, 0x00000000u, { kBonusNightVisionLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 15.0f
    static constexpr float kBonusDamageLevels[] = {15.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementHulking — `item_enhancement_hulking`.
    /// Target: CPassiveItem
class EnhancementHulking : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementHulking;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// max_health: 5.0
    Special<float> MaxHealth() const noexcept { return Special<float>{h_, &kMaxHealthData}; }
    /// max_health_regen: 1.5
    Special<float> MaxHealthRegen() const noexcept { return Special<float>{h_, &kMaxHealthRegenData}; }
    /// attack_speed: -30.0
    Special<float> AttackSpeed() const noexcept { return Special<float>{h_, &kAttackSpeedData}; }
    // kData max_health: 5.0f
    static constexpr float kMaxHealthLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kMaxHealthData = \
             {0x18486F38u, 0x00000000u, { kMaxHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_health_regen: 1.5f
    static constexpr float kMaxHealthRegenLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kMaxHealthRegenData = \
             {0xD2862BFAu, 0x00000000u, { kMaxHealthRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData attack_speed: -30.0f
    static constexpr float kAttackSpeedLevels[] = {-30.0f};
    static constexpr ::dota::SpecialData kAttackSpeedData = \
             {0x0ABFA3B9u, 0x00000000u, { kAttackSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementManic — `item_enhancement_manic`.
    /// Target: CPassiveItem
class EnhancementManic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementManic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bat_reduce: 18.0
    Special<float> BatReduce() const noexcept { return Special<float>{h_, &kBatReduceData}; }
    /// cast_speed: 20.0
    Special<float> CastSpeed() const noexcept { return Special<float>{h_, &kCastSpeedData}; }
    /// vision_reduce: 20.0
    Special<float> VisionReduce() const noexcept { return Special<float>{h_, &kVisionReduceData}; }
    // kData bat_reduce: 18.0f
    static constexpr float kBatReduceLevels[] = {18.0f};
    static constexpr ::dota::SpecialData kBatReduceData = \
             {0xC64297B7u, 0x00000000u, { kBatReduceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData cast_speed: 20.0f
    static constexpr float kCastSpeedLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kCastSpeedData = \
             {0x95D3A75Eu, 0x00000000u, { kCastSpeedLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData vision_reduce: 20.0f
    static constexpr float kVisionReduceLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kVisionReduceData = \
             {0x70805468u, 0x00000000u, { kVisionReduceLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementNimble — `item_enhancement_nimble`.
    /// Target: CPassiveItem
class EnhancementNimble : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementNimble;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// movespeed_pct: 6.0/8.0
    Special<dota::Percent> MovespeedPct() const noexcept { return Special<dota::Percent>{h_, &kMovespeedPctData}; }
    /// bonus_damage: 12.0/18.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// hp_regen_reduce: 2.0/3.0
    Special<float> HpRegenReduce() const noexcept { return Special<float>{h_, &kHpRegenReduceData}; }
    // kData movespeed_pct: 6.0f/8.0f
    static constexpr float kMovespeedPctLevels[] = {6.0f, 8.0f};
    static constexpr ::dota::SpecialData kMovespeedPctData = \
             {0xCE622E47u, 0x00000000u, { kMovespeedPctLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_damage: 12.0f/18.0f
    static constexpr float kBonusDamageLevels[] = {12.0f, 18.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData hp_regen_reduce: 2.0f/3.0f
    static constexpr float kHpRegenReduceLevels[] = {2.0f, 3.0f};
    static constexpr ::dota::SpecialData kHpRegenReduceData = \
             {0xD815CB0Eu, 0x00000000u, { kHpRegenReduceLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementRestorative — `item_enhancement_restorative`.
    /// Target: CPassiveItem
class EnhancementRestorative : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementRestorative;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_mana: 200.0
    Special<dota::Mana> BonusMana() const noexcept { return Special<dota::Mana>{h_, &kBonusManaData}; }
    /// bonus_hp_regen: 8.0
    Special<float> BonusHpRegen() const noexcept { return Special<float>{h_, &kBonusHpRegenData}; }
    /// heal_amp: 10.0
    Special<float> HealAmp() const noexcept { return Special<float>{h_, &kHealAmpData}; }
    // kData bonus_mana: 200.0f
    static constexpr float kBonusManaLevels[] = {200.0f};
    static constexpr ::dota::SpecialData kBonusManaData = \
             {0x089E2706u, 0x00000000u, { kBonusManaLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_hp_regen: 8.0f
    static constexpr float kBonusHpRegenLevels[] = {8.0f};
    static constexpr ::dota::SpecialData kBonusHpRegenData = \
             {0x49954543u, 0x00000000u, { kBonusHpRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData heal_amp: 10.0f
    static constexpr float kHealAmpLevels[] = {10.0f};
    static constexpr ::dota::SpecialData kHealAmpData = \
             {0x3220271Au, 0x00000000u, { kHealAmpLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementThick — `item_enhancement_thick`.
    /// Target: CPassiveItem
class EnhancementThick : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementThick;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_health: 240.0
    Special<dota::Health> BonusHealth() const noexcept { return Special<dota::Health>{h_, &kBonusHealthData}; }
    /// bonus_mana_regen: 3.0
    Special<float> BonusManaRegen() const noexcept { return Special<float>{h_, &kBonusManaRegenData}; }
    // kData bonus_health: 240.0f
    static constexpr float kBonusHealthLevels[] = {240.0f};
    static constexpr ::dota::SpecialData kBonusHealthData = \
             {0xA3869F33u, 0x00000000u, { kBonusHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData bonus_mana_regen: 3.0f
    static constexpr float kBonusManaRegenLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kBonusManaRegenData = \
             {0x21834028u, 0x00000000u, { kBonusManaRegenLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementTimelss — `item_enhancement_timelss`.
    /// Target: CPassiveItem
class EnhancementTimelss : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTimelss;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// EnhancementTough — `item_enhancement_tough`.
    /// Target: CPassiveItem
class EnhancementTough : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTough;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// bonus_damage: 6.0/11.0/16.0
    Special<dota::Damage> BonusDamage() const noexcept { return Special<dota::Damage>{h_, &kBonusDamageData}; }
    /// armor: 0.0/5.0/7.0
    Special<float> Armor() const noexcept { return Special<float>{h_, &kArmorData}; }
    /// knockback_resist: 0.0/0.0/40.0
    Special<float> KnockbackResist() const noexcept { return Special<float>{h_, &kKnockbackResistData}; }
    // kData bonus_damage: 6.0f/11.0f/16.0f
    static constexpr float kBonusDamageLevels[] = {6.0f, 11.0f, 16.0f};
    static constexpr ::dota::SpecialData kBonusDamageData = \
             {0x72CE596Cu, 0x00000000u, { kBonusDamageLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData armor: 0.0f/5.0f/7.0f
    static constexpr float kArmorLevels[] = {0.0f, 5.0f, 7.0f};
    static constexpr ::dota::SpecialData kArmorData = \
             {0xF84984D4u, 0x00000000u, { kArmorLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData knockback_resist: 0.0f/0.0f/40.0f
    static constexpr float kKnockbackResistLevels[] = {0.0f, 0.0f, 40.0f};
    static constexpr ::dota::SpecialData kKnockbackResistData = \
             {0x24E0E977u, 0x00000000u, { kKnockbackResistLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// EnhancementVital — `item_enhancement_vital`.
    /// Target: CPassiveItem
class EnhancementVital : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementVital;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// health_regen: 2.25/3.0
    Special<float> HealthRegen() const noexcept { return Special<float>{h_, &kHealthRegenData}; }
    /// mana_regen: 0.0/0.8
    Special<float> ManaRegen() const noexcept { return Special<float>{h_, &kManaRegenData}; }
    // kData health_regen: 2.25f/3.0f
    static constexpr float kHealthRegenLevels[] = {2.25f, 3.0f};
    static constexpr ::dota::SpecialData kHealthRegenData = \
             {0x1CBFCB59u, 0x00000000u, { kHealthRegenLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData mana_regen: 0.0f/0.8f
    static constexpr float kManaRegenLevels[] = {0.0f, 0.8f};
    static constexpr ::dota::SpecialData kManaRegenData = \
             {0xE7080024u, 0x00000000u, { kManaRegenLevels, 2 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// ForagersKit — `item_foragers_kit`.
    /// Target: CPassiveItem
class ForagersKit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ForagersKit;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// gold_amount: 30.0
    Special<float> GoldAmount() const noexcept { return Special<float>{h_, &kGoldAmountData}; }
    /// radius: 1200.0
    Special<dota::Distance> Radius() const noexcept { return Special<dota::Distance>{h_, &kRadiusData}; }
    /// tree_radius: 250.0
    Special<dota::Distance> TreeRadius() const noexcept { return Special<dota::Distance>{h_, &kTreeRadiusData}; }
    /// tree_creation_interval: 5.0
    Special<dota::Duration> TreeCreationInterval() const noexcept { return Special<dota::Duration>{h_, &kTreeCreationIntervalData}; }
    /// max_trees: 3.0
    Special<float> MaxTrees() const noexcept { return Special<float>{h_, &kMaxTreesData}; }
    /// old_destroy_radius: 2500.0
    Special<dota::Distance> OldDestroyRadius() const noexcept { return Special<dota::Distance>{h_, &kOldDestroyRadiusData}; }
    // kData gold_amount: 30.0f
    static constexpr float kGoldAmountLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kGoldAmountData = \
             {0xDCD2CDA8u, 0x00000000u, { kGoldAmountLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData radius: 1200.0f
    static constexpr float kRadiusLevels[] = {1200.0f};
    static constexpr ::dota::SpecialData kRadiusData = \
             {0x0DBA4CB3u, 0x00000000u, { kRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tree_radius: 250.0f
    static constexpr float kTreeRadiusLevels[] = {250.0f};
    static constexpr ::dota::SpecialData kTreeRadiusData = \
             {0xA01505ACu, 0x00000000u, { kTreeRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData tree_creation_interval: 5.0f
    static constexpr float kTreeCreationIntervalLevels[] = {5.0f};
    static constexpr ::dota::SpecialData kTreeCreationIntervalData = \
             {0x27B00A29u, 0x00000000u, { kTreeCreationIntervalLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_trees: 3.0f
    static constexpr float kMaxTreesLevels[] = {3.0f};
    static constexpr ::dota::SpecialData kMaxTreesData = \
             {0xBB60F167u, 0x00000000u, { kMaxTreesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData old_destroy_radius: 2500.0f
    static constexpr float kOldDestroyRadiusLevels[] = {2500.0f};
    static constexpr ::dota::SpecialData kOldDestroyRadiusData = \
             {0xC2FB03DAu, 0x00000000u, { kOldDestroyRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// GemOfTrueSight — `item_gem_of_true_sight`.
    /// Target: CPassiveItem
class GemOfTrueSight : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GemOfTrueSight;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTempViewer); } // m_iTempViewer
    int32_t Team() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTeam); } // m_iTeam
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
};

    /// GhostScepter — `item_ghost_scepter`.
    /// Target: CPassiveItem
class GhostScepter : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GhostScepter;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// GlovesOfHaste — `item_gloves_of_haste`.
    /// Target: CPassiveItem
class GlovesOfHaste : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GlovesOfHaste;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// GreaterClarity — `item_greater_clarity`.
    /// Target: CPassiveItem
class GreaterClarity : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GreaterClarity;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// GreaterCritical — `item_greater_critical`.
    /// Target: CPassiveItem
class GreaterCritical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GreaterCritical;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// HornOfBattle — `item_horn_of_battle`.
    /// Target: CTargetedUnitItem
class HornOfBattle : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HornOfBattle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    /// mega_waves: 1.0
    Special<float> MegaWaves() const noexcept { return Special<float>{h_, &kMegaWavesData}; }
    // kData mega_waves: 1.0f
    static constexpr float kMegaWavesLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kMegaWavesData = \
             {0x2E06FE4Au, 0x00000000u, { kMegaWavesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// HornOfBattleGreater — `item_horn_of_battle_greater`.
    /// Target: CNoTargetItem
class HornOfBattleGreater : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::HornOfBattleGreater;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// mega_waves: 1.0
    Special<float> MegaWaves() const noexcept { return Special<float>{h_, &kMegaWavesData}; }
    // kData mega_waves: 1.0f
    static constexpr float kMegaWavesLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kMegaWavesData = \
             {0x2E06FE4Au, 0x00000000u, { kMegaWavesLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// InvisibilityEdge — `item_invisibility_edge`.
    /// Target: CPassiveItem
class InvisibilityEdge : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::InvisibilityEdge;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// IronwoodBranch — `item_ironwood_branch`.
    /// Target: CPassiveItem
class IronwoodBranch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::IronwoodBranch;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// JumpBoots — `item_jump_boots`.
    /// Target: CPassiveItem
class JumpBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::JumpBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// LesserCritical — `item_lesser_critical`.
    /// Target: CPassiveItem
class LesserCritical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::LesserCritical;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Lua — `item_lua`.
    /// Target: CPassiveItem
class Lua : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Lua;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// MadstoneBundle — `item_madstone_bundle`.
    /// Target: CNoTargetItem
class MadstoneBundle : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MadstoneBundle;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CNoTargetItem;
    using Base::Base;
    /// madstone_primary: 2.0/3.0/4.0
    Special<float> MadstonePrimary() const noexcept { return Special<float>{h_, &kMadstonePrimaryData}; }
    /// madstone_secondary: 1.0/2.0/3.0
    Special<float> MadstoneSecondary() const noexcept { return Special<float>{h_, &kMadstoneSecondaryData}; }
    /// turbo_madstone_primary: 3.0/4.0/6.0
    Special<float> TurboMadstonePrimary() const noexcept { return Special<float>{h_, &kTurboMadstonePrimaryData}; }
    /// turbo_madstone_secondary: 2.0/3.0/4.0
    Special<float> TurboMadstoneSecondary() const noexcept { return Special<float>{h_, &kTurboMadstoneSecondaryData}; }
    /// die_time: 20.0
    Special<float> DieTime() const noexcept { return Special<float>{h_, &kDieTimeData}; }
    // kData madstone_primary: 2.0f/3.0f/4.0f
    static constexpr float kMadstonePrimaryLevels[] = {2.0f, 3.0f, 4.0f};
    static constexpr ::dota::SpecialData kMadstonePrimaryData = \
             {0x5FDAEC77u, 0x00000000u, { kMadstonePrimaryLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData madstone_secondary: 1.0f/2.0f/3.0f
    static constexpr float kMadstoneSecondaryLevels[] = {1.0f, 2.0f, 3.0f};
    static constexpr ::dota::SpecialData kMadstoneSecondaryData = \
             {0x5AE4C073u, 0x00000000u, { kMadstoneSecondaryLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData turbo_madstone_primary: 3.0f/4.0f/6.0f
    static constexpr float kTurboMadstonePrimaryLevels[] = {3.0f, 4.0f, 6.0f};
    static constexpr ::dota::SpecialData kTurboMadstonePrimaryData = \
             {0x3E31B1EAu, 0x00000000u, { kTurboMadstonePrimaryLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData turbo_madstone_secondary: 2.0f/3.0f/4.0f
    static constexpr float kTurboMadstoneSecondaryLevels[] = {2.0f, 3.0f, 4.0f};
    static constexpr ::dota::SpecialData kTurboMadstoneSecondaryData = \
             {0xC12A0BF6u, 0x00000000u, { kTurboMadstoneSecondaryLevels, 3 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData die_time: 20.0f
    static constexpr float kDieTimeLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDieTimeData = \
             {0x9307CFEBu, 0x00000000u, { kDieTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// MaskOfDeath — `item_mask_of_death`.
    /// Target: CPassiveItem
class MaskOfDeath : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MaskOfDeath;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// MaskOfDispair — `item_mask_of_dispair`.
    /// Target: CPassiveItem
class MaskOfDispair : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MaskOfDispair;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// MinibossMinionSummoner — `item_miniboss_minion_summoner`.
    /// Target: CTargetedUnitItem
class MinibossMinionSummoner : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::MinibossMinionSummoner;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CTargetedUnitItem;
    using Base::Base;
    float EquipTime() const noexcept { return ReadField<float>(schema::FieldId::m_fEquipTime); } // m_fEquipTime
    float ActivatedTime() const noexcept { return ReadField<float>(schema::FieldId::m_flActivatedTime); } // m_flActivatedTime
    Handle Field_HOwner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOwner); } // m_hOwner
    bool ItemActivated() const noexcept { return ReadField<bool>(schema::FieldId::m_bItemActivated); } // m_bItemActivated
    /// disappear_time: 120.0
    Special<float> DisappearTime() const noexcept { return Special<float>{h_, &kDisappearTimeData}; }
    /// protector_duration: 240.0
    Special<dota::Duration> ProtectorDuration() const noexcept { return Special<dota::Duration>{h_, &kProtectorDurationData}; }
    /// aura_radius: 900.0
    Special<dota::Distance> AuraRadius() const noexcept { return Special<dota::Distance>{h_, &kAuraRadiusData}; }
    /// max_barrier_pct_max_health: 40.0
    Special<float> MaxBarrierPctMaxHealth() const noexcept { return Special<float>{h_, &kMaxBarrierPctMaxHealthData}; }
    /// owner_max_barrier_pct_max_health: 25.0
    Special<float> OwnerMaxBarrierPctMaxHealth() const noexcept { return Special<float>{h_, &kOwnerMaxBarrierPctMaxHealthData}; }
    /// regeneration_to_max_seconds: 2.0
    Special<float> RegenerationToMaxSeconds() const noexcept { return Special<float>{h_, &kRegenerationToMaxSecondsData}; }
    /// decay_to_zero_seconds: 1.0
    Special<float> DecayToZeroSeconds() const noexcept { return Special<float>{h_, &kDecayToZeroSecondsData}; }
    /// damage_cooldown: 1.5
    Special<dota::Duration> DamageCooldown() const noexcept { return Special<dota::Duration>{h_, &kDamageCooldownData}; }
    /// damage_reflection_pct: 40.0
    Special<dota::Percent> DamageReflectionPct() const noexcept { return Special<dota::Percent>{h_, &kDamageReflectionPctData}; }
    /// duration: 20.0
    Special<dota::Duration> Duration() const noexcept { return Special<dota::Duration>{h_, &kDurationData}; }
    // kData disappear_time: 120.0f
    static constexpr float kDisappearTimeLevels[] = {120.0f};
    static constexpr ::dota::SpecialData kDisappearTimeData = \
             {0x8CD327CEu, 0x00000000u, { kDisappearTimeLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData protector_duration: 240.0f
    static constexpr float kProtectorDurationLevels[] = {240.0f};
    static constexpr ::dota::SpecialData kProtectorDurationData = \
             {0x17E65F16u, 0x00000000u, { kProtectorDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData aura_radius: 900.0f
    static constexpr float kAuraRadiusLevels[] = {900.0f};
    static constexpr ::dota::SpecialData kAuraRadiusData = \
             {0x0E005581u, 0x00000000u, { kAuraRadiusLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData max_barrier_pct_max_health: 40.0f
    static constexpr float kMaxBarrierPctMaxHealthLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kMaxBarrierPctMaxHealthData = \
             {0x55ABE7EBu, 0x00000000u, { kMaxBarrierPctMaxHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData owner_max_barrier_pct_max_health: 25.0f
    static constexpr float kOwnerMaxBarrierPctMaxHealthLevels[] = {25.0f};
    static constexpr ::dota::SpecialData kOwnerMaxBarrierPctMaxHealthData = \
             {0x1B2A00AFu, 0x00000000u, { kOwnerMaxBarrierPctMaxHealthLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData regeneration_to_max_seconds: 2.0f
    static constexpr float kRegenerationToMaxSecondsLevels[] = {2.0f};
    static constexpr ::dota::SpecialData kRegenerationToMaxSecondsData = \
             {0x2C778079u, 0x00000000u, { kRegenerationToMaxSecondsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData decay_to_zero_seconds: 1.0f
    static constexpr float kDecayToZeroSecondsLevels[] = {1.0f};
    static constexpr ::dota::SpecialData kDecayToZeroSecondsData = \
             {0x02546208u, 0x00000000u, { kDecayToZeroSecondsLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_cooldown: 1.5f
    static constexpr float kDamageCooldownLevels[] = {1.5f};
    static constexpr ::dota::SpecialData kDamageCooldownData = \
             {0x1D3CD9E0u, 0x00000000u, { kDamageCooldownLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData damage_reflection_pct: 40.0f
    static constexpr float kDamageReflectionPctLevels[] = {40.0f};
    static constexpr ::dota::SpecialData kDamageReflectionPctData = \
             {0x4F8F7D14u, 0x00000000u, { kDamageReflectionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData duration: 20.0f
    static constexpr float kDurationLevels[] = {20.0f};
    static constexpr ::dota::SpecialData kDurationData = \
             {0x2FA0FD0Du, 0x00000000u, { kDurationLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// Naginata — `item_naginata`.
    /// Target: CPassiveItem
class Naginata : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Naginata;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// NecronomiconLevel2 — `item_necronomicon_level2`.
    /// Target: CPassiveItem
class NecronomiconLevel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NecronomiconLevel2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// NecronomiconLevel3 — `item_necronomicon_level3`.
    /// Target: CPassiveItem
class NecronomiconLevel3 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NecronomiconLevel3;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// NetherRaiment — `item_nether_raiment`.
    /// Target: CPassiveItem
class NetherRaiment : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NetherRaiment;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// NianFlagTrap — `item_nian_flag_trap`.
    /// Target: CPassiveItem
class NianFlagTrap : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NianFlagTrap;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// NothlSigil — `item_nothl_sigil`.
    /// Target: CPassiveItem
class NothlSigil : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NothlSigil;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    /// mana_cost_reduction_pct: 30.0
    Special<dota::Percent> ManaCostReductionPct() const noexcept { return Special<dota::Percent>{h_, &kManaCostReductionPctData}; }
    /// health_cost_pct: 150.0
    Special<dota::Percent> HealthCostPct() const noexcept { return Special<dota::Percent>{h_, &kHealthCostPctData}; }
    // kData mana_cost_reduction_pct: 30.0f
    static constexpr float kManaCostReductionPctLevels[] = {30.0f};
    static constexpr ::dota::SpecialData kManaCostReductionPctData = \
             {0x53FDF3DCu, 0x00000000u, { kManaCostReductionPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
    // kData health_cost_pct: 150.0f
    static constexpr float kHealthCostPctLevels[] = {150.0f};
    static constexpr ::dota::SpecialData kHealthCostPctData = \
             {0x7BE208DDu, 0x00000000u, { kHealthCostPctLevels, 1 }, {nullptr, 0}, {nullptr, 0}, {nullptr, 0}} ;
};

    /// OrbOfPestilence — `item_orb_of_pestilence`.
    /// Target: CPassiveItem
class OrbOfPestilence : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfPestilence;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// OrbOfRevelations — `item_orb_of_revelations`.
    /// Target: CPassiveItem
class OrbOfRevelations : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfRevelations;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
};

    /// OrchidMalevolence — `item_orchid_malevolence`.
    /// Target: CPassiveItem
class OrchidMalevolence : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrchidMalevolence;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Perseverance — `item_perseverance`.
    /// Target: CPassiveItem
class Perseverance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Perseverance;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// Physical — `item_physical`.
    /// Target: CPassiveItem
class Physical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Physical;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
    Handle Item() const noexcept { return ReadField<Handle>(schema::FieldId::m_hItem); } // m_hItem
    bool IsLowPriorityHoverItem() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsLowPriorityHoverItem); } // m_bIsLowPriorityHoverItem
    Handle OldItem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOldItem); } // m_hOldItem
    bool ShowingTooltip() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowingTooltip); } // m_bShowingTooltip
    bool ShowingSimpleTooltip() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowingSimpleTooltip); } // m_bShowingSimpleTooltip
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t Flags() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFlags); } // m_nFlags
    int32_t RevealedInFoWForTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRevealedInFoWForTeam); } // m_nRevealedInFoWForTeam
    float CreationTime() const noexcept { return ReadField<float>(schema::FieldId::m_fCreationTime); } // m_fCreationTime
};

    /// PigletPole — `item_piglet_pole`.
    /// Target: CPassiveItem
class PigletPole : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PigletPole;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// PlaneswalkersCloak — `item_planeswalkers_cloak`.
    /// Target: CPassiveItem
class PlaneswalkersCloak : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PlaneswalkersCloak;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeAbyssalBlade — `item_recipe_abyssal_blade`.
    /// Target: CPassiveItem
class RecipeAbyssalBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAbyssalBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeAeonDisk — `item_recipe_aeon_disk`.
    /// Target: CPassiveItem
class RecipeAeonDisk : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAeonDisk;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeAncientJanggo — `item_recipe_ancient_janggo`.
    /// Target: CPassiveItem
class RecipeAncientJanggo : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAncientJanggo;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeAngelsDemise — `item_recipe_angels_demise`.
    /// Target: CPassiveItem
class RecipeAngelsDemise : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAngelsDemise;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeArcaneBoots — `item_recipe_arcane_boots`.
    /// Target: CPassiveItem
class RecipeArcaneBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArcaneBoots;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeArcaneRing — `item_recipe_arcane_ring`.
    /// Target: CPassiveItem
class RecipeArcaneRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArcaneRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeArmlet — `item_recipe_armlet`.
    /// Target: CPassiveItem
class RecipeArmlet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArmlet;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeAssaultCuirass — `item_recipe_assault_cuirass`.
    /// Target: CPassiveItem
class RecipeAssaultCuirass : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAssaultCuirass;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBlackKingBar — `item_recipe_black_king_bar`.
    /// Target: CPassiveItem
class RecipeBlackKingBar : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBlackKingBar;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBladeMail — `item_recipe_blade_mail`.
    /// Target: CPassiveItem
class RecipeBladeMail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBladeMail;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBloodGrenade — `item_recipe_blood_grenade`.
    /// Target: CPassiveItem
class RecipeBloodGrenade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodGrenade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBloodslinger — `item_recipe_bloodslinger`.
    /// Target: CPassiveItem
class RecipeBloodslinger : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodslinger;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBloodstone — `item_recipe_bloodstone`.
    /// Target: CPassiveItem
class RecipeBloodstone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodstone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBloodthorn — `item_recipe_bloodthorn`.
    /// Target: CPassiveItem
class RecipeBloodthorn : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodthorn;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBookOfShadows — `item_recipe_book_of_shadows`.
    /// Target: CPassiveItem
class RecipeBookOfShadows : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBookOfShadows;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBootsOfBearing — `item_recipe_boots_of_bearing`.
    /// Target: CPassiveItem
class RecipeBootsOfBearing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBootsOfBearing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBootsOfTravel — `item_recipe_boots_of_travel`.
    /// Target: CPassiveItem
class RecipeBootsOfTravel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBootsOfTravel;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBracer — `item_recipe_bracer`.
    /// Target: CPassiveItem
class RecipeBracer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBracer;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBuckler — `item_recipe_buckler`.
    /// Target: CPassiveItem
class RecipeBuckler : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBuckler;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeBullwhip — `item_recipe_bullwhip`.
    /// Target: CPassiveItem
class RecipeBullwhip : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBullwhip;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeButterfly — `item_recipe_butterfly`.
    /// Target: CPassiveItem
class RecipeButterfly : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeButterfly;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCaduceus — `item_recipe_caduceus`.
    /// Target: CPassiveItem
class RecipeCaduceus : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCaduceus;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCasterRapier — `item_recipe_caster_rapier`.
    /// Target: CPassiveItem
class RecipeCasterRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCasterRapier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCeremonialRobe — `item_recipe_ceremonial_robe`.
    /// Target: CPassiveItem
class RecipeCeremonialRobe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCeremonialRobe;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeChippedVest — `item_recipe_chipped_vest`.
    /// Target: CPassiveItem
class RecipeChippedVest : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeChippedVest;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCloakOfFlames — `item_recipe_cloak_of_flames`.
    /// Target: CPassiveItem
class RecipeCloakOfFlames : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCloakOfFlames;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeConsecratedWraps — `item_recipe_consecrated_wraps`.
    /// Target: CPassiveItem
class RecipeConsecratedWraps : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeConsecratedWraps;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCornucopia — `item_recipe_cornucopia`.
    /// Target: CPassiveItem
class RecipeCornucopia : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCornucopia;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCraniumBasher — `item_recipe_cranium_basher`.
    /// Target: CPassiveItem
class RecipeCraniumBasher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCraniumBasher;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCrellasCrozier — `item_recipe_crellas_crozier`.
    /// Target: CPassiveItem
class RecipeCrellasCrozier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCrellasCrozier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeCyclone — `item_recipe_cyclone`.
    /// Target: CPassiveItem
class RecipeCyclone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCyclone;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon — `item_recipe_dagon`.
    /// Target: CPassiveItem
class RecipeDagon : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon2 — `item_recipe_dagon2`.
    /// Target: CPassiveItem
class RecipeDagon2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon2;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon3 — `item_recipe_dagon3`.
    /// Target: CPassiveItem
class RecipeDagon3 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon3;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon4 — `item_recipe_dagon4`.
    /// Target: CPassiveItem
class RecipeDagon4 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon4;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDagon5 — `item_recipe_dagon5`.
    /// Target: CPassiveItem
class RecipeDagon5 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon5;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDesolator — `item_recipe_desolator`.
    /// Target: CPassiveItem
class RecipeDesolator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDesolator;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDevastator — `item_recipe_devastator`.
    /// Target: CPassiveItem
class RecipeDevastator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDevastator;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDiffusalBlade — `item_recipe_diffusal_blade`.
    /// Target: CPassiveItem
class RecipeDiffusalBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDiffusalBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDisperser — `item_recipe_disperser`.
    /// Target: CPassiveItem
class RecipeDisperser : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDisperser;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeDivineRapier — `item_recipe_divine_rapier`.
    /// Target: CPassiveItem
class RecipeDivineRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDivineRapier;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeElvenTunic — `item_recipe_elven_tunic`.
    /// Target: CPassiveItem
class RecipeElvenTunic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeElvenTunic;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEssenceDistiller — `item_recipe_essence_distiller`.
    /// Target: CPassiveItem
class RecipeEssenceDistiller : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEssenceDistiller;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEternalShroud — `item_recipe_eternal_shroud`.
    /// Target: CPassiveItem
class RecipeEternalShroud : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEternalShroud;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeEtherealBlade — `item_recipe_ethereal_blade`.
    /// Target: CPassiveItem
class RecipeEtherealBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEtherealBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeFalconBlade — `item_recipe_falcon_blade`.
    /// Target: CPassiveItem
class RecipeFalconBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeFalconBlade;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeFluffyHat — `item_recipe_fluffy_hat`.
    /// Target: CPassiveItem
class RecipeFluffyHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeFluffyHat;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGiantsRing — `item_recipe_giants_ring`.
    /// Target: CPassiveItem
class RecipeGiantsRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGiantsRing;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGreaterCritical — `item_recipe_greater_critical`.
    /// Target: CPassiveItem
class RecipeGreaterCritical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGreaterCritical;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeGungir — `item_recipe_gungir`.
    /// Target: CPassiveItem
class RecipeGungir : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGungir;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHandOfMidas — `item_recipe_hand_of_midas`.
    /// Target: CPassiveItem
class RecipeHandOfMidas : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHandOfMidas;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHeaddress — `item_recipe_headdress`.
    /// Target: CPassiveItem
class RecipeHeaddress : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHeaddress;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHeart — `item_recipe_heart`.
    /// Target: CPassiveItem
class RecipeHeart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHeart;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};

    /// RecipeHeavensHalberd — `item_recipe_heavens_halberd`.
    /// Target: CPassiveItem
class RecipeHeavensHalberd : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHeavensHalberd;
    static constexpr AbilityTraits kTraits{};
    static constexpr DisableSet kDisables{};
    static constexpr fn::Span<const BuffId> kApplies{};
    using Base = CPassiveItem;
    using Base::Base;
};


} // namespace dota::items
