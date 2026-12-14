#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Viper (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/viper.gen.hpp"

namespace dota::heroes {

class Viper : public HeroOf<Viper, HeroId::Viper> {
public:
    using Base = HeroOf<Viper, HeroId::Viper>;
    using Base::Base;
    abilities::ViperCorrosiveSkin CorrosiveSkin() const noexcept { return GetAbility<abilities::ViperCorrosiveSkin>(); }
    abilities::ViperInnateCorrosiveSkinVile InnateCorrosiveSkinVile() const noexcept { return GetAbility<abilities::ViperInnateCorrosiveSkinVile>(); }
    abilities::ViperInnateCorrosiveSkinVirulent InnateCorrosiveSkinVirulent() const noexcept { return GetAbility<abilities::ViperInnateCorrosiveSkinVirulent>(); }
    abilities::ViperNethertoxin Nethertoxin() const noexcept { return GetAbility<abilities::ViperNethertoxin>(); }
    abilities::ViperNoseDive NoseDive() const noexcept { return GetAbility<abilities::ViperNoseDive>(); }
    abilities::ViperPoisonAttack PoisonAttack() const noexcept { return GetAbility<abilities::ViperPoisonAttack>(); }
    abilities::ViperPredator Predator() const noexcept { return GetAbility<abilities::ViperPredator>(); }
    abilities::ViperViperStrike ViperStrike() const noexcept { return GetAbility<abilities::ViperViperStrike>(); }
};
static_assert(sizeof(Viper) == sizeof(CHero) && __is_trivially_copyable(Viper), "Viper must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
