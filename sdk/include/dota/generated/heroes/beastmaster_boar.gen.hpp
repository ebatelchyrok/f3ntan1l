#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero BeastmasterBoar (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/beastmaster_boar.gen.hpp"

namespace dota::heroes {

class BeastmasterBoar : public HeroOf<BeastmasterBoar, HeroId::BeastmasterBoar> {
public:
    using Base = HeroOf<BeastmasterBoar, HeroId::BeastmasterBoar>;
    using Base::Base;
    abilities::BeastmasterBoarPoison Poison() const noexcept { return GetAbility<abilities::BeastmasterBoarPoison>(); }
};
static_assert(sizeof(BeastmasterBoar) == sizeof(CHero) && __is_trivially_copyable(BeastmasterBoar), "BeastmasterBoar must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
