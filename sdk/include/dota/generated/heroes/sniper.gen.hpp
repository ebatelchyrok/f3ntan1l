#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Sniper (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/sniper.gen.hpp"

namespace dota::heroes {

class Sniper : public HeroOf<Sniper, HeroId::Sniper> {
public:
    using Base = HeroOf<Sniper, HeroId::Sniper>;
    using Base::Base;
    abilities::SniperAssassinate Assassinate() const noexcept { return GetAbility<abilities::SniperAssassinate>(); }
    abilities::SniperConcussiveGrenade ConcussiveGrenade() const noexcept { return GetAbility<abilities::SniperConcussiveGrenade>(); }
    abilities::SniperHeadshot Headshot() const noexcept { return GetAbility<abilities::SniperHeadshot>(); }
    abilities::SniperKeenScope KeenScope() const noexcept { return GetAbility<abilities::SniperKeenScope>(); }
    abilities::SniperShrapnel Shrapnel() const noexcept { return GetAbility<abilities::SniperShrapnel>(); }
    abilities::SniperTakeAim TakeAim() const noexcept { return GetAbility<abilities::SniperTakeAim>(); }
};
static_assert(sizeof(Sniper) == sizeof(CHero) && __is_trivially_copyable(Sniper), "Sniper must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
