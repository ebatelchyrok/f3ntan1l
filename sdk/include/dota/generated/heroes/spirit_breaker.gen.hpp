#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero SpiritBreaker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/spirit_breaker.gen.hpp"

namespace dota::heroes {

class SpiritBreaker : public HeroOf<SpiritBreaker, HeroId::SpiritBreaker> {
public:
    using Base = HeroOf<SpiritBreaker, HeroId::SpiritBreaker>;
    using Base::Base;
    abilities::SpiritBreakerBulldoze Bulldoze() const noexcept { return GetAbility<abilities::SpiritBreakerBulldoze>(); }
    abilities::SpiritBreakerChargeOfDarkness ChargeOfDarkness() const noexcept { return GetAbility<abilities::SpiritBreakerChargeOfDarkness>(); }
    abilities::SpiritBreakerEmpoweringHaste EmpoweringHaste() const noexcept { return GetAbility<abilities::SpiritBreakerEmpoweringHaste>(); }
    abilities::SpiritBreakerGreaterBash GreaterBash() const noexcept { return GetAbility<abilities::SpiritBreakerGreaterBash>(); }
    abilities::SpiritBreakerHerdMentality HerdMentality() const noexcept { return GetAbility<abilities::SpiritBreakerHerdMentality>(); }
    abilities::SpiritBreakerKnockbackAmp KnockbackAmp() const noexcept { return GetAbility<abilities::SpiritBreakerKnockbackAmp>(); }
    abilities::SpiritBreakerNetherStrike NetherStrike() const noexcept { return GetAbility<abilities::SpiritBreakerNetherStrike>(); }
    abilities::SpiritBreakerPlanarPocket PlanarPocket() const noexcept { return GetAbility<abilities::SpiritBreakerPlanarPocket>(); }
};
static_assert(sizeof(SpiritBreaker) == sizeof(CHero) && __is_trivially_copyable(SpiritBreaker), "SpiritBreaker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
