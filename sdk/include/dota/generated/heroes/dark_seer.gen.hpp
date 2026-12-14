#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero DarkSeer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/dark_seer.gen.hpp"

namespace dota::heroes {

class DarkSeer : public HeroOf<DarkSeer, HeroId::DarkSeer> {
public:
    using Base = HeroOf<DarkSeer, HeroId::DarkSeer>;
    using Base::Base;
    int32_t NormalPunchBuffIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNormalPunchBuffIndex); } // m_nNormalPunchBuffIndex
    abilities::DarkSeerAggrandize Aggrandize() const noexcept { return GetAbility<abilities::DarkSeerAggrandize>(); }
    abilities::DarkSeerHeartOfBattle HeartOfBattle() const noexcept { return GetAbility<abilities::DarkSeerHeartOfBattle>(); }
    abilities::DarkSeerIonShell IonShell() const noexcept { return GetAbility<abilities::DarkSeerIonShell>(); }
    abilities::DarkSeerMentalFortitude MentalFortitude() const noexcept { return GetAbility<abilities::DarkSeerMentalFortitude>(); }
    abilities::DarkSeerNormalPunch NormalPunch() const noexcept { return GetAbility<abilities::DarkSeerNormalPunch>(); }
    abilities::DarkSeerQuickWit QuickWit() const noexcept { return GetAbility<abilities::DarkSeerQuickWit>(); }
    abilities::DarkSeerSurge Surge() const noexcept { return GetAbility<abilities::DarkSeerSurge>(); }
    abilities::DarkSeerVacuum Vacuum() const noexcept { return GetAbility<abilities::DarkSeerVacuum>(); }
    abilities::DarkSeerWallOfReplica WallOfReplica() const noexcept { return GetAbility<abilities::DarkSeerWallOfReplica>(); }
};
static_assert(sizeof(DarkSeer) == sizeof(CHero) && __is_trivially_copyable(DarkSeer), "DarkSeer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
