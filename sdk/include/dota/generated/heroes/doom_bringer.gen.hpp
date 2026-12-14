#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero DoomBringer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/doom_bringer.gen.hpp"

namespace dota::heroes {

class DoomBringer : public HeroOf<DoomBringer, HeroId::DoomBringer> {
public:
    using Base = HeroOf<DoomBringer, HeroId::DoomBringer>;
    using Base::Base;
    abilities::DoomBringerDevilsBargain DevilsBargain() const noexcept { return GetAbility<abilities::DoomBringerDevilsBargain>(); }
    abilities::DoomBringerDevour Devour() const noexcept { return GetAbility<abilities::DoomBringerDevour>(); }
    abilities::DoomBringerDoom Doom() const noexcept { return GetAbility<abilities::DoomBringerDoom>(); }
    abilities::DoomBringerEmpty1 Empty1() const noexcept { return GetAbility<abilities::DoomBringerEmpty1>(); }
    abilities::DoomBringerEmpty2 Empty2() const noexcept { return GetAbility<abilities::DoomBringerEmpty2>(); }
    abilities::DoomBringerInfernalBlade InfernalBlade() const noexcept { return GetAbility<abilities::DoomBringerInfernalBlade>(); }
    abilities::DoomBringerLvlPain LvlPain() const noexcept { return GetAbility<abilities::DoomBringerLvlPain>(); }
    abilities::DoomBringerScorchedEarth ScorchedEarth() const noexcept { return GetAbility<abilities::DoomBringerScorchedEarth>(); }
};
static_assert(sizeof(DoomBringer) == sizeof(CHero) && __is_trivially_copyable(DoomBringer), "DoomBringer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
