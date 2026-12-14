#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero PrimalBeast (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/primal_beast.gen.hpp"

namespace dota::heroes {

class PrimalBeast : public HeroOf<PrimalBeast, HeroId::PrimalBeast> {
public:
    using Base = HeroOf<PrimalBeast, HeroId::PrimalBeast>;
    using Base::Base;
    abilities::PrimalBeastColossal Colossal() const noexcept { return GetAbility<abilities::PrimalBeastColossal>(); }
    abilities::PrimalBeastInnateSlowResistancePerTime InnateSlowResistancePerTime() const noexcept { return GetAbility<abilities::PrimalBeastInnateSlowResistancePerTime>(); }
    abilities::PrimalBeastInnateStatusResistancePerTime InnateStatusResistancePerTime() const noexcept { return GetAbility<abilities::PrimalBeastInnateStatusResistancePerTime>(); }
    abilities::PrimalBeastOnslaught Onslaught() const noexcept { return GetAbility<abilities::PrimalBeastOnslaught>(); }
    abilities::PrimalBeastOnslaughtRelease OnslaughtRelease() const noexcept { return GetAbility<abilities::PrimalBeastOnslaughtRelease>(); }
    abilities::PrimalBeastPulverize Pulverize() const noexcept { return GetAbility<abilities::PrimalBeastPulverize>(); }
    abilities::PrimalBeastRockThrow RockThrow() const noexcept { return GetAbility<abilities::PrimalBeastRockThrow>(); }
    abilities::PrimalBeastTrample Trample() const noexcept { return GetAbility<abilities::PrimalBeastTrample>(); }
    abilities::PrimalBeastUproar Uproar() const noexcept { return GetAbility<abilities::PrimalBeastUproar>(); }
};
static_assert(sizeof(PrimalBeast) == sizeof(CHero) && __is_trivially_copyable(PrimalBeast), "PrimalBeast must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
