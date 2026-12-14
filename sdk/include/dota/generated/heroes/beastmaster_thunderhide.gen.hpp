#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero BeastmasterThunderhide (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"

namespace dota::heroes {

class BeastmasterThunderhide : public HeroOf<BeastmasterThunderhide, HeroId::BeastmasterThunderhide> {
public:
    using Base = HeroOf<BeastmasterThunderhide, HeroId::BeastmasterThunderhide>;
    using Base::Base;
};
static_assert(sizeof(BeastmasterThunderhide) == sizeof(CHero) && __is_trivially_copyable(BeastmasterThunderhide), "BeastmasterThunderhide must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
