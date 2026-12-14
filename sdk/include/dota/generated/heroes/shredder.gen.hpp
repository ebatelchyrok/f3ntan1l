#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Shredder (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/shredder.gen.hpp"

namespace dota::heroes {

class Shredder : public HeroOf<Shredder, HeroId::Shredder> {
public:
    using Base = HeroOf<Shredder, HeroId::Shredder>;
    using Base::Base;
    abilities::ShredderChakram Chakram() const noexcept { return GetAbility<abilities::ShredderChakram>(); }
    abilities::ShredderChakram2 Chakram2() const noexcept { return GetAbility<abilities::ShredderChakram2>(); }
    abilities::ShredderExposureTherapy ExposureTherapy() const noexcept { return GetAbility<abilities::ShredderExposureTherapy>(); }
    abilities::ShredderFlamethrower Flamethrower() const noexcept { return GetAbility<abilities::ShredderFlamethrower>(); }
    abilities::ShredderReactiveArmor ReactiveArmor() const noexcept { return GetAbility<abilities::ShredderReactiveArmor>(); }
    abilities::ShredderReturnChakram ReturnChakram() const noexcept { return GetAbility<abilities::ShredderReturnChakram>(); }
    abilities::ShredderReturnChakram2 ReturnChakram2() const noexcept { return GetAbility<abilities::ShredderReturnChakram2>(); }
    abilities::ShredderTimberChain TimberChain() const noexcept { return GetAbility<abilities::ShredderTimberChain>(); }
    abilities::ShredderTwistedChakram TwistedChakram() const noexcept { return GetAbility<abilities::ShredderTwistedChakram>(); }
    abilities::ShredderWhirlingDeath WhirlingDeath() const noexcept { return GetAbility<abilities::ShredderWhirlingDeath>(); }
};
static_assert(sizeof(Shredder) == sizeof(CHero) && __is_trivially_copyable(Shredder), "Shredder must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
