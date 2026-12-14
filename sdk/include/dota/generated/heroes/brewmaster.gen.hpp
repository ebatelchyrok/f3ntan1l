#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Brewmaster (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/brewmaster.gen.hpp"

namespace dota::heroes {

class Brewmaster : public HeroOf<Brewmaster, HeroId::Brewmaster> {
public:
    using Base = HeroOf<Brewmaster, HeroId::Brewmaster>;
    using Base::Base;
    abilities::BrewmasterCinderBrew CinderBrew() const noexcept { return GetAbility<abilities::BrewmasterCinderBrew>(); }
    abilities::BrewmasterDrunkenBrawler DrunkenBrawler() const noexcept { return GetAbility<abilities::BrewmasterDrunkenBrawler>(); }
    abilities::BrewmasterDrunkenHaze DrunkenHaze() const noexcept { return GetAbility<abilities::BrewmasterDrunkenHaze>(); }
    abilities::BrewmasterEarthHurlBoulder EarthHurlBoulder() const noexcept { return GetAbility<abilities::BrewmasterEarthHurlBoulder>(); }
    abilities::BrewmasterEarthPulverize EarthPulverize() const noexcept { return GetAbility<abilities::BrewmasterEarthPulverize>(); }
    abilities::BrewmasterEarthSpellImmunity EarthSpellImmunity() const noexcept { return GetAbility<abilities::BrewmasterEarthSpellImmunity>(); }
    abilities::BrewmasterFirePermanentImmolation FirePermanentImmolation() const noexcept { return GetAbility<abilities::BrewmasterFirePermanentImmolation>(); }
    abilities::BrewmasterFirePhase FirePhase() const noexcept { return GetAbility<abilities::BrewmasterFirePhase>(); }
    abilities::BrewmasterLiquidCourage LiquidCourage() const noexcept { return GetAbility<abilities::BrewmasterLiquidCourage>(); }
    abilities::BrewmasterPrimalCompanion PrimalCompanion() const noexcept { return GetAbility<abilities::BrewmasterPrimalCompanion>(); }
    abilities::BrewmasterPrimalSplit PrimalSplit() const noexcept { return GetAbility<abilities::BrewmasterPrimalSplit>(); }
    abilities::BrewmasterPrimalSplitCancel PrimalSplitCancel() const noexcept { return GetAbility<abilities::BrewmasterPrimalSplitCancel>(); }
    abilities::BrewmasterStormCyclone StormCyclone() const noexcept { return GetAbility<abilities::BrewmasterStormCyclone>(); }
    abilities::BrewmasterStormDispelMagic StormDispelMagic() const noexcept { return GetAbility<abilities::BrewmasterStormDispelMagic>(); }
    abilities::BrewmasterStormWindWalk StormWindWalk() const noexcept { return GetAbility<abilities::BrewmasterStormWindWalk>(); }
    abilities::BrewmasterThunderClap ThunderClap() const noexcept { return GetAbility<abilities::BrewmasterThunderClap>(); }
    abilities::BrewmasterVoidAstralPull VoidAstralPull() const noexcept { return GetAbility<abilities::BrewmasterVoidAstralPull>(); }
    abilities::BrewmasterVoidAstralPulse VoidAstralPulse() const noexcept { return GetAbility<abilities::BrewmasterVoidAstralPulse>(); }
};
static_assert(sizeof(Brewmaster) == sizeof(CHero) && __is_trivially_copyable(Brewmaster), "Brewmaster must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
