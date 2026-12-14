#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Snapfire (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/snapfire.gen.hpp"

namespace dota::heroes {

class Snapfire : public HeroOf<Snapfire, HeroId::Snapfire> {
public:
    using Base = HeroOf<Snapfire, HeroId::Snapfire>;
    using Base::Base;
    abilities::SnapfireBoomstick Boomstick() const noexcept { return GetAbility<abilities::SnapfireBoomstick>(); }
    abilities::SnapfireBuckshot Buckshot() const noexcept { return GetAbility<abilities::SnapfireBuckshot>(); }
    abilities::SnapfireFiresnapCookie FiresnapCookie() const noexcept { return GetAbility<abilities::SnapfireFiresnapCookie>(); }
    abilities::SnapfireGobbleUp GobbleUp() const noexcept { return GetAbility<abilities::SnapfireGobbleUp>(); }
    abilities::SnapfireLilShredder LilShredder() const noexcept { return GetAbility<abilities::SnapfireLilShredder>(); }
    abilities::SnapfireMortimerKisses MortimerKisses() const noexcept { return GetAbility<abilities::SnapfireMortimerKisses>(); }
    abilities::SnapfireScatterblast Scatterblast() const noexcept { return GetAbility<abilities::SnapfireScatterblast>(); }
    abilities::SnapfireSpitCreep SpitCreep() const noexcept { return GetAbility<abilities::SnapfireSpitCreep>(); }
};
static_assert(sizeof(Snapfire) == sizeof(CHero) && __is_trivially_copyable(Snapfire), "Snapfire must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
