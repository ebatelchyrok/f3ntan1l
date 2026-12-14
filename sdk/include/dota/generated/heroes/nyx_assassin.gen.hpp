#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero NyxAssassin (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/nyx_assassin.gen.hpp"

namespace dota::heroes {

class NyxAssassin : public HeroOf<NyxAssassin, HeroId::NyxAssassin> {
public:
    using Base = HeroOf<NyxAssassin, HeroId::NyxAssassin>;
    using Base::Base;
    abilities::NyxAssassinBurrow Burrow() const noexcept { return GetAbility<abilities::NyxAssassinBurrow>(); }
    abilities::NyxAssassinImpale Impale() const noexcept { return GetAbility<abilities::NyxAssassinImpale>(); }
    abilities::NyxAssassinInnateManaBurn InnateManaBurn() const noexcept { return GetAbility<abilities::NyxAssassinInnateManaBurn>(); }
    abilities::NyxAssassinJolt Jolt() const noexcept { return GetAbility<abilities::NyxAssassinJolt>(); }
    abilities::NyxAssassinManaBurn ManaBurn() const noexcept { return GetAbility<abilities::NyxAssassinManaBurn>(); }
    abilities::NyxAssassinNyxthSense NyxthSense() const noexcept { return GetAbility<abilities::NyxAssassinNyxthSense>(); }
    abilities::NyxAssassinSpikedCarapace SpikedCarapace() const noexcept { return GetAbility<abilities::NyxAssassinSpikedCarapace>(); }
    abilities::NyxAssassinUnburrow Unburrow() const noexcept { return GetAbility<abilities::NyxAssassinUnburrow>(); }
    abilities::NyxAssassinVendetta Vendetta() const noexcept { return GetAbility<abilities::NyxAssassinVendetta>(); }
};
static_assert(sizeof(NyxAssassin) == sizeof(CHero) && __is_trivially_copyable(NyxAssassin), "NyxAssassin must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
