#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero ShadowShaman (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/shadow_shaman.gen.hpp"

namespace dota::heroes {

class ShadowShaman : public HeroOf<ShadowShaman, HeroId::ShadowShaman> {
public:
    using Base = HeroOf<ShadowShaman, HeroId::ShadowShaman>;
    using Base::Base;
    abilities::ShadowShamanEtherShock EtherShock() const noexcept { return GetAbility<abilities::ShadowShamanEtherShock>(); }
    abilities::ShadowShamanFowlPlay FowlPlay() const noexcept { return GetAbility<abilities::ShadowShamanFowlPlay>(); }
    abilities::ShadowShamanInnatePigletPole InnatePigletPole() const noexcept { return GetAbility<abilities::ShadowShamanInnatePigletPole>(); }
    abilities::ShadowShamanInnateSnakeJar InnateSnakeJar() const noexcept { return GetAbility<abilities::ShadowShamanInnateSnakeJar>(); }
    abilities::ShadowShamanMassSerpentWard MassSerpentWard() const noexcept { return GetAbility<abilities::ShadowShamanMassSerpentWard>(); }
    abilities::ShadowShamanSerpentine Serpentine() const noexcept { return GetAbility<abilities::ShadowShamanSerpentine>(); }
    abilities::ShadowShamanShackles Shackles() const noexcept { return GetAbility<abilities::ShadowShamanShackles>(); }
    abilities::ShadowShamanVoodoo Voodoo() const noexcept { return GetAbility<abilities::ShadowShamanVoodoo>(); }
};
static_assert(sizeof(ShadowShaman) == sizeof(CHero) && __is_trivially_copyable(ShadowShaman), "ShadowShaman must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
