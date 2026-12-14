#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero ElderTitan (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/elder_titan.gen.hpp"

namespace dota::heroes {

class ElderTitan : public HeroOf<ElderTitan, HeroId::ElderTitan> {
public:
    using Base = HeroOf<ElderTitan, HeroId::ElderTitan>;
    using Base::Base;
    abilities::ElderTitanAncestralSpirit AncestralSpirit() const noexcept { return GetAbility<abilities::ElderTitanAncestralSpirit>(); }
    abilities::ElderTitanEarthSplitter EarthSplitter() const noexcept { return GetAbility<abilities::ElderTitanEarthSplitter>(); }
    abilities::ElderTitanEchoStomp EchoStomp() const noexcept { return GetAbility<abilities::ElderTitanEchoStomp>(); }
    abilities::ElderTitanEchoStompSpirit EchoStompSpirit() const noexcept { return GetAbility<abilities::ElderTitanEchoStompSpirit>(); }
    abilities::ElderTitanMomentum Momentum() const noexcept { return GetAbility<abilities::ElderTitanMomentum>(); }
    abilities::ElderTitanMoveSpirit MoveSpirit() const noexcept { return GetAbility<abilities::ElderTitanMoveSpirit>(); }
    abilities::ElderTitanNaturalOrder NaturalOrder() const noexcept { return GetAbility<abilities::ElderTitanNaturalOrder>(); }
    abilities::ElderTitanNaturalOrderSpirit NaturalOrderSpirit() const noexcept { return GetAbility<abilities::ElderTitanNaturalOrderSpirit>(); }
    abilities::ElderTitanReturnSpirit ReturnSpirit() const noexcept { return GetAbility<abilities::ElderTitanReturnSpirit>(); }
};
static_assert(sizeof(ElderTitan) == sizeof(CHero) && __is_trivially_copyable(ElderTitan), "ElderTitan must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
