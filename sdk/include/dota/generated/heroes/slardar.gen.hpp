#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Slardar (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/slardar.gen.hpp"

namespace dota::heroes {

class Slardar : public HeroOf<Slardar, HeroId::Slardar> {
public:
    using Base = HeroOf<Slardar, HeroId::Slardar>;
    using Base::Base;
    abilities::SlardarAmplifyDamage AmplifyDamage() const noexcept { return GetAbility<abilities::SlardarAmplifyDamage>(); }
    abilities::SlardarBash Bash() const noexcept { return GetAbility<abilities::SlardarBash>(); }
    abilities::SlardarScepter Scepter() const noexcept { return GetAbility<abilities::SlardarScepter>(); }
    abilities::SlardarSeabornSentinel SeabornSentinel() const noexcept { return GetAbility<abilities::SlardarSeabornSentinel>(); }
    abilities::SlardarSlithereenCrush SlithereenCrush() const noexcept { return GetAbility<abilities::SlardarSlithereenCrush>(); }
    abilities::SlardarSprint Sprint() const noexcept { return GetAbility<abilities::SlardarSprint>(); }
};
static_assert(sizeof(Slardar) == sizeof(CHero) && __is_trivially_copyable(Slardar), "Slardar must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
