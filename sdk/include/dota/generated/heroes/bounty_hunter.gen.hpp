#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero BountyHunter (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/bounty_hunter.gen.hpp"

namespace dota::heroes {

class BountyHunter : public HeroOf<BountyHunter, HeroId::BountyHunter> {
public:
    using Base = HeroOf<BountyHunter, HeroId::BountyHunter>;
    using Base::Base;
    abilities::BountyHunterBigGameHunter BigGameHunter() const noexcept { return GetAbility<abilities::BountyHunterBigGameHunter>(); }
    abilities::BountyHunterCutpurse Cutpurse() const noexcept { return GetAbility<abilities::BountyHunterCutpurse>(); }
    abilities::BountyHunterJinada Jinada() const noexcept { return GetAbility<abilities::BountyHunterJinada>(); }
    abilities::BountyHunterLookout Lookout() const noexcept { return GetAbility<abilities::BountyHunterLookout>(); }
    abilities::BountyHunterShurikenToss ShurikenToss() const noexcept { return GetAbility<abilities::BountyHunterShurikenToss>(); }
    abilities::BountyHunterTrack Track() const noexcept { return GetAbility<abilities::BountyHunterTrack>(); }
    abilities::BountyHunterWindWalk WindWalk() const noexcept { return GetAbility<abilities::BountyHunterWindWalk>(); }
    abilities::BountyHunterWindWalkAlly WindWalkAlly() const noexcept { return GetAbility<abilities::BountyHunterWindWalkAlly>(); }
};
static_assert(sizeof(BountyHunter) == sizeof(CHero) && __is_trivially_copyable(BountyHunter), "BountyHunter must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
