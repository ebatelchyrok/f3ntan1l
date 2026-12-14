#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Axe (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/axe.gen.hpp"

namespace dota::heroes {

class Axe : public HeroOf<Axe, HeroId::Axe> {
public:
    using Base = HeroOf<Axe, HeroId::Axe>;
    using Base::Base;
    abilities::AxeBattleHunger BattleHunger() const noexcept { return GetAbility<abilities::AxeBattleHunger>(); }
    abilities::AxeBerserkersCall BerserkersCall() const noexcept { return GetAbility<abilities::AxeBerserkersCall>(); }
    abilities::AxeCoatOfBlood CoatOfBlood() const noexcept { return GetAbility<abilities::AxeCoatOfBlood>(); }
    abilities::AxeCounterHelix CounterHelix() const noexcept { return GetAbility<abilities::AxeCounterHelix>(); }
    abilities::AxeCullingBlade CullingBlade() const noexcept { return GetAbility<abilities::AxeCullingBlade>(); }
    abilities::AxeOneManArmy OneManArmy() const noexcept { return GetAbility<abilities::AxeOneManArmy>(); }
};
static_assert(sizeof(Axe) == sizeof(CHero) && __is_trivially_copyable(Axe), "Axe must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
