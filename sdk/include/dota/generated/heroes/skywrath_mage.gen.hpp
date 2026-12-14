#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero SkywrathMage (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/skywrath_mage.gen.hpp"

namespace dota::heroes {

class SkywrathMage : public HeroOf<SkywrathMage, HeroId::SkywrathMage> {
public:
    using Base = HeroOf<SkywrathMage, HeroId::SkywrathMage>;
    using Base::Base;
    bool ArcanaEquipped() const noexcept { return ReadField<bool>(schema::FieldId::m_bArcanaEquipped); } // m_bArcanaEquipped
    abilities::SkywrathMageAncientSeal AncientSeal() const noexcept { return GetAbility<abilities::SkywrathMageAncientSeal>(); }
    abilities::SkywrathMageArcaneBolt ArcaneBolt() const noexcept { return GetAbility<abilities::SkywrathMageArcaneBolt>(); }
    abilities::SkywrathMageConcussiveShot ConcussiveShot() const noexcept { return GetAbility<abilities::SkywrathMageConcussiveShot>(); }
    abilities::SkywrathMageMysticFlare MysticFlare() const noexcept { return GetAbility<abilities::SkywrathMageMysticFlare>(); }
    abilities::SkywrathMageRuinAndRestoration RuinAndRestoration() const noexcept { return GetAbility<abilities::SkywrathMageRuinAndRestoration>(); }
    abilities::SkywrathMageShieldOfTheScion ShieldOfTheScion() const noexcept { return GetAbility<abilities::SkywrathMageShieldOfTheScion>(); }
    abilities::SkywrathMageStaffOfTheScion StaffOfTheScion() const noexcept { return GetAbility<abilities::SkywrathMageStaffOfTheScion>(); }
};
static_assert(sizeof(SkywrathMage) == sizeof(CHero) && __is_trivially_copyable(SkywrathMage), "SkywrathMage must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
