#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Enigma (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/enigma.gen.hpp"

namespace dota::heroes {

class Enigma : public HeroOf<Enigma, HeroId::Enigma> {
public:
    using Base = HeroOf<Enigma, HeroId::Enigma>;
    using Base::Base;
    abilities::EnigmaBlackHole BlackHole() const noexcept { return GetAbility<abilities::EnigmaBlackHole>(); }
    abilities::EnigmaDemonicConversion DemonicConversion() const noexcept { return GetAbility<abilities::EnigmaDemonicConversion>(); }
    abilities::EnigmaEventHorizon EventHorizon() const noexcept { return GetAbility<abilities::EnigmaEventHorizon>(); }
    abilities::EnigmaGravityWell GravityWell() const noexcept { return GetAbility<abilities::EnigmaGravityWell>(); }
    abilities::EnigmaMalefice Malefice() const noexcept { return GetAbility<abilities::EnigmaMalefice>(); }
    abilities::EnigmaMidnightPulse MidnightPulse() const noexcept { return GetAbility<abilities::EnigmaMidnightPulse>(); }
    abilities::EnigmaSplittingImage SplittingImage() const noexcept { return GetAbility<abilities::EnigmaSplittingImage>(); }
};
static_assert(sizeof(Enigma) == sizeof(CHero) && __is_trivially_copyable(Enigma), "Enigma must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
