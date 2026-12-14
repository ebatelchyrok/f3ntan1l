#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Undying (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/undying.gen.hpp"

namespace dota::heroes {

class Undying : public HeroOf<Undying, HeroId::Undying> {
public:
    using Base = HeroOf<Undying, HeroId::Undying>;
    using Base::Base;
    abilities::UndyingCeaselessDirge CeaselessDirge() const noexcept { return GetAbility<abilities::UndyingCeaselessDirge>(); }
    abilities::UndyingDecay Decay() const noexcept { return GetAbility<abilities::UndyingDecay>(); }
    abilities::UndyingFleshGolem FleshGolem() const noexcept { return GetAbility<abilities::UndyingFleshGolem>(); }
    abilities::UndyingSoulRip SoulRip() const noexcept { return GetAbility<abilities::UndyingSoulRip>(); }
    abilities::UndyingTombstone Tombstone() const noexcept { return GetAbility<abilities::UndyingTombstone>(); }
    abilities::UndyingTombstoneGrab TombstoneGrab() const noexcept { return GetAbility<abilities::UndyingTombstoneGrab>(); }
    abilities::UndyingTombstoneUnitGrab TombstoneUnitGrab() const noexcept { return GetAbility<abilities::UndyingTombstoneUnitGrab>(); }
    abilities::UndyingTombstoneZombieAura TombstoneZombieAura() const noexcept { return GetAbility<abilities::UndyingTombstoneZombieAura>(); }
    abilities::UndyingTombstoneZombieDeathstrike TombstoneZombieDeathstrike() const noexcept { return GetAbility<abilities::UndyingTombstoneZombieDeathstrike>(); }
    abilities::UndyingZombieMaster ZombieMaster() const noexcept { return GetAbility<abilities::UndyingZombieMaster>(); }
};
static_assert(sizeof(Undying) == sizeof(CHero) && __is_trivially_copyable(Undying), "Undying must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
