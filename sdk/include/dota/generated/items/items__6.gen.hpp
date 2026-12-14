#pragma once

// Сгенерировано: just gen (IR e085a2ee66f97c49, Dota build 11300839). Не править.
// shard of the items.gen.hpp umbrella

#include "dota/core_entities.hpp"
#include "dota/async.hpp"

namespace dota::items {

class DagonUpgraded4 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded4;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DagonUpgraded4) == sizeof(CPassiveItem) && __is_trivially_copyable(DagonUpgraded4), "DagonUpgraded4 must stay a CPassiveItem-sized trivially copyable wrapper");

class DagonUpgraded5 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DagonUpgraded5;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DagonUpgraded5) == sizeof(CPassiveItem) && __is_trivially_copyable(DagonUpgraded5), "DagonUpgraded5 must stay a CPassiveItem-sized trivially copyable wrapper");

class DataDriven : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DataDriven;
    using CPassiveItem::CPassiveItem;
    bool ProcsMagicStick() const noexcept { return ReadField<bool>(schema::FieldId::m_bProcsMagicStick); } // m_bProcsMagicStick
    bool IsSharedWithTeammates() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsSharedWithTeammates); } // m_bIsSharedWithTeammates
    bool CastFilterRejectCaster() const noexcept { return ReadField<bool>(schema::FieldId::m_bCastFilterRejectCaster); } // m_bCastFilterRejectCaster
    float AnimationPlaybackRate() const noexcept { return ReadField<float>(schema::FieldId::m_fAnimationPlaybackRate); } // m_fAnimationPlaybackRate
    float AOERadius() const noexcept { return ReadField<float>(schema::FieldId::m_fAOERadius); } // m_fAOERadius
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
static_assert(sizeof(DataDriven) == sizeof(CPassiveItem) && __is_trivially_copyable(DataDriven), "DataDriven must stay a CPassiveItem-sized trivially copyable wrapper");

class DeathGoldDropped : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DeathGoldDropped;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DeathGoldDropped) == sizeof(CPassiveItem) && __is_trivially_copyable(DeathGoldDropped), "DeathGoldDropped must stay a CPassiveItem-sized trivially copyable wrapper");

class DiffusalBladeLevel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DiffusalBladeLevel2;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DiffusalBladeLevel2) == sizeof(CPassiveItem) && __is_trivially_copyable(DiffusalBladeLevel2), "DiffusalBladeLevel2 must stay a CPassiveItem-sized trivially copyable wrapper");

class DivineRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DivineRapier;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DivineRapier) == sizeof(CPassiveItem) && __is_trivially_copyable(DivineRapier), "DivineRapier must stay a CPassiveItem-sized trivially copyable wrapper");

class DustofAppearance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DustofAppearance;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DustofAppearance) == sizeof(CPassiveItem) && __is_trivially_copyable(DustofAppearance), "DustofAppearance must stay a CPassiveItem-sized trivially copyable wrapper");

class DynamiteJacket : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::DynamiteJacket;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(DynamiteJacket) == sizeof(CPassiveItem) && __is_trivially_copyable(DynamiteJacket), "DynamiteJacket must stay a CPassiveItem-sized trivially copyable wrapper");

class EagleEye : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EagleEye;
    using CPassiveItem::CPassiveItem;
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTempViewer); } // m_iTempViewer
    int32_t Team() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTeam); } // m_iTeam
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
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
static_assert(sizeof(EagleEye) == sizeof(CPassiveItem) && __is_trivially_copyable(EagleEye), "EagleEye must stay a CPassiveItem-sized trivially copyable wrapper");

class Eaglehorn : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Eaglehorn;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(Eaglehorn) == sizeof(CPassiveItem) && __is_trivially_copyable(Eaglehorn), "Eaglehorn must stay a CPassiveItem-sized trivially copyable wrapper");

