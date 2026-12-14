#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Lion (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/lion.gen.hpp"

namespace dota::heroes {

class Lion : public HeroOf<Lion, HeroId::Lion> {
public:
    using Base = HeroOf<Lion, HeroId::Lion>;
    using Base::Base;
    uint32_t FingerPrestigeKills() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unFingerPrestigeKills); } // m_unFingerPrestigeKills
    abilities::LionFingerOfDeath FingerOfDeath() const noexcept { return GetAbility<abilities::LionFingerOfDeath>(); }
    abilities::LionImpale Impale() const noexcept { return GetAbility<abilities::LionImpale>(); }
    abilities::LionManaDrain ManaDrain() const noexcept { return GetAbility<abilities::LionManaDrain>(); }
    abilities::LionToHellAndBack ToHellAndBack() const noexcept { return GetAbility<abilities::LionToHellAndBack>(); }
    abilities::LionVoodoo Voodoo() const noexcept { return GetAbility<abilities::LionVoodoo>(); }
};
static_assert(sizeof(Lion) == sizeof(CHero) && __is_trivially_copyable(Lion), "Lion must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
