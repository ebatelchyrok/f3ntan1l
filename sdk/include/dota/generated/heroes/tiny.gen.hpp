#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Tiny (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/tiny.gen.hpp"

namespace dota::heroes {

class Tiny : public HeroOf<Tiny, HeroId::Tiny> {
public:
    using Base = HeroOf<Tiny, HeroId::Tiny>;
    using Base::Base;
    Handle TreeWearable() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTreeWearable); } // m_hTreeWearable
    Handle IllusionOwner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hIllusionOwner); } // m_hIllusionOwner
    bool IllusionHasTree() const noexcept { return ReadField<bool>(schema::FieldId::m_bIllusionHasTree); } // m_bIllusionHasTree
    int32_t FXIndexScepterAmbient() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexScepterAmbient); } // m_nFXIndexScepterAmbient
    abilities::TinyAvalanche Avalanche() const noexcept { return GetAbility<abilities::TinyAvalanche>(); }
    abilities::TinyCraggyExterior CraggyExterior() const noexcept { return GetAbility<abilities::TinyCraggyExterior>(); }
    abilities::TinyGrow Grow() const noexcept { return GetAbility<abilities::TinyGrow>(); }
    abilities::TinyInsurmountable Insurmountable() const noexcept { return GetAbility<abilities::TinyInsurmountable>(); }
    abilities::TinyRocksteady Rocksteady() const noexcept { return GetAbility<abilities::TinyRocksteady>(); }
    abilities::TinyToss Toss() const noexcept { return GetAbility<abilities::TinyToss>(); }
    abilities::TinyTossTree TossTree() const noexcept { return GetAbility<abilities::TinyTossTree>(); }
    abilities::TinyTreeChannel TreeChannel() const noexcept { return GetAbility<abilities::TinyTreeChannel>(); }
    abilities::TinyTreeGrab TreeGrab() const noexcept { return GetAbility<abilities::TinyTreeGrab>(); }
};
static_assert(sizeof(Tiny) == sizeof(CHero) && __is_trivially_copyable(Tiny), "Tiny must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
