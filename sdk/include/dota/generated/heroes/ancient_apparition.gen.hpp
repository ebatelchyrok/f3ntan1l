#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero AncientApparition (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/ancient_apparition.gen.hpp"

namespace dota::heroes {

class AncientApparition : public HeroOf<AncientApparition, HeroId::AncientApparition> {
public:
    using Base = HeroOf<AncientApparition, HeroId::AncientApparition>;
    using Base::Base;
    abilities::AncientApparitionChillingTouch ChillingTouch() const noexcept { return GetAbility<abilities::AncientApparitionChillingTouch>(); }
    abilities::AncientApparitionColdFeet ColdFeet() const noexcept { return GetAbility<abilities::AncientApparitionColdFeet>(); }
    abilities::AncientApparitionDeathRime DeathRime() const noexcept { return GetAbility<abilities::AncientApparitionDeathRime>(); }
    abilities::AncientApparitionIceAge IceAge() const noexcept { return GetAbility<abilities::AncientApparitionIceAge>(); }
    abilities::AncientApparitionIceBlast IceBlast() const noexcept { return GetAbility<abilities::AncientApparitionIceBlast>(); }
    abilities::AncientApparitionIceBlastRelease IceBlastRelease() const noexcept { return GetAbility<abilities::AncientApparitionIceBlastRelease>(); }
    abilities::AncientApparitionIceVortex IceVortex() const noexcept { return GetAbility<abilities::AncientApparitionIceVortex>(); }
};
static_assert(sizeof(AncientApparition) == sizeof(CHero) && __is_trivially_copyable(AncientApparition), "AncientApparition must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
