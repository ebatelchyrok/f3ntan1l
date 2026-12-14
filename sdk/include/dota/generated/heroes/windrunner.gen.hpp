#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Windrunner (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/windrunner.gen.hpp"

namespace dota::heroes {

class Windrunner : public HeroOf<Windrunner, HeroId::Windrunner> {
public:
    using Base = HeroOf<Windrunner, HeroId::Windrunner>;
    using Base::Base;
    int32_t TargetAngle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetAngle); } // m_nTargetAngle
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::WindrunnerEasyBreezy EasyBreezy() const noexcept { return GetAbility<abilities::WindrunnerEasyBreezy>(); }
    abilities::WindrunnerFocusfire Focusfire() const noexcept { return GetAbility<abilities::WindrunnerFocusfire>(); }
    abilities::WindrunnerFocusfireCancel FocusfireCancel() const noexcept { return GetAbility<abilities::WindrunnerFocusfireCancel>(); }
    abilities::WindrunnerGaleForce GaleForce() const noexcept { return GetAbility<abilities::WindrunnerGaleForce>(); }
    abilities::WindrunnerPowershot Powershot() const noexcept { return GetAbility<abilities::WindrunnerPowershot>(); }
    abilities::WindrunnerShackleshot Shackleshot() const noexcept { return GetAbility<abilities::WindrunnerShackleshot>(); }
    abilities::WindrunnerWindrun Windrun() const noexcept { return GetAbility<abilities::WindrunnerWindrun>(); }
};
static_assert(sizeof(Windrunner) == sizeof(CHero) && __is_trivially_copyable(Windrunner), "Windrunner must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
