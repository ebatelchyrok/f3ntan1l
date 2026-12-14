#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Magnataur (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/magnataur.gen.hpp"

namespace dota::heroes {

class Magnataur : public HeroOf<Magnataur, HeroId::Magnataur> {
public:
    using Base = HeroOf<Magnataur, HeroId::Magnataur>;
    using Base::Base;
    abilities::MagnataurEmpower Empower() const noexcept { return GetAbility<abilities::MagnataurEmpower>(); }
    abilities::MagnataurGreaterShockwave GreaterShockwave() const noexcept { return GetAbility<abilities::MagnataurGreaterShockwave>(); }
    abilities::MagnataurHornToss HornToss() const noexcept { return GetAbility<abilities::MagnataurHornToss>(); }
    abilities::MagnataurReversePolarity ReversePolarity() const noexcept { return GetAbility<abilities::MagnataurReversePolarity>(); }
    abilities::MagnataurShockwave Shockwave() const noexcept { return GetAbility<abilities::MagnataurShockwave>(); }
    abilities::MagnataurSkewer Skewer() const noexcept { return GetAbility<abilities::MagnataurSkewer>(); }
    abilities::MagnataurSolidCore SolidCore() const noexcept { return GetAbility<abilities::MagnataurSolidCore>(); }
    abilities::MagnusMagneticHorn MagnusMagneticHorn() const noexcept { return GetAbility<abilities::MagnusMagneticHorn>(); }
    abilities::MagnusStrengthOfJoelrak MagnusStrengthOfJoelrak() const noexcept { return GetAbility<abilities::MagnusStrengthOfJoelrak>(); }
};

} // namespace dota::heroes
