#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Riki (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/riki.gen.hpp"

namespace dota::heroes {

class Riki : public HeroOf<Riki, HeroId::Riki> {
public:
    using Base = HeroOf<Riki, HeroId::Riki>;
    using Base::Base;
    abilities::RikiBackstab Backstab() const noexcept { return GetAbility<abilities::RikiBackstab>(); }
    abilities::RikiBlinkStrike BlinkStrike() const noexcept { return GetAbility<abilities::RikiBlinkStrike>(); }
    abilities::RikiInnateBackstab InnateBackstab() const noexcept { return GetAbility<abilities::RikiInnateBackstab>(); }
    abilities::RikiPermanentInvisibility PermanentInvisibility() const noexcept { return GetAbility<abilities::RikiPermanentInvisibility>(); }
    abilities::RikiPoisonDart PoisonDart() const noexcept { return GetAbility<abilities::RikiPoisonDart>(); }
    abilities::RikiSmokeScreen SmokeScreen() const noexcept { return GetAbility<abilities::RikiSmokeScreen>(); }
    abilities::RikiTricksOfTheTrade TricksOfTheTrade() const noexcept { return GetAbility<abilities::RikiTricksOfTheTrade>(); }
};
static_assert(sizeof(Riki) == sizeof(CHero) && __is_trivially_copyable(Riki), "Riki must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
