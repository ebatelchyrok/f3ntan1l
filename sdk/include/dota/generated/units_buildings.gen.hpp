#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — typed world units, wards, creeps, buildings & map objectives

#include "dota/entities.hpp"
#include "dota/generated/domain_ids.gen.hpp"

namespace dota::units {

class Additive : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Additive;
    using CNPC::CNPC;
};
class AghsFortCreatureBatrider : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AghsFortCreatureBatrider;
    using CNPC::CNPC;
};
class AghsFortCreatureDragonKnight : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AghsFortCreatureDragonKnight;
    using CNPC::CNPC;
};
class AghsFortCreatureDungeonBat : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AghsFortCreatureDungeonBat;
    using CNPC::CNPC;
    int32_t FXAmbient() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXAmbient); } // m_nFXAmbient
};
class AghsFortSpectralTuskTombstone : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AghsFortSpectralTuskTombstone;
    using CNPC::CNPC;
};
class Announcer : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Announcer;
    using CNPC::CNPC;
    int32_t AudienceTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iAudienceTeam); } // m_iAudienceTeam
};
class AnnouncerKillingSpree : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AnnouncerKillingSpree;
    using CNPC::CNPC;
};
class BaseBlocker : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BaseBlocker;
    using CNPC::CNPC;
    int32_t PreviewViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewViewer); } // m_nPreviewViewer
};
class BrewmasterPrimalEarth : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BrewmasterPrimalEarth;
    using CNPC::CNPC;
    int32_t FXEarthAmbient1() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXEarthAmbient1); } // m_nFXEarthAmbient1
    int32_t FXEarthAmbient2() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXEarthAmbient2); } // m_nFXEarthAmbient2
};
class BrewmasterPrimalFire : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BrewmasterPrimalFire;
    using CNPC::CNPC;
    int32_t FXAmbient() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXAmbient); } // m_nFXAmbient
};
class BrewmasterPrimalStorm : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BrewmasterPrimalStorm;
    using CNPC::CNPC;
    int32_t FXStormAmbient1() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXStormAmbient1); } // m_nFXStormAmbient1
    int32_t FXStormAmbient2() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXStormAmbient2); } // m_nFXStormAmbient2
};
class BroodmotherSpiderling : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BroodmotherSpiderling;
    using CNPC::CNPC;
};
class BroodmotherStickyWeb : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BroodmotherStickyWeb;
    using CNPC::CNPC;
};
class BroodmotherWeb : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::BroodmotherWeb;
    using CNPC::CNPC;
    WorldPos Origin() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecOrigin); } // m_vecOrigin
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
};
class ClinkzSkeletonArmy : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::ClinkzSkeletonArmy;
    using CNPC::CNPC;
};
class Courier : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Courier;
    using CNPC::CNPC;
    bool UnitRespawned() const noexcept { return ReadField<bool>(schema::FieldId::m_bUnitRespawned); } // m_bUnitRespawned
    bool PreUpdateFlyingCourier() const noexcept { return ReadField<bool>(schema::FieldId::m_bPreUpdateFlyingCourier); } // m_bPreUpdateFlyingCourier
    bool FlyingCourier() const noexcept { return ReadField<bool>(schema::FieldId::m_bFlyingCourier); } // m_bFlyingCourier
    float RespawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flRespawnTime); } // m_flRespawnTime
    int32_t CourierState() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCourierState); } // m_nCourierState
    Handle CourierStateEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hCourierStateEntity); } // m_hCourierStateEntity
    int32_t SoleControllingPlayer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSoleControllingPlayer); } // m_nSoleControllingPlayer
    uintptr_t CourierModel() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strCourierModel); } // m_strCourierModel
    uintptr_t FlyingCourierModel() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strFlyingCourierModel); } // m_strFlyingCourierModel
    WorldPos SpawnLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vSpawnLocation); } // m_vSpawnLocation
    float LastLeavingFountainToastTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastLeavingFountainToastTime); } // m_flLastLeavingFountainToastTime
};
class Creature : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Creature;
    using CNPC::CNPC;
    bool IsCurrentlyChanneling() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsCurrentlyChanneling); } // m_bIsCurrentlyChanneling
    float ChannelCycle() const noexcept { return ReadField<float>(schema::FieldId::m_flChannelCycle); } // m_flChannelCycle
    bool Initialized() const noexcept { return ReadField<bool>(schema::FieldId::m_bInitialized); } // m_bInitialized
    bool CreatureCanRespawn() const noexcept { return ReadField<bool>(schema::FieldId::m_bCreatureCanRespawn); } // m_bCreatureCanRespawn
    bool UsesGestureBasedAttackAnimation() const noexcept { return ReadField<bool>(schema::FieldId::m_bUsesGestureBasedAttackAnimation); } // m_bUsesGestureBasedAttackAnimation
    bool IsHybridFlyer() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsHybridFlyer); } // m_bIsHybridFlyer
    bool RequiresReachingEndPath() const noexcept { return ReadField<bool>(schema::FieldId::m_bRequiresReachingEndPath); } // m_bRequiresReachingEndPath
    bool AggroOwnerOnDamage() const noexcept { return ReadField<bool>(schema::FieldId::m_bAggroOwnerOnDamage); } // m_bAggroOwnerOnDamage
    bool ReceivedAggroOnDamageOrder() const noexcept { return ReadField<bool>(schema::FieldId::m_bReceivedAggroOnDamageOrder); } // m_bReceivedAggroOnDamageOrder
    int32_t HPGain() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHPGain); } // m_nHPGain
    int32_t ManaGain() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nManaGain); } // m_nManaGain
    float HPRegenGain() const noexcept { return ReadField<float>(schema::FieldId::m_flHPRegenGain); } // m_flHPRegenGain
    float ManaRegenGain() const noexcept { return ReadField<float>(schema::FieldId::m_flManaRegenGain); } // m_flManaRegenGain
    int32_t DamageGain() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDamageGain); } // m_nDamageGain
    float ArmorGain() const noexcept { return ReadField<float>(schema::FieldId::m_flArmorGain); } // m_flArmorGain
    float MagicResistGain() const noexcept { return ReadField<float>(schema::FieldId::m_flMagicResistGain); } // m_flMagicResistGain
    float DisableResistGain() const noexcept { return ReadField<float>(schema::FieldId::m_flDisableResistGain); } // m_flDisableResistGain
    float AttackTimeGain() const noexcept { return ReadField<float>(schema::FieldId::m_flAttackTimeGain); } // m_flAttackTimeGain
    int32_t MoveSpeedGain() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nMoveSpeedGain); } // m_nMoveSpeedGain
    int32_t BountyGain() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nBountyGain); } // m_nBountyGain
    int32_t XPGain() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nXPGain); } // m_nXPGain
    int32_t PermanentDesire() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPermanentDesire); } // m_nPermanentDesire
    int32_t CreatureDesire() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCreatureDesire); } // m_nCreatureDesire
    int32_t CurrentCastBehavior() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurrentCastBehavior); } // m_nCurrentCastBehavior
    int32_t EconItemGroup() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nEconItemGroup); } // m_nEconItemGroup
    bool IsBuildingAggressive() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsBuildingAggressive); } // m_bIsBuildingAggressive
    bool IsHeroAggressive() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsHeroAggressive); } // m_bIsHeroAggressive
    bool DisableClumpingBehavior() const noexcept { return ReadField<bool>(schema::FieldId::m_bDisableClumpingBehavior); } // m_bDisableClumpingBehavior
    float DisableResistance() const noexcept { return ReadField<float>(schema::FieldId::m_flDisableResistance); } // m_flDisableResistance
    float UltimateDisableResistance() const noexcept { return ReadField<float>(schema::FieldId::m_flUltimateDisableResistance); } // m_flUltimateDisableResistance
    bool HasOffensiveAbility() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasOffensiveAbility); } // m_bHasOffensiveAbility
    bool HasDefensiveAbility() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasDefensiveAbility); } // m_bHasDefensiveAbility
    bool HasEscapeAbility() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasEscapeAbility); } // m_bHasEscapeAbility
    WorldPos DesiredCastLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDesiredCastLocation); } // m_vDesiredCastLocation
    WorldPos LastDamageSource() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastDamageSource); } // m_vLastDamageSource
    bool IsChampion() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsChampion); } // m_bIsChampion
    float RespawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flRespawnTime); } // m_flRespawnTime
};
class Creep : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Creep;
    using CNPC::CNPC;
    float Aim() const noexcept { return ReadField<float>(schema::FieldId::m_flAim); } // m_flAim
    int32_t Lane() const noexcept { return ReadField<int32_t>(schema::FieldId::m_Lane); } // m_Lane
    bool Pushback() const noexcept { return ReadField<bool>(schema::FieldId::m_bPushback); } // m_bPushback
};
class CreepLane : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CreepLane;
    using CNPC::CNPC;
    int32_t FoWTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFoWTeam); } // m_nFoWTeam
};
class CreepNeutral : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CreepNeutral;
    using CNPC::CNPC;
    uintptr_t DisplayName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_sDisplayName); } // m_sDisplayName
};
class CreepSiege : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CreepSiege;
    using CNPC::CNPC;
};
class CreepTalking : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CreepTalking;
    using CNPC::CNPC;
};
class CustomEffigy : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CustomEffigy;
    using CNPC::CNPC;
    uint32_t StatusEffectIndex() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unStatusEffectIndex); } // m_unStatusEffectIndex
    Handle Pedestal() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPedestal); } // m_hPedestal
};
class CustomGameAnnouncer : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CustomGameAnnouncer;
    using CNPC::CNPC;
};
class CustomGameAnnouncerAghanim : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::CustomGameAnnouncerAghanim;
    using CNPC::CNPC;
};
class DarkCarnivalBalloon : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::DarkCarnivalBalloon;
    using CNPC::CNPC;
};
class DataDriven : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::DataDriven;
    using CNPC::CNPC;
};
class EarthSpiritStone : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::EarthSpiritStone;
    using CNPC::CNPC;
};
class EffigyAghsFort : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::EffigyAghsFort;
    using CNPC::CNPC;
    uint32_t StatusEffectIndex() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unStatusEffectIndex); } // m_unStatusEffectIndex
};
class EffigyBattleCup : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::EffigyBattleCup;
    using CNPC::CNPC;
};
class EffigyStatue : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::EffigyStatue;
    using CNPC::CNPC;
    int32_t EffigyEvent() const noexcept { return ReadField<int32_t>(schema::FieldId::m_eEffigyEvent); } // m_eEffigyEvent
    int32_t EffigyLevel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nEffigyLevel); } // m_nEffigyLevel
    int32_t Quality() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nQuality); } // m_nQuality
    uint64_t EffigyParticleDef() const noexcept { return ReadField<uint64_t>(schema::FieldId::m_hEffigyParticleDef); } // m_hEffigyParticleDef
};
class ElderTitanAncestralSpirit : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::ElderTitanAncestralSpirit;
    using CNPC::CNPC;
};
class FalconersGloveHawk : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::FalconersGloveHawk;
    using CNPC::CNPC;
};
class FroglingEvent : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::FroglingEvent;
    using CNPC::CNPC;
    Handle HeroHandle() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHeroHandle); } // m_hHeroHandle
    int32_t FroglingIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFroglingIndex); } // m_nFroglingIndex
};
class GrimstrokeInkCreature : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::GrimstrokeInkCreature;
    using CNPC::CNPC;
};
class HoldoutTowerHeavySlow : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::HoldoutTowerHeavySlow;
    using CNPC::CNPC;
};
class HoldoutTowerLightFast : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::HoldoutTowerLightFast;
    using CNPC::CNPC;
};
class HoldoutTowerReduceSpeed : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::HoldoutTowerReduceSpeed;
    using CNPC::CNPC;
};
class IngisFatuus : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::IngisFatuus;
    using CNPC::CNPC;
};
class InvokerForgedSpirit : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::InvokerForgedSpirit;
    using CNPC::CNPC;
};
class JungleVarmint : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::JungleVarmint;
    using CNPC::CNPC;
};
class LargoFrogling : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::LargoFrogling;
    using CNPC::CNPC;
    Handle HeroHandle() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHeroHandle); } // m_hHeroHandle
    int32_t FroglingIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFroglingIndex); } // m_nFroglingIndex
};
class Launchpad : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Launchpad;
    using CNPC::CNPC;
    int32_t Strength() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iStrength); } // m_iStrength
};
class LichIceSpire : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::LichIceSpire;
    using CNPC::CNPC;
};
class LoopingSound : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::LoopingSound;
    using CNPC::CNPC;
    int32_t PrevLoopingSoundParity() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPrevLoopingSoundParity); } // m_nPrevLoopingSoundParity
    int32_t LoopingSoundParity() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLoopingSoundParity); } // m_nLoopingSoundParity
};
class Miniboss : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Miniboss;
    using CNPC::CNPC;
    int32_t VisualTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nVisualTeam); } // m_nVisualTeam
    float TransitionTimestamp() const noexcept { return ReadField<float>(schema::FieldId::m_flTransitionTimestamp); } // m_flTransitionTimestamp
    int32_t TempViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTempViewer); } // m_nTempViewer
    int32_t PreviewViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewViewer); } // m_nPreviewViewer
    int32_t TPFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTPFXIndex); } // m_nTPFXIndex
};
class MinibossMinion : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::MinibossMinion;
    using CNPC::CNPC;
};
class Nian : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Nian;
    using CNPC::CNPC;
    Handle Tail() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTail); } // m_hTail
    Handle Horn() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHorn); } // m_hHorn
};
class NianAttachment : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::NianAttachment;
    using CNPC::CNPC;
    bool AttachmentBroken() const noexcept { return ReadField<bool>(schema::FieldId::m_bAttachmentBroken); } // m_bAttachmentBroken
    int32_t FxIndexTailgrow() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nfxIndex_tailgrow); } // m_nfxIndex_tailgrow
};
class ObserverWard : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::ObserverWard;
    using CNPC::CNPC;
    int32_t Field_IDuration() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iDuration); } // m_iDuration
    int32_t PreviewViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewViewer); } // m_nPreviewViewer
    int32_t FoWTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFoWTeam); } // m_nFoWTeam
    bool PlacedInSpawnBox() const noexcept { return ReadField<bool>(schema::FieldId::m_bPlacedInSpawnBox); } // m_bPlacedInSpawnBox
    float SpawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flSpawnTime); } // m_flSpawnTime
};
class ObserverWardTrueSight : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::ObserverWardTrueSight;
    using CNPC::CNPC;
    float TrueSight() const noexcept { return ReadField<float>(schema::FieldId::m_flTrueSight); } // m_flTrueSight
    Handle AbilityEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hAbilityEntity); } // m_hAbilityEntity
};
class Pet : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Pet;
    using CNPC::CNPC;
    Handle HeroHandle() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHeroHandle); } // m_hHeroHandle
    float PetThreatLevel() const noexcept { return ReadField<float>(schema::FieldId::m_flPetThreatLevel); } // m_flPetThreatLevel
    bool ReadyToPerformCoopTeleport() const noexcept { return ReadField<bool>(schema::FieldId::m_bReadyToPerformCoopTeleport); } // m_bReadyToPerformCoopTeleport
    bool SupportsCoopTeleport() const noexcept { return ReadField<bool>(schema::FieldId::m_bSupportsCoopTeleport); } // m_bSupportsCoopTeleport
    int32_t CoopState() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCoopState); } // m_nCoopState
    uintptr_t PickupItemModel() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strPickupItemModel); } // m_strPickupItemModel
    Handle CarriedItem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hCarriedItem); } // m_hCarriedItem
    int32_t PetLevel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPetLevel); } // m_nPetLevel
    int32_t LevelupRule() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLevelupRule); } // m_nLevelupRule
    int32_t XPCompendiumEventID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nXPCompendiumEventID); } // m_nXPCompendiumEventID
};
class PhantomAssassinGroundDagger : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::PhantomAssassinGroundDagger;
    using CNPC::CNPC;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
};
class Poogie : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Poogie;
    using CNPC::CNPC;
};
class Promo : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Promo;
    using CNPC::CNPC;
};
class RattletrapCog : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::RattletrapCog;
    using CNPC::CNPC;
};
class RespawningTower : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::RespawningTower;
    using CNPC::CNPC;
};
class Roshan : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Roshan;
    using CNPC::CNPC;
    int32_t KillerTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iKillerTeam); } // m_iKillerTeam
    int32_t LastHealthPercent() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iLastHealthPercent); } // m_iLastHealthPercent
    Handle RadiantRoshanPit() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRadiantRoshanPit); } // m_hRadiantRoshanPit
    Handle DireRoshanPit() const noexcept { return ReadField<Handle>(schema::FieldId::m_hDireRoshanPit); } // m_hDireRoshanPit
    Handle RiverMidpoint() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRiverMidpoint); } // m_hRiverMidpoint
    bool GoldenRoshan() const noexcept { return ReadField<bool>(schema::FieldId::m_bGoldenRoshan); } // m_bGoldenRoshan
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
};
class RoshansBanner : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::RoshansBanner;
    using CNPC::CNPC;
};
class Scout : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Scout;
    using CNPC::CNPC;
    bool UnitRespawned() const noexcept { return ReadField<bool>(schema::FieldId::m_bUnitRespawned); } // m_bUnitRespawned
    float RespawnTime() const noexcept { return ReadField<float>(schema::FieldId::m_flRespawnTime); } // m_flRespawnTime
    int32_t ScoutState() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nScoutState); } // m_nScoutState
    Handle ScoutStateEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hScoutStateEntity); } // m_hScoutStateEntity
    int32_t SoleControllingPlayer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSoleControllingPlayer); } // m_nSoleControllingPlayer
    uintptr_t ScoutModel() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strScoutModel); } // m_strScoutModel
    WorldPos SpawnLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vSpawnLocation); } // m_vSpawnLocation
};
class SDKTower : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SDKTower;
    using CNPC::CNPC;
};
class SeasonalCNYBalloon : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalCNYBalloon;
    using CNPC::CNPC;
};
class SeasonalDragon : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalDragon;
    using CNPC::CNPC;
};
class SeasonalPenguin : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalPenguin;
    using CNPC::CNPC;
};
class SeasonalSnowman : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalSnowman;
    using CNPC::CNPC;
};
class SeasonalTI11Balloon : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalTI11Balloon;
    using CNPC::CNPC;
};
class SeasonalTI11BalloonDire : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalTI11BalloonDire;
    using CNPC::CNPC;
};
class SeasonalTI9Balloon : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalTI9Balloon;
    using CNPC::CNPC;
};
class SeasonalTI9Drums : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalTI9Drums;
    using CNPC::CNPC;
};
class SeasonalTI9Monkey : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SeasonalTI9Monkey;
    using CNPC::CNPC;
};
class ShadowShamanSerpentWard : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::ShadowShamanSerpentWard;
    using CNPC::CNPC;
    QAngle Le() const noexcept { return ReadField<QAngle>(schema::FieldId::m_angle); } // m_angle
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
};
class SideGunner : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SideGunner;
    using CNPC::CNPC;
    Handle OwningNPC() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOwningNPC); } // m_hOwningNPC
};
class SpiritBear : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::SpiritBear;
    using CNPC::CNPC;
    bool ShouldRespawn() const noexcept { return ReadField<bool>(schema::FieldId::m_bShouldRespawn); } // m_bShouldRespawn
    bool Stolen() const noexcept { return ReadField<bool>(schema::FieldId::m_bStolen); } // m_bStolen
};
class TargetDummy : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TargetDummy;
    using CNPC::CNPC;
    float DamageTaken() const noexcept { return ReadField<float>(schema::FieldId::m_flDamageTaken); } // m_flDamageTaken
    float LastHit() const noexcept { return ReadField<float>(schema::FieldId::m_flLastHit); } // m_flLastHit
    float StartDamageTime() const noexcept { return ReadField<float>(schema::FieldId::m_flStartDamageTime); } // m_flStartDamageTime
    float LastTargetDummyDamageTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastTargetDummyDamageTime); } // m_flLastTargetDummyDamageTime
};
class TechiesMinefieldSign : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TechiesMinefieldSign;
    using CNPC::CNPC;
};
class TechiesMines : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TechiesMines;
    using CNPC::CNPC;
    bool ShowPlacementRadius() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowPlacementRadius); } // m_bShowPlacementRadius
    int32_t RangeFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRangeFX); } // m_iRangeFX
};
class TemplarAssassinPsionicTrap : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TemplarAssassinPsionicTrap;
    using CNPC::CNPC;
};
class Thinker : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Thinker;
    using CNPC::CNPC;
    bool SendToAllPlayers() const noexcept { return ReadField<bool>(schema::FieldId::m_bSendToAllPlayers); } // m_bSendToAllPlayers
    bool SendToClients() const noexcept { return ReadField<bool>(schema::FieldId::m_bSendToClients); } // m_bSendToClients
};
class TidehunterAnchor : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TidehunterAnchor;
    using CNPC::CNPC;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    WorldPos ProjectilePosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectilePosition); } // m_vProjectilePosition
};
class TinkerTurret : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TinkerTurret;
    using CNPC::CNPC;
    QAngle Le() const noexcept { return ReadField<QAngle>(schema::FieldId::m_angle); } // m_angle
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
};
class TrapWard : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TrapWard;
    using CNPC::CNPC;
    uintptr_t DefaultAnim() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszDefaultAnim); } // m_iszDefaultAnim
    WorldPos TrapTargetLocal() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTrapTargetLocal); } // m_vTrapTargetLocal
};
class TreantEyesInTheForest : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TreantEyesInTheForest;
    using CNPC::CNPC;
    bool IsBlind() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsBlind); } // m_bIsBlind
};
class TuskSigil : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TuskSigil;
    using CNPC::CNPC;
    QAngle InitialAngles() const noexcept { return ReadField<QAngle>(schema::FieldId::m_angInitialAngles); } // m_angInitialAngles
};
class UndyingTombstone : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::UndyingTombstone;
    using CNPC::CNPC;
};
class UndyingZombie : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::UndyingZombie;
    using CNPC::CNPC;
};
class VenomancerPlagueWard : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::VenomancerPlagueWard;
    using CNPC::CNPC;
    bool IsMovable() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsMovable); } // m_bIsMovable
    QAngle Le() const noexcept { return ReadField<QAngle>(schema::FieldId::m_angle); } // m_angle
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
};
class VisageFamiliar : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::VisageFamiliar;
    using CNPC::CNPC;
    int32_t FXAmbient() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXAmbient); } // m_nFXAmbient
};
class WarlockGolem : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::WarlockGolem;
    using CNPC::CNPC;
};
class WitchDoctorWard : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::WitchDoctorWard;
    using CNPC::CNPC;
    int32_t TargetType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetType); } // m_nTargetType
    int32_t TargetFlags() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetFlags); } // m_nTargetFlags
    int32_t FXSkullIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXSkullIndex); } // m_nFXSkullIndex
};
class ZeusCloud : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::ZeusCloud;
    using CNPC::CNPC;
};
using SentryWard = ObserverWardTrueSight;
using Tormentor = Miniboss;

} // namespace dota::units

