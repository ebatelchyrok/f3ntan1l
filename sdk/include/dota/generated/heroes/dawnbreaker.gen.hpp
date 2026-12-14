#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Dawnbreaker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/dawnbreaker.gen.hpp"

namespace dota::heroes {

class Dawnbreaker : public HeroOf<Dawnbreaker, HeroId::Dawnbreaker> {
public:
    using Base = HeroOf<Dawnbreaker, HeroId::Dawnbreaker>;
    using Base::Base;
    int32_t AttackState() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAttackState); } // m_nAttackState
    float LastAttackAnimAdvanceTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastAttackAnimAdvanceTime); } // m_flLastAttackAnimAdvanceTime
    abilities::DawnbreakerBreakOfDawn BreakOfDawn() const noexcept { return GetAbility<abilities::DawnbreakerBreakOfDawn>(); }
    abilities::DawnbreakerCelestialHammer CelestialHammer() const noexcept { return GetAbility<abilities::DawnbreakerCelestialHammer>(); }
    abilities::DawnbreakerConverge Converge() const noexcept { return GetAbility<abilities::DawnbreakerConverge>(); }
    abilities::DawnbreakerFireWreath FireWreath() const noexcept { return GetAbility<abilities::DawnbreakerFireWreath>(); }
    abilities::DawnbreakerLand Land() const noexcept { return GetAbility<abilities::DawnbreakerLand>(); }
    abilities::DawnbreakerLuminosity Luminosity() const noexcept { return GetAbility<abilities::DawnbreakerLuminosity>(); }
    abilities::DawnbreakerSolarGuardian SolarGuardian() const noexcept { return GetAbility<abilities::DawnbreakerSolarGuardian>(); }
    abilities::DawnbreakerUnbreakable Unbreakable() const noexcept { return GetAbility<abilities::DawnbreakerUnbreakable>(); }
};
static_assert(sizeof(Dawnbreaker) == sizeof(CHero) && __is_trivially_copyable(Dawnbreaker), "Dawnbreaker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
