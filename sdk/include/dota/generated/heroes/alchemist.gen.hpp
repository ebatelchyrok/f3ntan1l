#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Alchemist (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/alchemist.gen.hpp"

namespace dota::heroes {

class Alchemist : public HeroOf<Alchemist, HeroId::Alchemist> {
public:
    using Base = HeroOf<Alchemist, HeroId::Alchemist>;
    using Base::Base;
    abilities::AlchemistAcidSpray AcidSpray() const noexcept { return GetAbility<abilities::AlchemistAcidSpray>(); }
    abilities::AlchemistBerserkPotion BerserkPotion() const noexcept { return GetAbility<abilities::AlchemistBerserkPotion>(); }
    abilities::AlchemistChemicalRage ChemicalRage() const noexcept { return GetAbility<abilities::AlchemistChemicalRage>(); }
    abilities::AlchemistCorrosiveWeaponry CorrosiveWeaponry() const noexcept { return GetAbility<abilities::AlchemistCorrosiveWeaponry>(); }
    abilities::AlchemistGoblinsGreed GoblinsGreed() const noexcept { return GetAbility<abilities::AlchemistGoblinsGreed>(); }
    abilities::AlchemistUnstableConcoction UnstableConcoction() const noexcept { return GetAbility<abilities::AlchemistUnstableConcoction>(); }
    abilities::AlchemistUnstableConcoctionThrow UnstableConcoctionThrow() const noexcept { return GetAbility<abilities::AlchemistUnstableConcoctionThrow>(); }
};
static_assert(sizeof(Alchemist) == sizeof(CHero) && __is_trivially_copyable(Alchemist), "Alchemist must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
