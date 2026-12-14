#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Broodmother (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/broodmother.gen.hpp"

namespace dota::heroes {

class Broodmother : public HeroOf<Broodmother, HeroId::Broodmother> {
public:
    using Base = HeroOf<Broodmother, HeroId::Broodmother>;
    using Base::Base;
    abilities::BroodmotherIncapacitatingBite IncapacitatingBite() const noexcept { return GetAbility<abilities::BroodmotherIncapacitatingBite>(); }
    abilities::BroodmotherInsatiableHunger InsatiableHunger() const noexcept { return GetAbility<abilities::BroodmotherInsatiableHunger>(); }
    abilities::BroodmotherPoisonSting PoisonSting() const noexcept { return GetAbility<abilities::BroodmotherPoisonSting>(); }
    abilities::BroodmotherSilkenBola SilkenBola() const noexcept { return GetAbility<abilities::BroodmotherSilkenBola>(); }
    abilities::BroodmotherSpawnSpiderite SpawnSpiderite() const noexcept { return GetAbility<abilities::BroodmotherSpawnSpiderite>(); }
    abilities::BroodmotherSpawnSpiderlings SpawnSpiderlings() const noexcept { return GetAbility<abilities::BroodmotherSpawnSpiderlings>(); }
    abilities::BroodmotherSpidersMilk SpidersMilk() const noexcept { return GetAbility<abilities::BroodmotherSpidersMilk>(); }
    abilities::BroodmotherSpinWeb SpinWeb() const noexcept { return GetAbility<abilities::BroodmotherSpinWeb>(); }
    abilities::BroodmotherSpinWebDestroy SpinWebDestroy() const noexcept { return GetAbility<abilities::BroodmotherSpinWebDestroy>(); }
    abilities::BroodmotherStickySnare StickySnare() const noexcept { return GetAbility<abilities::BroodmotherStickySnare>(); }
};
static_assert(sizeof(Broodmother) == sizeof(CHero) && __is_trivially_copyable(Broodmother), "Broodmother must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
