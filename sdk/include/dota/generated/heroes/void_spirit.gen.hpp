#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero VoidSpirit (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/void_spirit.gen.hpp"

namespace dota::heroes {

class VoidSpirit : public HeroOf<VoidSpirit, HeroId::VoidSpirit> {
public:
    using Base = HeroOf<VoidSpirit, HeroId::VoidSpirit>;
    using Base::Base;
    abilities::VoidSpiritAetherRemnant AetherRemnant() const noexcept { return GetAbility<abilities::VoidSpiritAetherRemnant>(); }
    abilities::VoidSpiritAstralStep AstralStep() const noexcept { return GetAbility<abilities::VoidSpiritAstralStep>(); }
    abilities::VoidSpiritDissimilate Dissimilate() const noexcept { return GetAbility<abilities::VoidSpiritDissimilate>(); }
    abilities::VoidSpiritIntrinsicEdge IntrinsicEdge() const noexcept { return GetAbility<abilities::VoidSpiritIntrinsicEdge>(); }
    abilities::VoidSpiritResonantPulse ResonantPulse() const noexcept { return GetAbility<abilities::VoidSpiritResonantPulse>(); }
    abilities::VoidSpiritSymmetry Symmetry() const noexcept { return GetAbility<abilities::VoidSpiritSymmetry>(); }
};
static_assert(sizeof(VoidSpirit) == sizeof(CHero) && __is_trivially_copyable(VoidSpirit), "VoidSpirit must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
