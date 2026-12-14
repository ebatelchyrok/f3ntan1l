#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Beastmaster (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/beastmaster.gen.hpp"

namespace dota::heroes {

class Beastmaster : public HeroOf<Beastmaster, HeroId::Beastmaster> {
public:
    using Base = HeroOf<Beastmaster, HeroId::Beastmaster>;
    using Base::Base;
    abilities::BeastmasterCallOfTheWild CallOfTheWild() const noexcept { return GetAbility<abilities::BeastmasterCallOfTheWild>(); }
    abilities::BeastmasterCallOfTheWildBoar CallOfTheWildBoar() const noexcept { return GetAbility<abilities::BeastmasterCallOfTheWildBoar>(); }
    abilities::BeastmasterCallOfTheWildHawk CallOfTheWildHawk() const noexcept { return GetAbility<abilities::BeastmasterCallOfTheWildHawk>(); }
    abilities::BeastmasterCallOfTheWildHawkAttack CallOfTheWildHawkAttack() const noexcept { return GetAbility<abilities::BeastmasterCallOfTheWildHawkAttack>(); }
    abilities::BeastmasterDrumsOfSlom DrumsOfSlom() const noexcept { return GetAbility<abilities::BeastmasterDrumsOfSlom>(); }
    abilities::BeastmasterInnerBeast InnerBeast() const noexcept { return GetAbility<abilities::BeastmasterInnerBeast>(); }
    abilities::BeastmasterMarkOfTheBeast MarkOfTheBeast() const noexcept { return GetAbility<abilities::BeastmasterMarkOfTheBeast>(); }
    abilities::BeastmasterPrimalRoar PrimalRoar() const noexcept { return GetAbility<abilities::BeastmasterPrimalRoar>(); }
    abilities::BeastmasterRugged Rugged() const noexcept { return GetAbility<abilities::BeastmasterRugged>(); }
    abilities::BeastmasterWildAxes WildAxes() const noexcept { return GetAbility<abilities::BeastmasterWildAxes>(); }
};
static_assert(sizeof(Beastmaster) == sizeof(CHero) && __is_trivially_copyable(Beastmaster), "Beastmaster must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
