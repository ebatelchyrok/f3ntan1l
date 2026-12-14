#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero EmberSpirit (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/ember_spirit.gen.hpp"

namespace dota::heroes {

class EmberSpirit : public HeroOf<EmberSpirit, HeroId::EmberSpirit> {
public:
    using Base = HeroOf<EmberSpirit, HeroId::EmberSpirit>;
    using Base::Base;
    abilities::EmberSpiritActivateFireRemnant ActivateFireRemnant() const noexcept { return GetAbility<abilities::EmberSpiritActivateFireRemnant>(); }
    abilities::EmberSpiritFireRemnant FireRemnant() const noexcept { return GetAbility<abilities::EmberSpiritFireRemnant>(); }
    abilities::EmberSpiritFlameGuard FlameGuard() const noexcept { return GetAbility<abilities::EmberSpiritFlameGuard>(); }
    abilities::EmberSpiritSearingChains SearingChains() const noexcept { return GetAbility<abilities::EmberSpiritSearingChains>(); }
    abilities::EmberSpiritSleightOfFist SleightOfFist() const noexcept { return GetAbility<abilities::EmberSpiritSleightOfFist>(); }
};
static_assert(sizeof(EmberSpirit) == sizeof(CHero) && __is_trivially_copyable(EmberSpirit), "EmberSpirit must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
