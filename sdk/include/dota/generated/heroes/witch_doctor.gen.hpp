#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero WitchDoctor (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/witch_doctor.gen.hpp"

namespace dota::heroes {

class WitchDoctor : public HeroOf<WitchDoctor, HeroId::WitchDoctor> {
public:
    using Base = HeroOf<WitchDoctor, HeroId::WitchDoctor>;
    using Base::Base;
    abilities::WitchDoctorDeathWard DeathWard() const noexcept { return GetAbility<abilities::WitchDoctorDeathWard>(); }
    abilities::WitchDoctorGrisGris GrisGris() const noexcept { return GetAbility<abilities::WitchDoctorGrisGris>(); }
    abilities::WitchDoctorInnateMaledictHealReduction InnateMaledictHealReduction() const noexcept { return GetAbility<abilities::WitchDoctorInnateMaledictHealReduction>(); }
    abilities::WitchDoctorMaledict Maledict() const noexcept { return GetAbility<abilities::WitchDoctorMaledict>(); }
    abilities::WitchDoctorParalyzingCask ParalyzingCask() const noexcept { return GetAbility<abilities::WitchDoctorParalyzingCask>(); }
    abilities::WitchDoctorVoodooRestoration VoodooRestoration() const noexcept { return GetAbility<abilities::WitchDoctorVoodooRestoration>(); }
    abilities::WitchDoctorVoodooSwitcheroo VoodooSwitcheroo() const noexcept { return GetAbility<abilities::WitchDoctorVoodooSwitcheroo>(); }
};
static_assert(sizeof(WitchDoctor) == sizeof(CHero) && __is_trivially_copyable(WitchDoctor), "WitchDoctor must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
