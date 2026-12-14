#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero OgreMagi (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/ogre_magi.gen.hpp"

namespace dota::heroes {

class OgreMagi : public HeroOf<OgreMagi, HeroId::OgreMagi> {
public:
    using Base = HeroOf<OgreMagi, HeroId::OgreMagi>;
    using Base::Base;
    abilities::OgreMagiBloodlust Bloodlust() const noexcept { return GetAbility<abilities::OgreMagiBloodlust>(); }
    abilities::OgreMagiDumbLuck DumbLuck() const noexcept { return GetAbility<abilities::OgreMagiDumbLuck>(); }
    abilities::OgreMagiFireblast Fireblast() const noexcept { return GetAbility<abilities::OgreMagiFireblast>(); }
    abilities::OgreMagiFrostArmor FrostArmor() const noexcept { return GetAbility<abilities::OgreMagiFrostArmor>(); }
    abilities::OgreMagiIgnite Ignite() const noexcept { return GetAbility<abilities::OgreMagiIgnite>(); }
    abilities::OgreMagiMulticast Multicast() const noexcept { return GetAbility<abilities::OgreMagiMulticast>(); }
    abilities::OgreMagiSmash Smash() const noexcept { return GetAbility<abilities::OgreMagiSmash>(); }
    abilities::OgreMagiUnrefinedFireblast UnrefinedFireblast() const noexcept { return GetAbility<abilities::OgreMagiUnrefinedFireblast>(); }
};
static_assert(sizeof(OgreMagi) == sizeof(CHero) && __is_trivially_copyable(OgreMagi), "OgreMagi must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
