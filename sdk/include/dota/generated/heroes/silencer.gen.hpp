#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Silencer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/silencer.gen.hpp"

namespace dota::heroes {

class Silencer : public HeroOf<Silencer, HeroId::Silencer> {
public:
    using Base = HeroOf<Silencer, HeroId::Silencer>;
    using Base::Base;
    abilities::SilencerBrainDrain BrainDrain() const noexcept { return GetAbility<abilities::SilencerBrainDrain>(); }
    abilities::SilencerCurseOfTheSilent CurseOfTheSilent() const noexcept { return GetAbility<abilities::SilencerCurseOfTheSilent>(); }
    abilities::SilencerGlaivesOfWisdom GlaivesOfWisdom() const noexcept { return GetAbility<abilities::SilencerGlaivesOfWisdom>(); }
    abilities::SilencerGlobalSilence GlobalSilence() const noexcept { return GetAbility<abilities::SilencerGlobalSilence>(); }
    abilities::SilencerIrrepressible Irrepressible() const noexcept { return GetAbility<abilities::SilencerIrrepressible>(); }
    abilities::SilencerLastWord LastWord() const noexcept { return GetAbility<abilities::SilencerLastWord>(); }
};
static_assert(sizeof(Silencer) == sizeof(CHero) && __is_trivially_copyable(Silencer), "Silencer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
