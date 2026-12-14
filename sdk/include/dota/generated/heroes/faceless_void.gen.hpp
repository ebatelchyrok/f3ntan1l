#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero FacelessVoid (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/faceless_void.gen.hpp"

namespace dota::heroes {

class FacelessVoid : public HeroOf<FacelessVoid, HeroId::FacelessVoid> {
public:
    using Base = HeroOf<FacelessVoid, HeroId::FacelessVoid>;
    using Base::Base;
    WorldPos StanceDestinationPoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecStanceDestinationPoint); } // m_vecStanceDestinationPoint
    abilities::FacelessVoidBacktrack Backtrack() const noexcept { return GetAbility<abilities::FacelessVoidBacktrack>(); }
    abilities::FacelessVoidChronosphere Chronosphere() const noexcept { return GetAbility<abilities::FacelessVoidChronosphere>(); }
    abilities::FacelessVoidDistortionField DistortionField() const noexcept { return GetAbility<abilities::FacelessVoidDistortionField>(); }
    abilities::FacelessVoidTimeDilation TimeDilation() const noexcept { return GetAbility<abilities::FacelessVoidTimeDilation>(); }
    abilities::FacelessVoidTimeLock TimeLock() const noexcept { return GetAbility<abilities::FacelessVoidTimeLock>(); }
    abilities::FacelessVoidTimeWalk TimeWalk() const noexcept { return GetAbility<abilities::FacelessVoidTimeWalk>(); }
    abilities::FacelessVoidTimeWalkReverse TimeWalkReverse() const noexcept { return GetAbility<abilities::FacelessVoidTimeWalkReverse>(); }
    abilities::FacelessVoidTimeZone TimeZone() const noexcept { return GetAbility<abilities::FacelessVoidTimeZone>(); }
};
static_assert(sizeof(FacelessVoid) == sizeof(CHero) && __is_trivially_copyable(FacelessVoid), "FacelessVoid must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
