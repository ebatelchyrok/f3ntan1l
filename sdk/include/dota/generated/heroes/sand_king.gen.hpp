#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero SandKing (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/sand_king.gen.hpp"

namespace dota::heroes {

class SandKing : public HeroOf<SandKing, HeroId::SandKing> {
public:
    using Base = HeroOf<SandKing, HeroId::SandKing>;
    using Base::Base;
    abilities::SandkingBurrowstrike Burrowstrike() const noexcept { return GetAbility<abilities::SandkingBurrowstrike>(); }
    abilities::SandkingCausticFinale CausticFinale() const noexcept { return GetAbility<abilities::SandkingCausticFinale>(); }
    abilities::SandkingEpicenter Epicenter() const noexcept { return GetAbility<abilities::SandkingEpicenter>(); }
    abilities::SandkingInnateCausticImpediment InnateCausticImpediment() const noexcept { return GetAbility<abilities::SandkingInnateCausticImpediment>(); }
    abilities::SandkingInnateCausticVolatility InnateCausticVolatility() const noexcept { return GetAbility<abilities::SandkingInnateCausticVolatility>(); }
    abilities::SandkingSandStorm SandStorm() const noexcept { return GetAbility<abilities::SandkingSandStorm>(); }
    abilities::SandkingScorpionStrike ScorpionStrike() const noexcept { return GetAbility<abilities::SandkingScorpionStrike>(); }
};
static_assert(sizeof(SandKing) == sizeof(CHero) && __is_trivially_copyable(SandKing), "SandKing must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
