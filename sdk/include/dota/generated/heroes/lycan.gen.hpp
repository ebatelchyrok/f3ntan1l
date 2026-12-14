#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Lycan (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/lycan.gen.hpp"

namespace dota::heroes {

class Lycan : public HeroOf<Lycan, HeroId::Lycan> {
public:
    using Base = HeroOf<Lycan, HeroId::Lycan>;
    using Base::Base;
    abilities::LycanApexPredator ApexPredator() const noexcept { return GetAbility<abilities::LycanApexPredator>(); }
    abilities::LycanFeralImpulse FeralImpulse() const noexcept { return GetAbility<abilities::LycanFeralImpulse>(); }
    abilities::LycanHowl Howl() const noexcept { return GetAbility<abilities::LycanHowl>(); }
    abilities::LycanShapeshift Shapeshift() const noexcept { return GetAbility<abilities::LycanShapeshift>(); }
    abilities::LycanSummonWolves SummonWolves() const noexcept { return GetAbility<abilities::LycanSummonWolves>(); }
    abilities::LycanSummonWolvesCriticalStrike SummonWolvesCriticalStrike() const noexcept { return GetAbility<abilities::LycanSummonWolvesCriticalStrike>(); }
    abilities::LycanSummonWolvesHamstring SummonWolvesHamstring() const noexcept { return GetAbility<abilities::LycanSummonWolvesHamstring>(); }
    abilities::LycanSummonWolvesHightail SummonWolvesHightail() const noexcept { return GetAbility<abilities::LycanSummonWolvesHightail>(); }
    abilities::LycanSummonWolvesInvisibility SummonWolvesInvisibility() const noexcept { return GetAbility<abilities::LycanSummonWolvesInvisibility>(); }
    abilities::LycanWolfBite WolfBite() const noexcept { return GetAbility<abilities::LycanWolfBite>(); }
};
static_assert(sizeof(Lycan) == sizeof(CHero) && __is_trivially_copyable(Lycan), "Lycan must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
