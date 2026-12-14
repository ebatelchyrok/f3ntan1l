#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Mars (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/mars.gen.hpp"

namespace dota::heroes {

class Mars : public HeroOf<Mars, HeroId::Mars> {
public:
    using Base = HeroOf<Mars, HeroId::Mars>;
    using Base::Base;
    abilities::MarsArenaOfBlood ArenaOfBlood() const noexcept { return GetAbility<abilities::MarsArenaOfBlood>(); }
    abilities::MarsBulwark Bulwark() const noexcept { return GetAbility<abilities::MarsBulwark>(); }
    abilities::MarsDauntless Dauntless() const noexcept { return GetAbility<abilities::MarsDauntless>(); }
    abilities::MarsGodsRebuke GodsRebuke() const noexcept { return GetAbility<abilities::MarsGodsRebuke>(); }
    abilities::MarsSpear Spear() const noexcept { return GetAbility<abilities::MarsSpear>(); }
};
static_assert(sizeof(Mars) == sizeof(CHero) && __is_trivially_copyable(Mars), "Mars must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
