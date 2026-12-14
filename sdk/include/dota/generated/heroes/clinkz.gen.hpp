#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Clinkz (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/clinkz.gen.hpp"

namespace dota::heroes {

class Clinkz : public HeroOf<Clinkz, HeroId::Clinkz> {
public:
    using Base = HeroOf<Clinkz, HeroId::Clinkz>;
    using Base::Base;
    abilities::ClinkzBoneAndArrow BoneAndArrow() const noexcept { return GetAbility<abilities::ClinkzBoneAndArrow>(); }
    abilities::ClinkzBurningArmy BurningArmy() const noexcept { return GetAbility<abilities::ClinkzBurningArmy>(); }
    abilities::ClinkzBurningBarrage BurningBarrage() const noexcept { return GetAbility<abilities::ClinkzBurningBarrage>(); }
    abilities::ClinkzDeathPact DeathPact() const noexcept { return GetAbility<abilities::ClinkzDeathPact>(); }
    abilities::ClinkzEmpty1 Empty1() const noexcept { return GetAbility<abilities::ClinkzEmpty1>(); }
    abilities::ClinkzInfernalShred InfernalShred() const noexcept { return GetAbility<abilities::ClinkzInfernalShred>(); }
    abilities::ClinkzScepter Scepter() const noexcept { return GetAbility<abilities::ClinkzScepter>(); }
    abilities::ClinkzSearingArrows SearingArrows() const noexcept { return GetAbility<abilities::ClinkzSearingArrows>(); }
    abilities::ClinkzStrafe Strafe() const noexcept { return GetAbility<abilities::ClinkzStrafe>(); }
    abilities::ClinkzTarBomb TarBomb() const noexcept { return GetAbility<abilities::ClinkzTarBomb>(); }
    abilities::ClinkzWindWalk WindWalk() const noexcept { return GetAbility<abilities::ClinkzWindWalk>(); }
};
static_assert(sizeof(Clinkz) == sizeof(CHero) && __is_trivially_copyable(Clinkz), "Clinkz must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
