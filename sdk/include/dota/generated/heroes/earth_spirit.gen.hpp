#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero EarthSpirit (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/earth_spirit.gen.hpp"

namespace dota::heroes {

class EarthSpirit : public HeroOf<EarthSpirit, HeroId::EarthSpirit> {
public:
    using Base = HeroOf<EarthSpirit, HeroId::EarthSpirit>;
    using Base::Base;
    abilities::EarthSpiritBoulderSmash BoulderSmash() const noexcept { return GetAbility<abilities::EarthSpiritBoulderSmash>(); }
    abilities::EarthSpiritGeomagneticGrip GeomagneticGrip() const noexcept { return GetAbility<abilities::EarthSpiritGeomagneticGrip>(); }
    abilities::EarthSpiritMagnetize Magnetize() const noexcept { return GetAbility<abilities::EarthSpiritMagnetize>(); }
    abilities::EarthSpiritPetrify Petrify() const noexcept { return GetAbility<abilities::EarthSpiritPetrify>(); }
    abilities::EarthSpiritRollingBoulder RollingBoulder() const noexcept { return GetAbility<abilities::EarthSpiritRollingBoulder>(); }
};
static_assert(sizeof(EarthSpirit) == sizeof(CHero) && __is_trivially_copyable(EarthSpirit), "EarthSpirit must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
