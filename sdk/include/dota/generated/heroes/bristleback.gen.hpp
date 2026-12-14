#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Bristleback (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/bristleback.gen.hpp"

namespace dota::heroes {

class Bristleback : public HeroOf<Bristleback, HeroId::Bristleback> {
public:
    using Base = HeroOf<Bristleback, HeroId::Bristleback>;
    using Base::Base;
    abilities::BristlebackBristleback Ability_Bristleback() const noexcept { return GetAbility<abilities::BristlebackBristleback>(); }
    abilities::BristlebackHairball Hairball() const noexcept { return GetAbility<abilities::BristlebackHairball>(); }
    abilities::BristlebackQuillSpray QuillSpray() const noexcept { return GetAbility<abilities::BristlebackQuillSpray>(); }
    abilities::BristlebackViscousNasalGoo ViscousNasalGoo() const noexcept { return GetAbility<abilities::BristlebackViscousNasalGoo>(); }
    abilities::BristlebackWarpath Warpath() const noexcept { return GetAbility<abilities::BristlebackWarpath>(); }
};
static_assert(sizeof(Bristleback) == sizeof(CHero) && __is_trivially_copyable(Bristleback), "Bristleback must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
