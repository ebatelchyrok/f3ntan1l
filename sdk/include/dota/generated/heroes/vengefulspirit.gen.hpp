#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Vengefulspirit (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/vengeful_spirit.gen.hpp"

namespace dota::heroes {

class Vengefulspirit : public HeroOf<Vengefulspirit, HeroId::Vengefulspirit> {
public:
    using Base = HeroOf<Vengefulspirit, HeroId::Vengefulspirit>;
    using Base::Base;
    bool ArcanaEquipped() const noexcept { return ReadField<bool>(schema::FieldId::m_bArcanaEquipped); } // m_bArcanaEquipped
    abilities::VengefulspiritCommandAura CommandAura() const noexcept { return GetAbility<abilities::VengefulspiritCommandAura>(); }
    abilities::VengefulspiritMagicMissile MagicMissile() const noexcept { return GetAbility<abilities::VengefulspiritMagicMissile>(); }
    abilities::VengefulspiritNetherSwap NetherSwap() const noexcept { return GetAbility<abilities::VengefulspiritNetherSwap>(); }
    abilities::VengefulspiritRetribution Retribution() const noexcept { return GetAbility<abilities::VengefulspiritRetribution>(); }
    abilities::VengefulspiritSoulStrike SoulStrike() const noexcept { return GetAbility<abilities::VengefulspiritSoulStrike>(); }
    abilities::VengefulspiritWaveOfTerror WaveOfTerror() const noexcept { return GetAbility<abilities::VengefulspiritWaveOfTerror>(); }
};
static_assert(sizeof(Vengefulspirit) == sizeof(CHero) && __is_trivially_copyable(Vengefulspirit), "Vengefulspirit must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
