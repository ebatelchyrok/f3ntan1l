#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Hoodwink (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/hoodwink.gen.hpp"

namespace dota::heroes {

class Hoodwink : public HeroOf<Hoodwink, HeroId::Hoodwink> {
public:
    using Base = HeroOf<Hoodwink, HeroId::Hoodwink>;
    using Base::Base;
    abilities::HoodwinkAcornShot AcornShot() const noexcept { return GetAbility<abilities::HoodwinkAcornShot>(); }
    abilities::HoodwinkBushwhack Bushwhack() const noexcept { return GetAbility<abilities::HoodwinkBushwhack>(); }
    abilities::HoodwinkDecoy Decoy() const noexcept { return GetAbility<abilities::HoodwinkDecoy>(); }
    abilities::HoodwinkHuntersBoomerang HuntersBoomerang() const noexcept { return GetAbility<abilities::HoodwinkHuntersBoomerang>(); }
    abilities::HoodwinkMistwoodsWayfarer MistwoodsWayfarer() const noexcept { return GetAbility<abilities::HoodwinkMistwoodsWayfarer>(); }
    abilities::HoodwinkScurry Scurry() const noexcept { return GetAbility<abilities::HoodwinkScurry>(); }
    abilities::HoodwinkSharpshooter Sharpshooter() const noexcept { return GetAbility<abilities::HoodwinkSharpshooter>(); }
    abilities::HoodwinkSharpshooterRelease SharpshooterRelease() const noexcept { return GetAbility<abilities::HoodwinkSharpshooterRelease>(); }
};
static_assert(sizeof(Hoodwink) == sizeof(CHero) && __is_trivially_copyable(Hoodwink), "Hoodwink must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
