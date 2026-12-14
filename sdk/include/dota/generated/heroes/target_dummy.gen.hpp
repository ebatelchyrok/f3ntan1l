#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero TargetDummy (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"

namespace dota::heroes {

class TargetDummy : public HeroOf<TargetDummy, HeroId::TargetDummy> {
public:
    using Base = HeroOf<TargetDummy, HeroId::TargetDummy>;
    using Base::Base;
};
static_assert(sizeof(TargetDummy) == sizeof(CHero) && __is_trivially_copyable(TargetDummy), "TargetDummy must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
