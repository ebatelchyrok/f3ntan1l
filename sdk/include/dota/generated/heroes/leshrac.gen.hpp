#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Leshrac (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/leshrac.gen.hpp"

namespace dota::heroes {

class Leshrac : public HeroOf<Leshrac, HeroId::Leshrac> {
public:
    using Base = HeroOf<Leshrac, HeroId::Leshrac>;
    using Base::Base;
    abilities::LeshracChronopticNourishment ChronopticNourishment() const noexcept { return GetAbility<abilities::LeshracChronopticNourishment>(); }
    abilities::LeshracDefilement Defilement() const noexcept { return GetAbility<abilities::LeshracDefilement>(); }
    abilities::LeshracDiabolicEdict DiabolicEdict() const noexcept { return GetAbility<abilities::LeshracDiabolicEdict>(); }
    abilities::LeshracGreaterLightningStorm GreaterLightningStorm() const noexcept { return GetAbility<abilities::LeshracGreaterLightningStorm>(); }
    abilities::LeshracLightningStorm LightningStorm() const noexcept { return GetAbility<abilities::LeshracLightningStorm>(); }
    abilities::LeshracPulseNova PulseNova() const noexcept { return GetAbility<abilities::LeshracPulseNova>(); }
    abilities::LeshracSplitEarth SplitEarth() const noexcept { return GetAbility<abilities::LeshracSplitEarth>(); }
};
static_assert(sizeof(Leshrac) == sizeof(CHero) && __is_trivially_copyable(Leshrac), "Leshrac must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
