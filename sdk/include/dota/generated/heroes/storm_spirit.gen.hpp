#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero StormSpirit (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/storm_spirit.gen.hpp"

namespace dota::heroes {

class StormSpirit : public HeroOf<StormSpirit, HeroId::StormSpirit> {
public:
    using Base = HeroOf<StormSpirit, HeroId::StormSpirit>;
    using Base::Base;
    abilities::StormSpiritBallLightning BallLightning() const noexcept { return GetAbility<abilities::StormSpiritBallLightning>(); }
    abilities::StormSpiritElectricRave ElectricRave() const noexcept { return GetAbility<abilities::StormSpiritElectricRave>(); }
    abilities::StormSpiritElectricVortex ElectricVortex() const noexcept { return GetAbility<abilities::StormSpiritElectricVortex>(); }
    abilities::StormSpiritGalvanized Galvanized() const noexcept { return GetAbility<abilities::StormSpiritGalvanized>(); }
    abilities::StormSpiritOverload Overload() const noexcept { return GetAbility<abilities::StormSpiritOverload>(); }
    abilities::StormSpiritStaticRemnant StaticRemnant() const noexcept { return GetAbility<abilities::StormSpiritStaticRemnant>(); }
};
static_assert(sizeof(StormSpirit) == sizeof(CHero) && __is_trivially_copyable(StormSpirit), "StormSpirit must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
