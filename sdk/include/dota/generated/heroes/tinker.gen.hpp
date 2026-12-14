#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates

#include "dota/core_entities.hpp"
#include "dota/generated/abilities/tinker.gen.hpp"

namespace dota::abilities {

class TinkerLaser : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::Tinker_Laser;
    using CTargetedUnitAbility::CTargetedUnitAbility;

    float    LaserDamage()   const noexcept { return ReadSpecial<float>(SpecialKey::LaserDamage); }
    Duration BlindDuration() const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationHero); }
    Distance AoERadius()     const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion); }
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    Distance ScepterBounceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterBounceRadius, lvl); }
    [[deprecated("Use LaserDamage()")]] Damage Special_LaserDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::LaserDamage, lvl); }
    float MissRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissRate, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use AoERadius()")]] Distance RadiusExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion, lvl); }
    float SplashPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplashPct, lvl); }
    Distance ScepterBonusCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterBonusCastRange, lvl); }
    float ScepterReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterReductionPct, lvl); }
    float ScepterReductionPiercesDebuffImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterReductionPiercesDebuffImmunity, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LaserDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinkerLaser) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TinkerLaser), "TinkerLaser must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

class TinkerMarch : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::Tinker_MarchOfTheMachines;
    using CTargetedPointAbility::CTargetedPointAbility;

    Distance Radius()         const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }
    Distance SplashRadius()   const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius); }
    float    DamagePerRobot() const noexcept { return ReadSpecial<float>(SpecialKey::Damage); }
    Duration DurationTime()   const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    [[deprecated("Use Radius()")]] Distance Special_Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    [[deprecated("Use DamagePerRobot()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance CollisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CollisionRadius, lvl); }
    [[deprecated("Use SplashRadius()")]] Distance Special_SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    [[deprecated("Use DurationTime()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MachinesPerSec(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MachinesPerSec, lvl); }
    Distance DistanceValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    [[deprecated("Use DistanceValue()")]] Distance Special_Distance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    float HealPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    Duration HealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinkerMarch) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TinkerMarch), "TinkerMarch must stay a CTargetedPointAbility-sized trivially copyable wrapper");
using TinkerMarchOfTheMachines = TinkerMarch;

class TinkerRearm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::Tinker_Rearm;
    using CNoTargetAbility::CNoTargetAbility;

    Duration ChannelDuration() const noexcept { return ChannelTime(); }
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    Duration ArmorDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorDuration, lvl); }
    bool AffectsItems(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AffectsItems, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinkerRearm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TinkerRearm), "TinkerRearm must stay a CNoTargetAbility-sized trivially copyable wrapper");