class EldwurmsEdda : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EldwurmsEdda;
    using CPassiveItem::CPassiveItem;
    float IntellectPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntellectPct, lvl); }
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
static_assert(sizeof(EldwurmsEdda) == sizeof(CPassiveItem) && __is_trivially_copyable(EldwurmsEdda), "EldwurmsEdda must stay a CPassiveItem-sized trivially copyable wrapper");

class EmptyBottle : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EmptyBottle;
    using CPassiveItem::CPassiveItem;
    int32_t StoredRuneType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStoredRuneType); } // m_iStoredRuneType
    float StoredRuneTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneTime); } // m_fStoredRuneTime
    float StoredRuneSpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStoredRuneSpawnTime); } // m_fStoredRuneSpawnTime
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
static_assert(sizeof(EmptyBottle) == sizeof(CPassiveItem) && __is_trivially_copyable(EmptyBottle), "EmptyBottle must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementDominant : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementDominant;
    using CPassiveItem::CPassiveItem;
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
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
static_assert(sizeof(EnhancementDominant) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementDominant), "EnhancementDominant must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementFierce : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementFierce;
    using CPassiveItem::CPassiveItem;
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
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
static_assert(sizeof(EnhancementFierce) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementFierce), "EnhancementFierce must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementHulking : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementHulking;
    using CPassiveItem::CPassiveItem;
    float MaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    float MaxHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthRegen, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementHulking) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementHulking), "EnhancementHulking must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementManic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementManic;
    using CPassiveItem::CPassiveItem;
    float BatReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BatReduce, lvl); }
    float CastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSpeed, lvl); }
    float VisionReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionReduce, lvl); }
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
static_assert(sizeof(EnhancementManic) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementManic), "EnhancementManic must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementNimble : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementNimble;
    using CPassiveItem::CPassiveItem;
    float MovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedPct, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float HpRegenReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenReduce, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenReduce, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementNimble) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementNimble), "EnhancementNimble must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementRestorative : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementRestorative;
    using CPassiveItem::CPassiveItem;
    Mana BonusMana(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::BonusMana, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    float HealAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementRestorative) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementRestorative), "EnhancementRestorative must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementThick : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementThick;
    using CPassiveItem::CPassiveItem;
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementThick) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementThick), "EnhancementThick must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementTimelss : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTimelss;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(EnhancementTimelss) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementTimelss), "EnhancementTimelss must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementTough : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementTough;
    using CPassiveItem::CPassiveItem;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float KnockbackResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackResist, lvl); }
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
static_assert(sizeof(EnhancementTough) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementTough), "EnhancementTough must stay a CPassiveItem-sized trivially copyable wrapper");

class EnhancementVital : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::EnhancementVital;
    using CPassiveItem::CPassiveItem;
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnhancementVital) == sizeof(CPassiveItem) && __is_trivially_copyable(EnhancementVital), "EnhancementVital must stay a CPassiveItem-sized trivially copyable wrapper");

class ForagersKit : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::ForagersKit;
    using CPassiveItem::CPassiveItem;
    float GoldAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldAmount, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance TreeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeRadius, lvl); }
    Duration TreeCreationInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeCreationInterval, lvl); }
    float MaxTrees(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTrees, lvl); }
    Distance OldDestroyRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OldDestroyRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(ForagersKit) == sizeof(CPassiveItem) && __is_trivially_copyable(ForagersKit), "ForagersKit must stay a CPassiveItem-sized trivially copyable wrapper");

class GemOfTrueSight : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GemOfTrueSight;
    using CPassiveItem::CPassiveItem;
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTempViewer); } // m_iTempViewer
    int32_t Team() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTeam); } // m_iTeam
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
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
static_assert(sizeof(GemOfTrueSight) == sizeof(CPassiveItem) && __is_trivially_copyable(GemOfTrueSight), "GemOfTrueSight must stay a CPassiveItem-sized trivially copyable wrapper");

class GhostScepter : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GhostScepter;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(GhostScepter) == sizeof(CPassiveItem) && __is_trivially_copyable(GhostScepter), "GhostScepter must stay a CPassiveItem-sized trivially copyable wrapper");

