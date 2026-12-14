#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Disruptor (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/disruptor.gen.hpp"

namespace dota::heroes {

class Disruptor : public HeroOf<Disruptor, HeroId::Disruptor> {
public:
    using Base = HeroOf<Disruptor, HeroId::Disruptor>;
    using Base::Base;
    abilities::DisruptorElectromagneticRepulsion ElectromagneticRepulsion() const noexcept { return GetAbility<abilities::DisruptorElectromagneticRepulsion>(); }
    abilities::DisruptorGlimpse Glimpse() const noexcept { return GetAbility<abilities::DisruptorGlimpse>(); }
    abilities::DisruptorInnateKineticCircle InnateKineticCircle() const noexcept { return GetAbility<abilities::DisruptorInnateKineticCircle>(); }
    abilities::DisruptorKineticFence KineticFence() const noexcept { return GetAbility<abilities::DisruptorKineticFence>(); }
    abilities::DisruptorKineticField KineticField() const noexcept { return GetAbility<abilities::DisruptorKineticField>(); }
    abilities::DisruptorStaticStorm StaticStorm() const noexcept { return GetAbility<abilities::DisruptorStaticStorm>(); }
    abilities::DisruptorThunderStrike ThunderStrike() const noexcept { return GetAbility<abilities::DisruptorThunderStrike>(); }
};
static_assert(sizeof(Disruptor) == sizeof(CHero) && __is_trivially_copyable(Disruptor), "Disruptor must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
