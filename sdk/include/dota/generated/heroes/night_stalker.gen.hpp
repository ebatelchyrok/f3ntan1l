#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero NightStalker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/night_stalker.gen.hpp"

namespace dota::heroes {

class NightStalker : public HeroOf<NightStalker, HeroId::NightStalker> {
public:
    using Base = HeroOf<NightStalker, HeroId::NightStalker>;
    using Base::Base;
    abilities::NightStalkerCripplingFear CripplingFear() const noexcept { return GetAbility<abilities::NightStalkerCripplingFear>(); }
    abilities::NightStalkerDarkness Darkness() const noexcept { return GetAbility<abilities::NightStalkerDarkness>(); }
    abilities::NightStalkerHeartOfDarkness HeartOfDarkness() const noexcept { return GetAbility<abilities::NightStalkerHeartOfDarkness>(); }
    abilities::NightStalkerHunterInTheNight HunterInTheNight() const noexcept { return GetAbility<abilities::NightStalkerHunterInTheNight>(); }
    abilities::NightStalkerNightReign NightReign() const noexcept { return GetAbility<abilities::NightStalkerNightReign>(); }
    abilities::NightStalkerVoid Void() const noexcept { return GetAbility<abilities::NightStalkerVoid>(); }
};
static_assert(sizeof(NightStalker) == sizeof(CHero) && __is_trivially_copyable(NightStalker), "NightStalker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
