#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Ursa (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/ursa.gen.hpp"

namespace dota::heroes {

class Ursa : public HeroOf<Ursa, HeroId::Ursa> {
public:
    using Base = HeroOf<Ursa, HeroId::Ursa>;
    using Base::Base;
    abilities::UrsaBearDown BearDown() const noexcept { return GetAbility<abilities::UrsaBearDown>(); }
    abilities::UrsaEarthshock Earthshock() const noexcept { return GetAbility<abilities::UrsaEarthshock>(); }
    abilities::UrsaEnrage Enrage() const noexcept { return GetAbility<abilities::UrsaEnrage>(); }
    abilities::UrsaFurySwipes FurySwipes() const noexcept { return GetAbility<abilities::UrsaFurySwipes>(); }
    abilities::UrsaMaul Maul() const noexcept { return GetAbility<abilities::UrsaMaul>(); }
    abilities::UrsaOverpower Overpower() const noexcept { return GetAbility<abilities::UrsaOverpower>(); }
};
static_assert(sizeof(Ursa) == sizeof(CHero) && __is_trivially_copyable(Ursa), "Ursa must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
