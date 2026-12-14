#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Centaur (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/centaur.gen.hpp"

namespace dota::heroes {

class Centaur : public HeroOf<Centaur, HeroId::Centaur> {
public:
    using Base = HeroOf<Centaur, HeroId::Centaur>;
    using Base::Base;
    abilities::CentaurDoubleEdge DoubleEdge() const noexcept { return GetAbility<abilities::CentaurDoubleEdge>(); }
    abilities::CentaurHoofStomp HoofStomp() const noexcept { return GetAbility<abilities::CentaurHoofStomp>(); }
    abilities::CentaurHorsepower Horsepower() const noexcept { return GetAbility<abilities::CentaurHorsepower>(); }
    abilities::CentaurMount Mount() const noexcept { return GetAbility<abilities::CentaurMount>(); }
    abilities::CentaurOverrun Overrun() const noexcept { return GetAbility<abilities::CentaurOverrun>(); }
    abilities::CentaurRawhide Rawhide() const noexcept { return GetAbility<abilities::CentaurRawhide>(); }
    abilities::CentaurReturn Return() const noexcept { return GetAbility<abilities::CentaurReturn>(); }
    abilities::CentaurStampede Stampede() const noexcept { return GetAbility<abilities::CentaurStampede>(); }
    abilities::CentaurWorkHorse WorkHorse() const noexcept { return GetAbility<abilities::CentaurWorkHorse>(); }
};
static_assert(sizeof(Centaur) == sizeof(CHero) && __is_trivially_copyable(Centaur), "Centaur must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