namespace dota::buildings {

class AghsfortAziyogUnderlordPortal : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AghsfortAziyogUnderlordPortal;
    using CNPC::CNPC;
    Handle OtherPortal() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOtherPortal); } // m_hOtherPortal
};
class AghsFortWatchTower : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::AghsFortWatchTower;
    using CNPC::CNPC;
    int32_t OptionNumber() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nOptionNumber); } // m_nOptionNumber
    float MovePlayersRadius() const noexcept { return ReadField<float>(schema::FieldId::m_flMovePlayersRadius); } // m_flMovePlayersRadius
    int32_t ExitDirection() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nExitDirection); } // m_nExitDirection
    WorldPos ExitLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vExitLocation); } // m_vExitLocation
    int32_t PathSelectedID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPathSelectedID); } // m_nPathSelectedID
    int32_t EncounterType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nEncounterType); } // m_nEncounterType
    bool IsEliteEncounter() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsEliteEncounter); } // m_bIsEliteEncounter
    bool IsAscensionLevelPicker() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAscensionLevelPicker); } // m_bIsAscensionLevelPicker
    uintptr_t EncounterName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strEncounterName); } // m_strEncounterName
    uintptr_t AscensionAbilities() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strAscensionAbilities); } // m_strAscensionAbilities
    Handle Effigy() const noexcept { return ReadField<Handle>(schema::FieldId::m_hEffigy); } // m_hEffigy
    float Yaw() const noexcept { return ReadField<float>(schema::FieldId::m_flYaw); } // m_flYaw
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flStartTime); } // m_flStartTime
    float CursorEnterTime() const noexcept { return ReadField<float>(schema::FieldId::m_flCursorEnterTime); } // m_flCursorEnterTime
    bool ShowingTooltip() const noexcept { return ReadField<bool>(schema::FieldId::m_bShowingTooltip); } // m_bShowingTooltip
    float LastUpdateTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastUpdateTime); } // m_flLastUpdateTime
    Handle RoomGate() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRoomGate); } // m_hRoomGate
    bool IsBeingChanneled() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsBeingChanneled); } // m_bIsBeingChanneled
    float GoalCaptureProgress() const noexcept { return ReadField<float>(schema::FieldId::m_flGoalCaptureProgress); } // m_flGoalCaptureProgress
    int32_t ChannellingParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nChannellingParticle); } // m_nChannellingParticle
    int32_t Depth() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDepth); } // m_nDepth
    Handle Pedestal() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPedestal); } // m_hPedestal
    Handle ParticleSystem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hParticleSystem); } // m_hParticleSystem
};
class Barracks : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Barracks;
    using CNPC::CNPC;
};
class Building : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Building;
    using CNPC::CNPC;
    int32_t DamageLevel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iDamageLevel); } // m_iDamageLevel
    QAngle InitialAngles() const noexcept { return ReadField<QAngle>(schema::FieldId::m_angInitialAngles); } // m_angInitialAngles
    int32_t HeroStatueSequence() const noexcept { return ReadField<int32_t>(schema::FieldId::m_hHeroStatueSequence); } // m_hHeroStatueSequence
    int32_t ConstantLayerSequence() const noexcept { return ReadField<int32_t>(schema::FieldId::m_hConstantLayerSequence); } // m_hConstantLayerSequence
    float HeroStatueCycle() const noexcept { return ReadField<float>(schema::FieldId::m_fHeroStatueCycle); } // m_fHeroStatueCycle
    int32_t HeroStatueStatusEffectIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iHeroStatueStatusEffectIndex); } // m_iHeroStatueStatusEffectIndex
    bool HeroStatue() const noexcept { return ReadField<bool>(schema::FieldId::m_bHeroStatue); } // m_bHeroStatue
    bool BattleCup() const noexcept { return ReadField<bool>(schema::FieldId::m_bBattleCup); } // m_bBattleCup
    Color ParticleTintColor() const noexcept { return ReadField<Color>(schema::FieldId::m_ParticleTintColor); } // m_ParticleTintColor
    int32_t FoWTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFoWTeam); } // m_nFoWTeam
    int32_t AmbientFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAmbientFXIndex); } // m_nAmbientFXIndex
    int32_t TPFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTPFXIndex); } // m_nTPFXIndex
    int32_t StatusFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nStatusFXIndex); } // m_nStatusFXIndex
    uint64_t FXIndex() const noexcept { return ReadField<uint64_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    uint64_t FXIndexDestruction() const noexcept { return ReadField<uint64_t>(schema::FieldId::m_nFXIndexDestruction); } // m_nFXIndexDestruction
    int32_t HeroStatueOwnerPlayerID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iHeroStatueOwnerPlayerID); } // m_iHeroStatueOwnerPlayerID
    uintptr_t LinkedUnit() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszLinkedUnit); } // m_iszLinkedUnit
    uintptr_t AmbientEffectName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszAmbientEffectName); } // m_iszAmbientEffectName
    uintptr_t DestructionEffectName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszDestructionEffectName); } // m_iszDestructionEffectName
    uintptr_t DamageModelLevel1() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszDamageModelLevel1); } // m_iszDamageModelLevel1
    uintptr_t DamageModelLevel2() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszDamageModelLevel2); } // m_iszDamageModelLevel2
    uintptr_t DamageEffectLevel1() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszDamageEffectLevel1); } // m_iszDamageEffectLevel1
    uintptr_t DamageEffectLevel2() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_iszDamageEffectLevel2); } // m_iszDamageEffectLevel2
    float DamageThresholdLevel1() const noexcept { return ReadField<float>(schema::FieldId::m_flDamageThresholdLevel1); } // m_flDamageThresholdLevel1
    float DamageThresholdLevel2() const noexcept { return ReadField<float>(schema::FieldId::m_flDamageThresholdLevel2); } // m_flDamageThresholdLevel2
    bool VulnerableOnCreepSpawn() const noexcept { return ReadField<bool>(schema::FieldId::m_bVulnerableOnCreepSpawn); } // m_bVulnerableOnCreepSpawn
    bool HasOverriddenDestructionEffect() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasOverriddenDestructionEffect); } // m_bHasOverriddenDestructionEffect
    int32_t UpgradeIdentifier() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iUpgradeIdentifier); } // m_iUpgradeIdentifier
    int32_t InvulnCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iInvulnCount); } // m_iInvulnCount
    int32_t PlayerOwner() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPlayerOwner); } // m_iPlayerOwner
    bool IsDireSide() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsDireSide); } // m_bIsDireSide
    int32_t Lane() const noexcept { return ReadField<int32_t>(schema::FieldId::m_Lane); } // m_Lane
    WorldPos OverrideInitialAngles() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vOverrideInitialAngles); } // m_vOverrideInitialAngles
    WorldPos OverrideInitialAnglesBG() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vOverrideInitialAnglesBG); } // m_vOverrideInitialAnglesBG
    int32_t Field_NOverrideInitialAngles() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nOverrideInitialAngles); } // m_nOverrideInitialAngles
    uint64_t DestroySnd() const noexcept { return ReadField<uint64_t>(schema::FieldId::m_sDestroySnd); } // m_sDestroySnd
    uint64_t DmgLvl1Snd() const noexcept { return ReadField<uint64_t>(schema::FieldId::m_sDmgLvl1Snd); } // m_sDmgLvl1Snd
    uint64_t DmgLvl2Snd() const noexcept { return ReadField<uint64_t>(schema::FieldId::m_sDmgLvl2Snd); } // m_sDmgLvl2Snd
};
class Filler : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Filler;
    using CNPC::CNPC;
};
class Fort : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Fort;
    using CNPC::CNPC;
    uint32_t RandomSeed() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unRandomSeed); } // m_unRandomSeed
};
class Fountain : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Fountain;
    using CNPC::CNPC;
};
class HallofFame : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::HallofFame;
    using CNPC::CNPC;
    int32_t Field_HallofFame() const noexcept { return ReadField<int32_t>(schema::FieldId::m_HallofFame); } // m_HallofFame
    int32_t VentDotaPlayerTeamChanged() const noexcept { return ReadField<int32_t>(schema::FieldId::m_event_dota_player_team_changed); } // m_event_dota_player_team_changed
};
class Healer : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Healer;
    using CNPC::CNPC;
    int32_t RangeFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRangeFX); } // m_iRangeFX
};
class HoldoutTower : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::HoldoutTower;
    using CNPC::CNPC;
    int32_t TowerType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTowerType); } // m_iTowerType
};
class Lantern : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Lantern;
    using CNPC::CNPC;
    uintptr_t InteractAbilityName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szInteractAbilityName); } // m_szInteractAbilityName
    int32_t PreviewViewer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewViewer); } // m_nPreviewViewer
    int32_t CurrentOwningTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurrentOwningTeam); } // m_nCurrentOwningTeam
    int32_t CurrentActivity() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurrentActivity); } // m_nCurrentActivity
    bool CanBeCaptured() const noexcept { return ReadField<bool>(schema::FieldId::m_bCanBeCaptured); } // m_bCanBeCaptured
    int32_t FxIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iFxIndex); } // m_iFxIndex
};
class LotusPool : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::LotusPool;
    using CNPC::CNPC;
    int32_t LotusCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLotusCount); } // m_nLotusCount
    int32_t Intervals() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nIntervals); } // m_nIntervals
    int32_t LotusSeconds() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLotusSeconds); } // m_nLotusSeconds
    int32_t LotusMax() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLotusMax); } // m_nLotusMax
    bool InVision() const noexcept { return ReadField<bool>(schema::FieldId::m_bInVision); } // m_bInVision
};
class NeutralItemStash : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::NeutralItemStash;
    using CNPC::CNPC;
    bool HasFoundProps() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasFoundProps); } // m_bHasFoundProps
    bool DidHaveNewItems() const noexcept { return ReadField<bool>(schema::FieldId::m_bDidHaveNewItems); } // m_bDidHaveNewItems
};
class RotatableBuilding : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::RotatableBuilding;
    using CNPC::CNPC;
    int32_t ObsoleteHeroStatueSequence() const noexcept { return ReadField<int32_t>(schema::FieldId::m_hObsoleteHeroStatueSequence); } // m_hObsoleteHeroStatueSequence
    int32_t ObsoleteConstantLayerSequence() const noexcept { return ReadField<int32_t>(schema::FieldId::m_hObsoleteConstantLayerSequence); } // m_hObsoleteConstantLayerSequence
};
class Shop : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Shop;
    using CNPC::CNPC;
    int32_t ShopType() const noexcept { return ReadField<int32_t>(schema::FieldId::m_ShopType); } // m_ShopType
    WorldPos ShopFXOrigin() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vShopFXOrigin); } // m_vShopFXOrigin
    float LastSpeech() const noexcept { return ReadField<float>(schema::FieldId::m_flLastSpeech); } // m_flLastSpeech
    int32_t ShopFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nShopFX); } // m_nShopFX
};
class TemplarGate : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TemplarGate;
    using CNPC::CNPC;
    Handle OtherPortal() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOtherPortal); } // m_hOtherPortal
};
class Tower : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::Tower;
    using CNPC::CNPC;
    bool WasInRange() const noexcept { return ReadField<bool>(schema::FieldId::m_bWasInRange); } // m_bWasInRange
    uint8_t TowerTier() const noexcept { return ReadField<uint8_t>(schema::FieldId::m_unTowerTier); } // m_unTowerTier
    float TowerAggroDangerAmount() const noexcept { return ReadField<float>(schema::FieldId::m_fTowerAggroDangerAmount); } // m_fTowerAggroDangerAmount
    float ControlledUnitInRangeAmount() const noexcept { return ReadField<float>(schema::FieldId::m_flControlledUnitInRangeAmount); } // m_flControlledUnitInRangeAmount
    float ControlledUnitTargettedAmount() const noexcept { return ReadField<float>(schema::FieldId::m_flControlledUnitTargettedAmount); } // m_flControlledUnitTargettedAmount
    uintptr_t AnticipationFXName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szAnticipationFXName); } // m_szAnticipationFXName
    Handle PrevTowerAttackTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPrevTowerAttackTarget); } // m_hPrevTowerAttackTarget
    Handle TowerAttackTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTowerAttackTarget); } // m_hTowerAttackTarget
    Handle TowerHighFiveTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTowerHighFiveTarget); } // m_hTowerHighFiveTarget
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
    QAngle DefaultCustomTowerAngle() const noexcept { return ReadField<QAngle>(schema::FieldId::m_angDefaultCustomTowerAngle); } // m_angDefaultCustomTowerAngle
    float LastAimYaw() const noexcept { return ReadField<float>(schema::FieldId::m_flLastAimYaw); } // m_flLastAimYaw
    bool ClientSideCustomTower() const noexcept { return ReadField<bool>(schema::FieldId::m_bClientSideCustomTower); } // m_bClientSideCustomTower
    int32_t AltHeldRangeFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAltHeldRangeFX); } // m_nAltHeldRangeFX
    int32_t RangeFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRangeFX); } // m_iRangeFX
    int32_t PulseFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPulseFX); } // m_iPulseFX
    int32_t AnticipationFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iAnticipationFX); } // m_iAnticipationFX
};
class TwinGate : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::TwinGate;
    using CNPC::CNPC;
    Handle OtherPortal() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOtherPortal); } // m_hOtherPortal
};
class UnderlordPortal : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::UnderlordPortal;
    using CNPC::CNPC;
    Handle OtherPortal() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOtherPortal); } // m_hOtherPortal
};
class WatchTower : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::WatchTower;
    using CNPC::CNPC;
    uintptr_t OutpostName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szOutpostName); } // m_szOutpostName
    uintptr_t InteractAbilityName() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szInteractAbilityName); } // m_szInteractAbilityName
    int32_t RangeFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRangeFX); } // m_iRangeFX
};
class XPFountain : public CNPC {
public:
    static constexpr UnitClassId kClassId = UnitClassId::XPFountain;
    using CNPC::CNPC;
    bool Active() const noexcept { return ReadField<bool>(schema::FieldId::m_bActive); } // m_bActive
    bool IsBeingGranted() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsBeingGranted); } // m_bIsBeingGranted
    bool WasBeingGranted() const noexcept { return ReadField<bool>(schema::FieldId::m_bWasBeingGranted); } // m_bWasBeingGranted
    int32_t Intervals() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nIntervals); } // m_nIntervals
    int32_t FxRing() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFxRing); } // m_nFxRing
};
using WisdomShrine = XPFountain;
using Outpost = WatchTower;
using Ancient = Fort;
using Shrine = Healer;

} // namespace dota::buildings
