#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero DarkWillow (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/dark_willow.gen.hpp"

namespace dota::heroes {

class DarkWillow : public HeroOf<DarkWillow, HeroId::DarkWillow> {
public:
    using Base = HeroOf<DarkWillow, HeroId::DarkWillow>;
    using Base::Base;
    abilities::DarkWillowBedlam Bedlam() const noexcept { return GetAbility<abilities::DarkWillowBedlam>(); }
    abilities::DarkWillowBrambleMaze BrambleMaze() const noexcept { return GetAbility<abilities::DarkWillowBrambleMaze>(); }
    abilities::DarkWillowCursedCrown CursedCrown() const noexcept { return GetAbility<abilities::DarkWillowCursedCrown>(); }
    abilities::DarkWillowPixieDust PixieDust() const noexcept { return GetAbility<abilities::DarkWillowPixieDust>(); }
    abilities::DarkWillowShadowRealm ShadowRealm() const noexcept { return GetAbility<abilities::DarkWillowShadowRealm>(); }
    abilities::DarkWillowTerrorize Terrorize() const noexcept { return GetAbility<abilities::DarkWillowTerrorize>(); }
};
static_assert(sizeof(DarkWillow) == sizeof(CHero) && __is_trivially_copyable(DarkWillow), "DarkWillow must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
