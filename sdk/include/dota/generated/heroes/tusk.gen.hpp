#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Tusk (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/tusk.gen.hpp"

namespace dota::heroes {

class Tusk : public HeroOf<Tusk, HeroId::Tusk> {
public:
    using Base = HeroOf<Tusk, HeroId::Tusk>;
    using Base::Base;
    abilities::TuskBitterChill BitterChill() const noexcept { return GetAbility<abilities::TuskBitterChill>(); }
    abilities::TuskDrinkingBuddies DrinkingBuddies() const noexcept { return GetAbility<abilities::TuskDrinkingBuddies>(); }
    abilities::TuskFrozenSigil FrozenSigil() const noexcept { return GetAbility<abilities::TuskFrozenSigil>(); }
    abilities::TuskIceShards IceShards() const noexcept { return GetAbility<abilities::TuskIceShards>(); }
    abilities::TuskIceShardsStop IceShardsStop() const noexcept { return GetAbility<abilities::TuskIceShardsStop>(); }
    abilities::TuskLaunchSnowball LaunchSnowball() const noexcept { return GetAbility<abilities::TuskLaunchSnowball>(); }
    abilities::TuskSnowball Snowball() const noexcept { return GetAbility<abilities::TuskSnowball>(); }
    abilities::TuskTagTeam TagTeam() const noexcept { return GetAbility<abilities::TuskTagTeam>(); }
    abilities::TuskWalrusKick WalrusKick() const noexcept { return GetAbility<abilities::TuskWalrusKick>(); }
    abilities::TuskWalrusPunch WalrusPunch() const noexcept { return GetAbility<abilities::TuskWalrusPunch>(); }
};
static_assert(sizeof(Tusk) == sizeof(CHero) && __is_trivially_copyable(Tusk), "Tusk must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
