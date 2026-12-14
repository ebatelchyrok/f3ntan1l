#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Queenofpain (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/queen_of_pain.gen.hpp"

namespace dota::heroes {

class Queenofpain : public HeroOf<Queenofpain, HeroId::Queenofpain> {
public:
    using Base = HeroOf<Queenofpain, HeroId::Queenofpain>;
    using Base::Base;
    abilities::QueenofpainBlink Blink() const noexcept { return GetAbility<abilities::QueenofpainBlink>(); }
    abilities::QueenofpainBondage Bondage() const noexcept { return GetAbility<abilities::QueenofpainBondage>(); }
    abilities::QueenofpainMasochist Masochist() const noexcept { return GetAbility<abilities::QueenofpainMasochist>(); }
    abilities::QueenofpainScreamOfPain ScreamOfPain() const noexcept { return GetAbility<abilities::QueenofpainScreamOfPain>(); }
    abilities::QueenofpainShadowStrike ShadowStrike() const noexcept { return GetAbility<abilities::QueenofpainShadowStrike>(); }
    abilities::QueenofpainSonicWave SonicWave() const noexcept { return GetAbility<abilities::QueenofpainSonicWave>(); }
    abilities::QueenofpainSuccubus Succubus() const noexcept { return GetAbility<abilities::QueenofpainSuccubus>(); }
};
static_assert(sizeof(Queenofpain) == sizeof(CHero) && __is_trivially_copyable(Queenofpain), "Queenofpain must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
