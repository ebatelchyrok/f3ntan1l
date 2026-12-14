#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Furion (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/furion.gen.hpp"

namespace dota::heroes {

class Furion : public HeroOf<Furion, HeroId::Furion> {
public:
    using Base = HeroOf<Furion, HeroId::Furion>;
    using Base::Base;
    abilities::FurionArborealMight ArborealMight() const noexcept { return GetAbility<abilities::FurionArborealMight>(); }
    abilities::FurionCurseOfTheForest CurseOfTheForest() const noexcept { return GetAbility<abilities::FurionCurseOfTheForest>(); }
    abilities::FurionFecundity Fecundity() const noexcept { return GetAbility<abilities::FurionFecundity>(); }
    abilities::FurionForceOfNature ForceOfNature() const noexcept { return GetAbility<abilities::FurionForceOfNature>(); }
    abilities::FurionGreaterSprout GreaterSprout() const noexcept { return GetAbility<abilities::FurionGreaterSprout>(); }
    abilities::FurionHedgerow Hedgerow() const noexcept { return GetAbility<abilities::FurionHedgerow>(); }
    abilities::FurionSpiritOfTheForest SpiritOfTheForest() const noexcept { return GetAbility<abilities::FurionSpiritOfTheForest>(); }
    abilities::FurionSprout Sprout() const noexcept { return GetAbility<abilities::FurionSprout>(); }
    abilities::FurionTeleportation Teleportation() const noexcept { return GetAbility<abilities::FurionTeleportation>(); }
    abilities::FurionWrathOfNature WrathOfNature() const noexcept { return GetAbility<abilities::FurionWrathOfNature>(); }
};
static_assert(sizeof(Furion) == sizeof(CHero) && __is_trivially_copyable(Furion), "Furion must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
