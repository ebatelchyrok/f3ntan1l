#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero BeastmasterBeasts (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"

namespace dota::heroes {

class BeastmasterBeasts : public HeroOf<BeastmasterBeasts, HeroId::BeastmasterBeasts> {
public:
    using Base = HeroOf<BeastmasterBeasts, HeroId::BeastmasterBeasts>;
    using Base::Base;
};
static_assert(sizeof(BeastmasterBeasts) == sizeof(CHero) && __is_trivially_copyable(BeastmasterBeasts), "BeastmasterBeasts must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
