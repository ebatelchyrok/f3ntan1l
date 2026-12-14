#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Lina (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/lina.gen.hpp"

namespace dota::heroes {

class Lina : public HeroOf<Lina, HeroId::Lina> {
public:
    using Base = HeroOf<Lina, HeroId::Lina>;
    using Base::Base;
    abilities::LinaDragonSlave DragonSlave() const noexcept { return GetAbility<abilities::LinaDragonSlave>(); }
    abilities::LinaFierySoul FierySoul() const noexcept { return GetAbility<abilities::LinaFierySoul>(); }
    abilities::LinaFlameCloak FlameCloak() const noexcept { return GetAbility<abilities::LinaFlameCloak>(); }
    abilities::LinaLagunaBlade LagunaBlade() const noexcept { return GetAbility<abilities::LinaLagunaBlade>(); }
    abilities::LinaLightStrikeArray LightStrikeArray() const noexcept { return GetAbility<abilities::LinaLightStrikeArray>(); }
    abilities::LinaSlowBurn SlowBurn() const noexcept { return GetAbility<abilities::LinaSlowBurn>(); }
};
static_assert(sizeof(Lina) == sizeof(CHero) && __is_trivially_copyable(Lina), "Lina must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
