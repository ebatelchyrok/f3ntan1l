#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Venomancer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/venomancer.gen.hpp"

namespace dota::heroes {

class Venomancer : public HeroOf<Venomancer, HeroId::Venomancer> {
public:
    using Base = HeroOf<Venomancer, HeroId::Venomancer>;
    using Base::Base;
    abilities::VenomancerAreaPoison AreaPoison() const noexcept { return GetAbility<abilities::VenomancerAreaPoison>(); }
    abilities::VenomancerLatentPoison LatentPoison() const noexcept { return GetAbility<abilities::VenomancerLatentPoison>(); }
    abilities::VenomancerNoxiousPlague NoxiousPlague() const noexcept { return GetAbility<abilities::VenomancerNoxiousPlague>(); }
    abilities::VenomancerPlagueWard PlagueWard() const noexcept { return GetAbility<abilities::VenomancerPlagueWard>(); }
    abilities::VenomancerPoisonNova PoisonNova() const noexcept { return GetAbility<abilities::VenomancerPoisonNova>(); }
    abilities::VenomancerPoisonSting PoisonSting() const noexcept { return GetAbility<abilities::VenomancerPoisonSting>(); }
    abilities::VenomancerSepsis Sepsis() const noexcept { return GetAbility<abilities::VenomancerSepsis>(); }
    abilities::VenomancerVenomousGale VenomousGale() const noexcept { return GetAbility<abilities::VenomancerVenomousGale>(); }
};
static_assert(sizeof(Venomancer) == sizeof(CHero) && __is_trivially_copyable(Venomancer), "Venomancer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
