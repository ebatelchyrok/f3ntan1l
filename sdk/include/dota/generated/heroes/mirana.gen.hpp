#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Mirana (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/mirana.gen.hpp"

namespace dota::heroes {

class Mirana : public HeroOf<Mirana, HeroId::Mirana> {
public:
    using Base = HeroOf<Mirana, HeroId::Mirana>;
    using Base::Base;
    abilities::MiranaArrow Arrow() const noexcept { return GetAbility<abilities::MiranaArrow>(); }
    abilities::MiranaInvis Invis() const noexcept { return GetAbility<abilities::MiranaInvis>(); }
    abilities::MiranaLeap Leap() const noexcept { return GetAbility<abilities::MiranaLeap>(); }
    abilities::MiranaSelemenesFaithful SelemenesFaithful() const noexcept { return GetAbility<abilities::MiranaSelemenesFaithful>(); }
    abilities::MiranaSolarFlare SolarFlare() const noexcept { return GetAbility<abilities::MiranaSolarFlare>(); }
    abilities::MiranaStarfall Starfall() const noexcept { return GetAbility<abilities::MiranaStarfall>(); }
};
static_assert(sizeof(Mirana) == sizeof(CHero) && __is_trivially_copyable(Mirana), "Mirana must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
