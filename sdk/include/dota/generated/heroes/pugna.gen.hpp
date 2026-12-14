#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Pugna (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/pugna.gen.hpp"

namespace dota::heroes {

class Pugna : public HeroOf<Pugna, HeroId::Pugna> {
public:
    using Base = HeroOf<Pugna, HeroId::Pugna>;
    using Base::Base;
    int32_t AimAngle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAimAngle); } // m_nAimAngle
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
    abilities::PugnaDecrepify Decrepify() const noexcept { return GetAbility<abilities::PugnaDecrepify>(); }
    abilities::PugnaLifeDrain LifeDrain() const noexcept { return GetAbility<abilities::PugnaLifeDrain>(); }
    abilities::PugnaNetherBlast NetherBlast() const noexcept { return GetAbility<abilities::PugnaNetherBlast>(); }
    abilities::PugnaNetherWard NetherWard() const noexcept { return GetAbility<abilities::PugnaNetherWard>(); }
    abilities::PugnaOblivionSavant OblivionSavant() const noexcept { return GetAbility<abilities::PugnaOblivionSavant>(); }
};
static_assert(sizeof(Pugna) == sizeof(CHero) && __is_trivially_copyable(Pugna), "Pugna must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