class GlovesOfHaste : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GlovesOfHaste;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(GlovesOfHaste) == sizeof(CPassiveItem) && __is_trivially_copyable(GlovesOfHaste), "GlovesOfHaste must stay a CPassiveItem-sized trivially copyable wrapper");

class GreaterClarity : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GreaterClarity;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(GreaterClarity) == sizeof(CPassiveItem) && __is_trivially_copyable(GreaterClarity), "GreaterClarity must stay a CPassiveItem-sized trivially copyable wrapper");

class GreaterCritical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::GreaterCritical;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(GreaterCritical) == sizeof(CPassiveItem) && __is_trivially_copyable(GreaterCritical), "GreaterCritical must stay a CPassiveItem-sized trivially copyable wrapper");

class HornOfBattle : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::HornOfBattle;
    using CTargetedUnitItem::CTargetedUnitItem;
    float MegaWaves(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWaves, lvl); }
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
static_assert(sizeof(HornOfBattle) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(HornOfBattle), "HornOfBattle must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class HornOfBattleGreater : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::HornOfBattleGreater;
    using CNoTargetItem::CNoTargetItem;
    float MegaWaves(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWaves, lvl); }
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
static_assert(sizeof(HornOfBattleGreater) == sizeof(CNoTargetItem) && __is_trivially_copyable(HornOfBattleGreater), "HornOfBattleGreater must stay a CNoTargetItem-sized trivially copyable wrapper");

class InvisibilityEdge : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::InvisibilityEdge;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(InvisibilityEdge) == sizeof(CPassiveItem) && __is_trivially_copyable(InvisibilityEdge), "InvisibilityEdge must stay a CPassiveItem-sized trivially copyable wrapper");

class IronwoodBranch : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::IronwoodBranch;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(IronwoodBranch) == sizeof(CPassiveItem) && __is_trivially_copyable(IronwoodBranch), "IronwoodBranch must stay a CPassiveItem-sized trivially copyable wrapper");

class JumpBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::JumpBoots;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(JumpBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(JumpBoots), "JumpBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class LesserCritical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::LesserCritical;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(LesserCritical) == sizeof(CPassiveItem) && __is_trivially_copyable(LesserCritical), "LesserCritical must stay a CPassiveItem-sized trivially copyable wrapper");

class Lua : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Lua;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(Lua) == sizeof(CPassiveItem) && __is_trivially_copyable(Lua), "Lua must stay a CPassiveItem-sized trivially copyable wrapper");

class MadstoneBundle : public CNoTargetItem {
public:
    static constexpr ItemId kId = ItemId::MadstoneBundle;
    using CNoTargetItem::CNoTargetItem;
    float MadstonePrimary(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MadstonePrimary, lvl); }
    float MadstoneSecondary(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MadstoneSecondary, lvl); }
    float TurboMadstonePrimary(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurboMadstonePrimary, lvl); }
    float TurboMadstoneSecondary(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurboMadstoneSecondary, lvl); }
    float DieTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DieTime, lvl); }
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
static_assert(sizeof(MadstoneBundle) == sizeof(CNoTargetItem) && __is_trivially_copyable(MadstoneBundle), "MadstoneBundle must stay a CNoTargetItem-sized trivially copyable wrapper");

class MaskOfDeath : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MaskOfDeath;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(MaskOfDeath) == sizeof(CPassiveItem) && __is_trivially_copyable(MaskOfDeath), "MaskOfDeath must stay a CPassiveItem-sized trivially copyable wrapper");

class MaskOfDispair : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::MaskOfDispair;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(MaskOfDispair) == sizeof(CPassiveItem) && __is_trivially_copyable(MaskOfDispair), "MaskOfDispair must stay a CPassiveItem-sized trivially copyable wrapper");

