#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero DrowRanger (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/drow_ranger.gen.hpp"

namespace dota::heroes {

class DrowRanger : public HeroOf<DrowRanger, HeroId::DrowRanger> {
public:
    using Base = HeroOf<DrowRanger, HeroId::DrowRanger>;
    using Base::Base;
    abilities::DrowRangerCreepRally CreepRally() const noexcept { return GetAbility<abilities::DrowRangerCreepRally>(); }
    abilities::DrowRangerFrostArrows FrostArrows() const noexcept { return GetAbility<abilities::DrowRangerFrostArrows>(); }
    abilities::DrowRangerGlacier Glacier() const noexcept { return GetAbility<abilities::DrowRangerGlacier>(); }
    abilities::DrowRangerMarksmanship Marksmanship() const noexcept { return GetAbility<abilities::DrowRangerMarksmanship>(); }
    abilities::DrowRangerMultishot Multishot() const noexcept { return GetAbility<abilities::DrowRangerMultishot>(); }
    abilities::DrowRangerSilence Silence() const noexcept { return GetAbility<abilities::DrowRangerSilence>(); }
    abilities::DrowRangerTrueshot Trueshot() const noexcept { return GetAbility<abilities::DrowRangerTrueshot>(); }
    abilities::DrowRangerVantagePoint VantagePoint() const noexcept { return GetAbility<abilities::DrowRangerVantagePoint>(); }
    abilities::DrowRangerWaveOfSilence WaveOfSilence() const noexcept { return GetAbility<abilities::DrowRangerWaveOfSilence>(); }
};
static_assert(sizeof(DrowRanger) == sizeof(CHero) && __is_trivially_copyable(DrowRanger), "DrowRanger must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
