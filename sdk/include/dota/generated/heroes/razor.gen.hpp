#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Razor (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/razor.gen.hpp"

namespace dota::heroes {

class Razor : public HeroOf<Razor, HeroId::Razor> {
public:
    using Base = HeroOf<Razor, HeroId::Razor>;
    using Base::Base;
    int32_t PoseParameterAim() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterAim); } // m_iPoseParameterAim
    int32_t PoseParameterRange() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iPoseParameterRange); } // m_iPoseParameterRange
    int32_t TargetAngle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetAngle); } // m_nTargetAngle
    int32_t TargetRange() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetRange); } // m_nTargetRange
    abilities::RazorDynamo Dynamo() const noexcept { return GetAbility<abilities::RazorDynamo>(); }
    abilities::RazorEyeOfTheStorm EyeOfTheStorm() const noexcept { return GetAbility<abilities::RazorEyeOfTheStorm>(); }
    abilities::RazorPlasmaField PlasmaField() const noexcept { return GetAbility<abilities::RazorPlasmaField>(); }
    abilities::RazorStaticLink StaticLink() const noexcept { return GetAbility<abilities::RazorStaticLink>(); }
    abilities::RazorStormSurge StormSurge() const noexcept { return GetAbility<abilities::RazorStormSurge>(); }
    abilities::RazorUnstableCurrent UnstableCurrent() const noexcept { return GetAbility<abilities::RazorUnstableCurrent>(); }
};
static_assert(sizeof(Razor) == sizeof(CHero) && __is_trivially_copyable(Razor), "Razor must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