class MinibossMinionSummoner : public CTargetedUnitItem {
public:
    static constexpr ItemId kId = ItemId::MinibossMinionSummoner;
    using CTargetedUnitItem::CTargetedUnitItem;
    float EquipTime() const noexcept { return ReadField<float>(schema::FieldId::m_fEquipTime); } // m_fEquipTime
    float ActivatedTime() const noexcept { return ReadField<float>(schema::FieldId::m_flActivatedTime); } // m_flActivatedTime
    Handle Field_HOwner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOwner); } // m_hOwner
    bool ItemActivated() const noexcept { return ReadField<bool>(schema::FieldId::m_bItemActivated); } // m_bItemActivated
    float DisappearTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DisappearTime, lvl); }
    Duration ProtectorDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ProtectorDuration, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float MaxBarrierPctMaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBarrierPctMaxHealth, lvl); }
    float OwnerMaxBarrierPctMaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OwnerMaxBarrierPctMaxHealth, lvl); }
    float RegenerationToMaxSeconds(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenerationToMaxSeconds, lvl); }
    float DecayToZeroSeconds(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DecayToZeroSeconds, lvl); }
    Duration DamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageCooldown, lvl); }
    float DamageReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBarrierPctMaxHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MinibossMinionSummoner) == sizeof(CTargetedUnitItem) && __is_trivially_copyable(MinibossMinionSummoner), "MinibossMinionSummoner must stay a CTargetedUnitItem-sized trivially copyable wrapper");

class Naginata : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Naginata;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(Naginata) == sizeof(CPassiveItem) && __is_trivially_copyable(Naginata), "Naginata must stay a CPassiveItem-sized trivially copyable wrapper");

class NecronomiconLevel2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NecronomiconLevel2;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(NecronomiconLevel2) == sizeof(CPassiveItem) && __is_trivially_copyable(NecronomiconLevel2), "NecronomiconLevel2 must stay a CPassiveItem-sized trivially copyable wrapper");

class NecronomiconLevel3 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NecronomiconLevel3;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(NecronomiconLevel3) == sizeof(CPassiveItem) && __is_trivially_copyable(NecronomiconLevel3), "NecronomiconLevel3 must stay a CPassiveItem-sized trivially copyable wrapper");

class NetherRaiment : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NetherRaiment;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(NetherRaiment) == sizeof(CPassiveItem) && __is_trivially_copyable(NetherRaiment), "NetherRaiment must stay a CPassiveItem-sized trivially copyable wrapper");

class NianFlagTrap : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NianFlagTrap;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(NianFlagTrap) == sizeof(CPassiveItem) && __is_trivially_copyable(NianFlagTrap), "NianFlagTrap must stay a CPassiveItem-sized trivially copyable wrapper");

class NothlSigil : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::NothlSigil;
    using CPassiveItem::CPassiveItem;
    float ManaCostReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostReductionPct, lvl); }
    float HealthCostPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCostPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCostPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NothlSigil) == sizeof(CPassiveItem) && __is_trivially_copyable(NothlSigil), "NothlSigil must stay a CPassiveItem-sized trivially copyable wrapper");

class OrbOfPestilence : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfPestilence;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(OrbOfPestilence) == sizeof(CPassiveItem) && __is_trivially_copyable(OrbOfPestilence), "OrbOfPestilence must stay a CPassiveItem-sized trivially copyable wrapper");

class OrbOfRevelations : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrbOfRevelations;
    using CPassiveItem::CPassiveItem;
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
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
static_assert(sizeof(OrbOfRevelations) == sizeof(CPassiveItem) && __is_trivially_copyable(OrbOfRevelations), "OrbOfRevelations must stay a CPassiveItem-sized trivially copyable wrapper");

class OrchidMalevolence : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::OrchidMalevolence;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(OrchidMalevolence) == sizeof(CPassiveItem) && __is_trivially_copyable(OrchidMalevolence), "OrchidMalevolence must stay a CPassiveItem-sized trivially copyable wrapper");

class Perseverance : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Perseverance;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(Perseverance) == sizeof(CPassiveItem) && __is_trivially_copyable(Perseverance), "Perseverance must stay a CPassiveItem-sized trivially copyable wrapper");

