#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Grimstroke (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/grimstroke.gen.hpp"

namespace dota::heroes {

class Grimstroke : public HeroOf<Grimstroke, HeroId::Grimstroke> {
public:
    using Base = HeroOf<Grimstroke, HeroId::Grimstroke>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::GrimstrokeDarkArtistry DarkArtistry() const noexcept { return GetAbility<abilities::GrimstrokeDarkArtistry>(); }
    abilities::GrimstrokeDarkPortrait DarkPortrait() const noexcept { return GetAbility<abilities::GrimstrokeDarkPortrait>(); }
    abilities::GrimstrokeInkCreature InkCreature() const noexcept { return GetAbility<abilities::GrimstrokeInkCreature>(); }
    abilities::GrimstrokeInkOver InkOver() const noexcept { return GetAbility<abilities::GrimstrokeInkOver>(); }
    abilities::GrimstrokeInkTrail InkTrail() const noexcept { return GetAbility<abilities::GrimstrokeInkTrail>(); }
    abilities::GrimstrokeReturn Return() const noexcept { return GetAbility<abilities::GrimstrokeReturn>(); }
    abilities::GrimstrokeSoulChain SoulChain() const noexcept { return GetAbility<abilities::GrimstrokeSoulChain>(); }
    abilities::GrimstrokeSpiritWalk SpiritWalk() const noexcept { return GetAbility<abilities::GrimstrokeSpiritWalk>(); }
};
static_assert(sizeof(Grimstroke) == sizeof(CHero) && __is_trivially_copyable(Grimstroke), "Grimstroke must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
