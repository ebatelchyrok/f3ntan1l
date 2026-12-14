#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Sven (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/sven.gen.hpp"

namespace dota::heroes {

class Sven : public HeroOf<Sven, HeroId::Sven> {
public:
    using Base = HeroOf<Sven, HeroId::Sven>;
    using Base::Base;
    abilities::SvenGodsStrength GodsStrength() const noexcept { return GetAbility<abilities::SvenGodsStrength>(); }
    abilities::SvenGreatCleave GreatCleave() const noexcept { return GetAbility<abilities::SvenGreatCleave>(); }
    abilities::SvenStormBolt StormBolt() const noexcept { return GetAbility<abilities::SvenStormBolt>(); }
    abilities::SvenVanquisher Vanquisher() const noexcept { return GetAbility<abilities::SvenVanquisher>(); }
    abilities::SvenWarcry Warcry() const noexcept { return GetAbility<abilities::SvenWarcry>(); }
    abilities::SvenWrathOfGod WrathOfGod() const noexcept { return GetAbility<abilities::SvenWrathOfGod>(); }
};
static_assert(sizeof(Sven) == sizeof(CHero) && __is_trivially_copyable(Sven), "Sven must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
