#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Gyrocopter (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/gyrocopter.gen.hpp"

namespace dota::heroes {

class Gyrocopter : public HeroOf<Gyrocopter, HeroId::Gyrocopter> {
public:
    using Base = HeroOf<Gyrocopter, HeroId::Gyrocopter>;
    using Base::Base;
    abilities::GyrocopterCallDown CallDown() const noexcept { return GetAbility<abilities::GyrocopterCallDown>(); }
    abilities::GyrocopterChopShop ChopShop() const noexcept { return GetAbility<abilities::GyrocopterChopShop>(); }
    abilities::GyrocopterFlakCannon FlakCannon() const noexcept { return GetAbility<abilities::GyrocopterFlakCannon>(); }
    abilities::GyrocopterHomingMissile HomingMissile() const noexcept { return GetAbility<abilities::GyrocopterHomingMissile>(); }
    abilities::GyrocopterLockOn LockOn() const noexcept { return GetAbility<abilities::GyrocopterLockOn>(); }
    abilities::GyrocopterRocketBarrage RocketBarrage() const noexcept { return GetAbility<abilities::GyrocopterRocketBarrage>(); }
};
static_assert(sizeof(Gyrocopter) == sizeof(CHero) && __is_trivially_copyable(Gyrocopter), "Gyrocopter must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
