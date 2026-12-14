#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Weaver (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/weaver.gen.hpp"

namespace dota::heroes {

class Weaver : public HeroOf<Weaver, HeroId::Weaver> {
public:
    using Base = HeroOf<Weaver, HeroId::Weaver>;
    using Base::Base;
    abilities::WeaverGeminateAttack GeminateAttack() const noexcept { return GetAbility<abilities::WeaverGeminateAttack>(); }
    abilities::WeaverRewoven Rewoven() const noexcept { return GetAbility<abilities::WeaverRewoven>(); }
    abilities::WeaverShukuchi Shukuchi() const noexcept { return GetAbility<abilities::WeaverShukuchi>(); }
    abilities::WeaverTheSwarm TheSwarm() const noexcept { return GetAbility<abilities::WeaverTheSwarm>(); }
    abilities::WeaverTimeLapse TimeLapse() const noexcept { return GetAbility<abilities::WeaverTimeLapse>(); }
};
static_assert(sizeof(Weaver) == sizeof(CHero) && __is_trivially_copyable(Weaver), "Weaver must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
