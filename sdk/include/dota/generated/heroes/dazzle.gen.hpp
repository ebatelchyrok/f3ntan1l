#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Dazzle (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/_shared__5.gen.hpp"
#include "dota/generated/abilities/dazzle.gen.hpp"

namespace dota::heroes {

class Dazzle : public HeroOf<Dazzle, HeroId::Dazzle> {
public:
    using Base = HeroOf<Dazzle, HeroId::Dazzle>;
    using Base::Base;
    abilities::DazzleBadJuju BadJuju() const noexcept { return GetAbility<abilities::DazzleBadJuju>(); }
    abilities::DazzleGoodJuju GoodJuju() const noexcept { return GetAbility<abilities::DazzleGoodJuju>(); }
    abilities::DazzleInnateWeave InnateWeave() const noexcept { return GetAbility<abilities::DazzleInnateWeave>(); }
    abilities::DazzleNothlBoon NothlBoon() const noexcept { return GetAbility<abilities::DazzleNothlBoon>(); }
    abilities::DazzlePoisonTouch PoisonTouch() const noexcept { return GetAbility<abilities::DazzlePoisonTouch>(); }
    abilities::DazzleRainOfVermin RainOfVermin() const noexcept { return GetAbility<abilities::DazzleRainOfVermin>(); }
    abilities::DazzleShadowWave ShadowWave() const noexcept { return GetAbility<abilities::DazzleShadowWave>(); }
    abilities::DazzleShallowGrave ShallowGrave() const noexcept { return GetAbility<abilities::DazzleShallowGrave>(); }
    abilities::DazzleWeave Weave() const noexcept { return GetAbility<abilities::DazzleWeave>(); }
};
static_assert(sizeof(Dazzle) == sizeof(CHero) && __is_trivially_copyable(Dazzle), "Dazzle must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
