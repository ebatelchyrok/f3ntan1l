#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Zuus (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/zuus.gen.hpp"

namespace dota::heroes {

class Zuus : public HeroOf<Zuus, HeroId::Zuus> {
public:
    using Base = HeroOf<Zuus, HeroId::Zuus>;
    using Base::Base;
    abilities::ZuusArcLightning ArcLightning() const noexcept { return GetAbility<abilities::ZuusArcLightning>(); }
    abilities::ZuusCloud Cloud() const noexcept { return GetAbility<abilities::ZuusCloud>(); }
    abilities::ZuusHeavenlyJump HeavenlyJump() const noexcept { return GetAbility<abilities::ZuusHeavenlyJump>(); }
    abilities::ZuusLightningBolt LightningBolt() const noexcept { return GetAbility<abilities::ZuusLightningBolt>(); }
    abilities::ZuusLightningHands LightningHands() const noexcept { return GetAbility<abilities::ZuusLightningHands>(); }
    abilities::ZuusStaticField StaticField() const noexcept { return GetAbility<abilities::ZuusStaticField>(); }
    abilities::ZuusThundergodsWrath ThundergodsWrath() const noexcept { return GetAbility<abilities::ZuusThundergodsWrath>(); }
};
static_assert(sizeof(Zuus) == sizeof(CHero) && __is_trivially_copyable(Zuus), "Zuus must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
