#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero BeastmasterHawk (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/beastmaster_hawk.gen.hpp"

namespace dota::heroes {

class BeastmasterHawk : public HeroOf<BeastmasterHawk, HeroId::BeastmasterHawk> {
public:
    using Base = HeroOf<BeastmasterHawk, HeroId::BeastmasterHawk>;
    using Base::Base;
    abilities::BeastmasterHawkDive Dive() const noexcept { return GetAbility<abilities::BeastmasterHawkDive>(); }
    abilities::BeastmasterHawkInvisibility Invisibility() const noexcept { return GetAbility<abilities::BeastmasterHawkInvisibility>(); }
    abilities::BeastmasterHawkPerch Perch() const noexcept { return GetAbility<abilities::BeastmasterHawkPerch>(); }
};
static_assert(sizeof(BeastmasterHawk) == sizeof(CHero) && __is_trivially_copyable(BeastmasterHawk), "BeastmasterHawk must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