class TinkerKeenTeleport : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::Tinker_KeenTeleport;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;

    Distance OutpostRadius() const noexcept { return ReadSpecial<Distance>(SpecialKey::OutpostRadius); }
    Handle TeleportTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTeleportTarget); } // m_hTeleportTarget
    WorldPos Destination() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDestination); } // m_vDestination
    int32_t MinDistance() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iMinDistance); } // m_iMinDistance
    float BaseTeleportTime() const noexcept { return ReadField<float>(schema::FieldId::m_flBaseTeleportTime); } // m_flBaseTeleportTime
    int32_t FXCaster() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXCaster); } // m_nFXCaster
    int32_t FXOrigin() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXOrigin); } // m_nFXOrigin
    int32_t FXDestination() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDestination); } // m_nFXDestination
    Distance MinimunDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinimunDistance, lvl); }
    Distance MaximumDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaximumDistance, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    Duration ChannelTimeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTimeTooltip, lvl); }
    Duration AdditionalStartingCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AdditionalStartingCooldown, lvl); }
    float CreepTeleportLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepTeleportLevel, lvl); }
    float HeroTeleportLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroTeleportLevel, lvl); }
    Duration OutpostChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OutpostChannelTime, lvl); }
    Duration JungleOutpostChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JungleOutpostChannelTime, lvl); }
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
static_assert(sizeof(TinkerKeenTeleport) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(TinkerKeenTeleport), "TinkerKeenTeleport must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities

namespace dota::heroes {

class Tinker : public CHero {
public:
    static constexpr HeroId kHeroId = HeroId::Tinker;
    using CHero::CHero;

    abilities::TinkerLaser        Laser()              const noexcept { return GetAbility<abilities::TinkerLaser>(); }
    abilities::TinkerMarch        March()              const noexcept { return GetAbility<abilities::TinkerMarch>(); }
    abilities::TinkerMarch        MarchOfTheMachines() const noexcept { return March(); }
    abilities::TinkerRearm        Rearm()              const noexcept { return GetAbility<abilities::TinkerRearm>(); }
    abilities::TinkerKeenTeleport KeenConveyance()     const noexcept { return GetAbility<abilities::TinkerKeenTeleport>(); }
    abilities::TinkerDefenseMatrix DefenseMatrix() const noexcept { return GetAbility<abilities::TinkerDefenseMatrix>(); }
    abilities::TinkerEureka Eureka() const noexcept { return GetAbility<abilities::TinkerEureka>(); }
    abilities::TinkerHeatSeekingMissile HeatSeekingMissile() const noexcept { return GetAbility<abilities::TinkerHeatSeekingMissile>(); }
    abilities::TinkerInnateKeenTeleportGoldOnDeath InnateKeenTeleportGoldOnDeath() const noexcept { return GetAbility<abilities::TinkerInnateKeenTeleportGoldOnDeath>(); }
    abilities::TinkerInnateKeenTeleportXpOnDeath InnateKeenTeleportXpOnDeath() const noexcept { return GetAbility<abilities::TinkerInnateKeenTeleportXpOnDeath>(); }
    abilities::TinkerShrinkRay ShrinkRay() const noexcept { return GetAbility<abilities::TinkerShrinkRay>(); }
    abilities::TinkerWarpGrenade WarpGrenade() const noexcept { return GetAbility<abilities::TinkerWarpGrenade>(); }
    // ---- Rich hero API (code-generated from the VPK hero block +
    // game DB; same shape on every hero, empty fallbacks when the
    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/
    // Facets with per-hero data-driven versions.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);
    CAbility Ultimate() const noexcept { return CAbility(GetAbility<abilities::TinkerRearm>().Id()); }
    fn::SmallVec<AbilityId, 8> Talents() const noexcept {
        fn::SmallVec<AbilityId, 8> out;
        for (AbilityId id : db::TalentsFor(kHeroId)) out.Push(id);
        return out;
    }
    fn::Option<AbilityId> TalentAt(int level) const noexcept {
        if (level < 10 || level > 25 || ((level - 10) % 5) != 0) return {};
        const size_t tier = static_cast<size_t>(level - 10) / 5;
        std::span<const AbilityId> list = db::TalentsFor(kHeroId);
        if (list.size() < tier * 2 + 2) return {};
        const AbilityId a = list[tier * 2];
        const AbilityId b = list[tier * 2 + 1];
        if (TalentIsLearned(a)) return a;
        if (TalentIsLearned(b)) return b;
        return {};
    }
    fn::SmallVec<FacetId, 8> Facets() const noexcept {
        fn::SmallVec<FacetId, 8> out;
        for (const db::HeroFacetSpec& f : db::FacetsFor(kHeroId))
            out.Push(static_cast<FacetId>(f.name_hash));
        return out;
    }
    fn::Option<FacetId> Facet() const noexcept {
        const int32_t id = GetFacetID();
        if (id == 0) return {};
        const uint32_t as_hash = static_cast<uint32_t>(id);
        if (db::FindFacet(kHeroId, as_hash))
            return static_cast<FacetId>(as_hash);
        // Live games report a 1-based facet slot; map it positionally.
        std::span<const db::HeroFacetSpec> list = db::FacetsFor(kHeroId);
        if (id > 0 && static_cast<size_t>(id) <= list.size())
            return static_cast<FacetId>(list[static_cast<size_t>(id) - 1].name_hash);
        return {};
    }
    fn::Option<std::string_view> Role() const noexcept { return std::string_view{"Carry"}; }
    fn::SmallVec<std::string_view, 8> Roles() const noexcept {
        fn::SmallVec<std::string_view, 8> out;
        out.Push(std::string_view{"Carry"});
        out.Push(std::string_view{"Nuker"});
        out.Push(std::string_view{"Pusher"});
        return out;
    }
    int Complexity() const noexcept { return 2; }
};
static_assert(sizeof(Tinker) == sizeof(CHero) && __is_trivially_copyable(Tinker), "Tinker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
