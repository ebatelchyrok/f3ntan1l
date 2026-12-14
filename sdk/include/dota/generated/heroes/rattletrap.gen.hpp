#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Rattletrap (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/rattletrap.gen.hpp"

namespace dota::heroes {

class Rattletrap : public HeroOf<Rattletrap, HeroId::Rattletrap> {
public:
    using Base = HeroOf<Rattletrap, HeroId::Rattletrap>;
    using Base::Base;
    abilities::RattletrapArmorPower ArmorPower() const noexcept { return GetAbility<abilities::RattletrapArmorPower>(); }
    abilities::RattletrapBatteryAssault BatteryAssault() const noexcept { return GetAbility<abilities::RattletrapBatteryAssault>(); }
    abilities::RattletrapHookshot Hookshot() const noexcept { return GetAbility<abilities::RattletrapHookshot>(); }
    abilities::RattletrapJetpack Jetpack() const noexcept { return GetAbility<abilities::RattletrapJetpack>(); }
    abilities::RattletrapOverclocking Overclocking() const noexcept { return GetAbility<abilities::RattletrapOverclocking>(); }
    abilities::RattletrapPowerCogs PowerCogs() const noexcept { return GetAbility<abilities::RattletrapPowerCogs>(); }
    abilities::RattletrapRocketFlare RocketFlare() const noexcept { return GetAbility<abilities::RattletrapRocketFlare>(); }
};
static_assert(sizeof(Rattletrap) == sizeof(CHero) && __is_trivially_copyable(Rattletrap), "Rattletrap must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
