#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Jakiro (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/jakiro.gen.hpp"

namespace dota::heroes {

class Jakiro : public HeroOf<Jakiro, HeroId::Jakiro> {
public:
    using Base = HeroOf<Jakiro, HeroId::Jakiro>;
    using Base::Base;
    abilities::JakiroDoubleTrouble DoubleTrouble() const noexcept { return GetAbility<abilities::JakiroDoubleTrouble>(); }
    abilities::JakiroDualBreath DualBreath() const noexcept { return GetAbility<abilities::JakiroDualBreath>(); }
    abilities::JakiroIcePath IcePath() const noexcept { return GetAbility<abilities::JakiroIcePath>(); }
    abilities::JakiroLiquidFire LiquidFire() const noexcept { return GetAbility<abilities::JakiroLiquidFire>(); }
    abilities::JakiroLiquidIce LiquidIce() const noexcept { return GetAbility<abilities::JakiroLiquidIce>(); }
    abilities::JakiroMacropyre Macropyre() const noexcept { return GetAbility<abilities::JakiroMacropyre>(); }
};
static_assert(sizeof(Jakiro) == sizeof(CHero) && __is_trivially_copyable(Jakiro), "Jakiro must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
