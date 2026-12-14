#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Terrorblade (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/terrorblade.gen.hpp"

namespace dota::heroes {

class Terrorblade : public HeroOf<Terrorblade, HeroId::Terrorblade> {
public:
    using Base = HeroOf<Terrorblade, HeroId::Terrorblade>;
    using Base::Base;
    uintptr_t ResponseCriteria() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_szResponseCriteria); } // m_szResponseCriteria
    uint32_t ArcanaColor() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nArcanaColor); } // m_nArcanaColor
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::TerrorbladeConjureImage ConjureImage() const noexcept { return GetAbility<abilities::TerrorbladeConjureImage>(); }
    abilities::TerrorbladeDarkUnity DarkUnity() const noexcept { return GetAbility<abilities::TerrorbladeDarkUnity>(); }
    abilities::TerrorbladeDemonZeal DemonZeal() const noexcept { return GetAbility<abilities::TerrorbladeDemonZeal>(); }
    abilities::TerrorbladeMetamorphosis Metamorphosis() const noexcept { return GetAbility<abilities::TerrorbladeMetamorphosis>(); }
    abilities::TerrorbladeReflection Reflection() const noexcept { return GetAbility<abilities::TerrorbladeReflection>(); }
    abilities::TerrorbladeSunder Sunder() const noexcept { return GetAbility<abilities::TerrorbladeSunder>(); }
    abilities::TerrorbladeTerrorWave TerrorWave() const noexcept { return GetAbility<abilities::TerrorbladeTerrorWave>(); }
};
static_assert(sizeof(Terrorblade) == sizeof(CHero) && __is_trivially_copyable(Terrorblade), "Terrorblade must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