class Physical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::Physical;
    using CPassiveItem::CPassiveItem;
    Handle Item() const noexcept { return ReadField<Handle>(schema::FieldId::m_hItem); } // m_hItem
    bool IsLowPriorityHoverItem() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsLowPriorityHoverItem); } // m_bIsLowPriorityHoverItem
    Handle OldItem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOldItem); } // m_hOldItem
    bool ShowingTooltip() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowingTooltip); } // m_bShowingTooltip
    bool ShowingSimpleTooltip() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowingSimpleTooltip); } // m_bShowingSimpleTooltip
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t Flags() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFlags); } // m_nFlags
    int32_t RevealedInFoWForTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRevealedInFoWForTeam); } // m_nRevealedInFoWForTeam
    float CreationTime() const noexcept { return ReadField<float>(schema::FieldId::m_fCreationTime); } // m_fCreationTime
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
static_assert(sizeof(Physical) == sizeof(CPassiveItem) && __is_trivially_copyable(Physical), "Physical must stay a CPassiveItem-sized trivially copyable wrapper");

class PigletPole : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PigletPole;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(PigletPole) == sizeof(CPassiveItem) && __is_trivially_copyable(PigletPole), "PigletPole must stay a CPassiveItem-sized trivially copyable wrapper");

class PlaneswalkersCloak : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::PlaneswalkersCloak;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(PlaneswalkersCloak) == sizeof(CPassiveItem) && __is_trivially_copyable(PlaneswalkersCloak), "PlaneswalkersCloak must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeAbyssalBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAbyssalBlade;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeAbyssalBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeAbyssalBlade), "RecipeAbyssalBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeAeonDisk : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAeonDisk;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeAeonDisk) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeAeonDisk), "RecipeAeonDisk must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeAncientJanggo : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAncientJanggo;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeAncientJanggo) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeAncientJanggo), "RecipeAncientJanggo must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeAngelsDemise : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAngelsDemise;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeAngelsDemise) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeAngelsDemise), "RecipeAngelsDemise must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeArcaneBoots : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArcaneBoots;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeArcaneBoots) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeArcaneBoots), "RecipeArcaneBoots must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeArcaneRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArcaneRing;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeArcaneRing) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeArcaneRing), "RecipeArcaneRing must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeArmlet : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeArmlet;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeArmlet) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeArmlet), "RecipeArmlet must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeAssaultCuirass : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeAssaultCuirass;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeAssaultCuirass) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeAssaultCuirass), "RecipeAssaultCuirass must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBlackKingBar : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBlackKingBar;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBlackKingBar) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBlackKingBar), "RecipeBlackKingBar must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBladeMail : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBladeMail;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBladeMail) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBladeMail), "RecipeBladeMail must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBloodGrenade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodGrenade;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBloodGrenade) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBloodGrenade), "RecipeBloodGrenade must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBloodslinger : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodslinger;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBloodslinger) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBloodslinger), "RecipeBloodslinger must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBloodstone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodstone;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBloodstone) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBloodstone), "RecipeBloodstone must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBloodthorn : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBloodthorn;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBloodthorn) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBloodthorn), "RecipeBloodthorn must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBookOfShadows : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBookOfShadows;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBookOfShadows) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBookOfShadows), "RecipeBookOfShadows must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBootsOfBearing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBootsOfBearing;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBootsOfBearing) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBootsOfBearing), "RecipeBootsOfBearing must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBootsOfTravel : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBootsOfTravel;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBootsOfTravel) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBootsOfTravel), "RecipeBootsOfTravel must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBracer : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBracer;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBracer) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBracer), "RecipeBracer must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBuckler : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBuckler;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBuckler) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBuckler), "RecipeBuckler must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeBullwhip : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeBullwhip;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeBullwhip) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeBullwhip), "RecipeBullwhip must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeButterfly : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeButterfly;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeButterfly) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeButterfly), "RecipeButterfly must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCaduceus : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCaduceus;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCaduceus) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCaduceus), "RecipeCaduceus must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCasterRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCasterRapier;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCasterRapier) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCasterRapier), "RecipeCasterRapier must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCeremonialRobe : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCeremonialRobe;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCeremonialRobe) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCeremonialRobe), "RecipeCeremonialRobe must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeChippedVest : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeChippedVest;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeChippedVest) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeChippedVest), "RecipeChippedVest must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCloakOfFlames : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCloakOfFlames;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCloakOfFlames) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCloakOfFlames), "RecipeCloakOfFlames must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeConsecratedWraps : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeConsecratedWraps;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeConsecratedWraps) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeConsecratedWraps), "RecipeConsecratedWraps must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCornucopia : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCornucopia;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCornucopia) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCornucopia), "RecipeCornucopia must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCraniumBasher : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCraniumBasher;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCraniumBasher) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCraniumBasher), "RecipeCraniumBasher must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCrellasCrozier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCrellasCrozier;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCrellasCrozier) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCrellasCrozier), "RecipeCrellasCrozier must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeCyclone : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeCyclone;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeCyclone) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeCyclone), "RecipeCyclone must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDagon : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDagon) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDagon), "RecipeDagon must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDagon2 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon2;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDagon2) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDagon2), "RecipeDagon2 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDagon3 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon3;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDagon3) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDagon3), "RecipeDagon3 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDagon4 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon4;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDagon4) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDagon4), "RecipeDagon4 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDagon5 : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDagon5;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDagon5) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDagon5), "RecipeDagon5 must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDesolator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDesolator;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDesolator) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDesolator), "RecipeDesolator must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDevastator : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDevastator;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDevastator) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDevastator), "RecipeDevastator must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDiffusalBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDiffusalBlade;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDiffusalBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDiffusalBlade), "RecipeDiffusalBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDisperser : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDisperser;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDisperser) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDisperser), "RecipeDisperser must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeDivineRapier : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeDivineRapier;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeDivineRapier) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeDivineRapier), "RecipeDivineRapier must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeElvenTunic : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeElvenTunic;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeElvenTunic) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeElvenTunic), "RecipeElvenTunic must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEssenceDistiller : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEssenceDistiller;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeEssenceDistiller) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEssenceDistiller), "RecipeEssenceDistiller must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEternalShroud : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEternalShroud;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeEternalShroud) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEternalShroud), "RecipeEternalShroud must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeEtherealBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeEtherealBlade;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeEtherealBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeEtherealBlade), "RecipeEtherealBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeFalconBlade : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeFalconBlade;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeFalconBlade) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeFalconBlade), "RecipeFalconBlade must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeFluffyHat : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeFluffyHat;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeFluffyHat) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeFluffyHat), "RecipeFluffyHat must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGiantsRing : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGiantsRing;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeGiantsRing) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGiantsRing), "RecipeGiantsRing must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGreaterCritical : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGreaterCritical;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeGreaterCritical) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGreaterCritical), "RecipeGreaterCritical must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeGungir : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeGungir;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeGungir) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeGungir), "RecipeGungir must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHandOfMidas : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHandOfMidas;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeHandOfMidas) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHandOfMidas), "RecipeHandOfMidas must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHeaddress : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHeaddress;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeHeaddress) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHeaddress), "RecipeHeaddress must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHeart : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHeart;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeHeart) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHeart), "RecipeHeart must stay a CPassiveItem-sized trivially copyable wrapper");

class RecipeHeavensHalberd : public CPassiveItem {
public:
    static constexpr ItemId kId = ItemId::RecipeHeavensHalberd;
    using CPassiveItem::CPassiveItem;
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
static_assert(sizeof(RecipeHeavensHalberd) == sizeof(CPassiveItem) && __is_trivially_copyable(RecipeHeavensHalberd), "RecipeHeavensHalberd must stay a CPassiveItem-sized trivially copyable wrapper");


} // namespace dota::items
