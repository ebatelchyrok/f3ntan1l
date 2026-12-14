#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Tidehunter (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/tidehunter.gen.hpp"

namespace dota::heroes {

class Tidehunter : public HeroOf<Tidehunter, HeroId::Tidehunter> {
public:
    using Base = HeroOf<Tidehunter, HeroId::Tidehunter>;
    using Base::Base;
    abilities::TidehunterAnchorSmash AnchorSmash() const noexcept { return GetAbility<abilities::TidehunterAnchorSmash>(); }
    abilities::TidehunterArmOfTheDeep ArmOfTheDeep() const noexcept { return GetAbility<abilities::TidehunterArmOfTheDeep>(); }
    abilities::TidehunterBlubber Blubber() const noexcept { return GetAbility<abilities::TidehunterBlubber>(); }
    abilities::TidehunterDeadInTheWater DeadInTheWater() const noexcept { return GetAbility<abilities::TidehunterDeadInTheWater>(); }
    abilities::TidehunterGush Gush() const noexcept { return GetAbility<abilities::TidehunterGush>(); }
    abilities::TidehunterKrakenShell KrakenShell() const noexcept { return GetAbility<abilities::TidehunterKrakenShell>(); }
    abilities::TidehunterKrillEater KrillEater() const noexcept { return GetAbility<abilities::TidehunterKrillEater>(); }
    abilities::TidehunterRavage Ravage() const noexcept { return GetAbility<abilities::TidehunterRavage>(); }
};
static_assert(sizeof(Tidehunter) == sizeof(CHero) && __is_trivially_copyable(Tidehunter), "Tidehunter must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
