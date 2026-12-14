#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Treant (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/treant.gen.hpp"

namespace dota::heroes {

class Treant : public HeroOf<Treant, HeroId::Treant> {
public:
    using Base = HeroOf<Treant, HeroId::Treant>;
    using Base::Base;
    abilities::TreantEyesInTheForest EyesInTheForest() const noexcept { return GetAbility<abilities::TreantEyesInTheForest>(); }
    abilities::TreantInnateAttackDamage InnateAttackDamage() const noexcept { return GetAbility<abilities::TreantInnateAttackDamage>(); }
    abilities::TreantLeechSeed LeechSeed() const noexcept { return GetAbility<abilities::TreantLeechSeed>(); }
    abilities::TreantLifebombExplode LifebombExplode() const noexcept { return GetAbility<abilities::TreantLifebombExplode>(); }
    abilities::TreantLivingArmor LivingArmor() const noexcept { return GetAbility<abilities::TreantLivingArmor>(); }
    abilities::TreantNaturesGrasp NaturesGrasp() const noexcept { return GetAbility<abilities::TreantNaturesGrasp>(); }
    abilities::TreantNaturesGuise NaturesGuise() const noexcept { return GetAbility<abilities::TreantNaturesGuise>(); }
    abilities::TreantOvergrowth Overgrowth() const noexcept { return GetAbility<abilities::TreantOvergrowth>(); }
};
static_assert(sizeof(Treant) == sizeof(CHero) && __is_trivially_copyable(Treant), "Treant must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
