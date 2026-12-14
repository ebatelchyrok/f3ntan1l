#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Bane (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/bane.gen.hpp"

namespace dota::heroes {

class Bane : public HeroOf<Bane, HeroId::Bane> {
public:
    using Base = HeroOf<Bane, HeroId::Bane>;
    using Base::Base;
    abilities::BaneBrainSap BrainSap() const noexcept { return GetAbility<abilities::BaneBrainSap>(); }
    abilities::BaneEnfeeble Enfeeble() const noexcept { return GetAbility<abilities::BaneEnfeeble>(); }
    abilities::BaneFiendsGrip FiendsGrip() const noexcept { return GetAbility<abilities::BaneFiendsGrip>(); }
    abilities::BaneIchorOfNyctasha IchorOfNyctasha() const noexcept { return GetAbility<abilities::BaneIchorOfNyctasha>(); }
    abilities::BaneNightmare Nightmare() const noexcept { return GetAbility<abilities::BaneNightmare>(); }
    abilities::BaneNightmareEnd NightmareEnd() const noexcept { return GetAbility<abilities::BaneNightmareEnd>(); }
};
static_assert(sizeof(Bane) == sizeof(CHero) && __is_trivially_copyable(Bane), "Bane must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
