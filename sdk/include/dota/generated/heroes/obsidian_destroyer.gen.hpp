#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero ObsidianDestroyer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/obsidian_destroyer.gen.hpp"

namespace dota::heroes {

class ObsidianDestroyer : public HeroOf<ObsidianDestroyer, HeroId::ObsidianDestroyer> {
public:
    using Base = HeroOf<ObsidianDestroyer, HeroId::ObsidianDestroyer>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::ObsidianDestroyerArcaneOrb ArcaneOrb() const noexcept { return GetAbility<abilities::ObsidianDestroyerArcaneOrb>(); }
    abilities::ObsidianDestroyerAstralImprisonment AstralImprisonment() const noexcept { return GetAbility<abilities::ObsidianDestroyerAstralImprisonment>(); }
    abilities::ObsidianDestroyerEquilibrium Equilibrium() const noexcept { return GetAbility<abilities::ObsidianDestroyerEquilibrium>(); }
    abilities::ObsidianDestroyerEssenceAura EssenceAura() const noexcept { return GetAbility<abilities::ObsidianDestroyerEssenceAura>(); }
    abilities::ObsidianDestroyerOminousDiscernment OminousDiscernment() const noexcept { return GetAbility<abilities::ObsidianDestroyerOminousDiscernment>(); }
    abilities::ObsidianDestroyerSanityEclipse SanityEclipse() const noexcept { return GetAbility<abilities::ObsidianDestroyerSanityEclipse>(); }
};
static_assert(sizeof(ObsidianDestroyer) == sizeof(CHero) && __is_trivially_copyable(ObsidianDestroyer), "ObsidianDestroyer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
