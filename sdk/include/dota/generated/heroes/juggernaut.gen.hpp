#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Juggernaut (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/juggernaut.gen.hpp"

namespace dota::heroes {

class Juggernaut : public HeroOf<Juggernaut, HeroId::Juggernaut> {
public:
    using Base = HeroOf<Juggernaut, HeroId::Juggernaut>;
    using Base::Base;
    uint32_t OmniKills() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unOmniKills); } // m_unOmniKills
    abilities::JuggernautBladeDance BladeDance() const noexcept { return GetAbility<abilities::JuggernautBladeDance>(); }
    abilities::JuggernautBladeFury BladeFury() const noexcept { return GetAbility<abilities::JuggernautBladeFury>(); }
    abilities::JuggernautBladeform Bladeform() const noexcept { return GetAbility<abilities::JuggernautBladeform>(); }
    abilities::JuggernautDuelist Duelist() const noexcept { return GetAbility<abilities::JuggernautDuelist>(); }
    abilities::JuggernautHealingWard HealingWard() const noexcept { return GetAbility<abilities::JuggernautHealingWard>(); }
    abilities::JuggernautInnateMaskCritLifesteal InnateMaskCritLifesteal() const noexcept { return GetAbility<abilities::JuggernautInnateMaskCritLifesteal>(); }
    abilities::JuggernautInnateMaskSpinCrit InnateMaskSpinCrit() const noexcept { return GetAbility<abilities::JuggernautInnateMaskSpinCrit>(); }
    abilities::JuggernautOmniSlash OmniSlash() const noexcept { return GetAbility<abilities::JuggernautOmniSlash>(); }
    abilities::JuggernautSwiftSlash SwiftSlash() const noexcept { return GetAbility<abilities::JuggernautSwiftSlash>(); }
};
static_assert(sizeof(Juggernaut) == sizeof(CHero) && __is_trivially_copyable(Juggernaut), "Juggernaut must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
