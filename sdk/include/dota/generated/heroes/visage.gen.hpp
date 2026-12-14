#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Visage (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/visage.gen.hpp"

namespace dota::heroes {

class Visage : public HeroOf<Visage, HeroId::Visage> {
public:
    using Base = HeroOf<Visage, HeroId::Visage>;
    using Base::Base;
    abilities::VisageGraveChill GraveChill() const noexcept { return GetAbility<abilities::VisageGraveChill>(); }
    abilities::VisageGravekeepersCloak GravekeepersCloak() const noexcept { return GetAbility<abilities::VisageGravekeepersCloak>(); }
    abilities::VisageLurker Lurker() const noexcept { return GetAbility<abilities::VisageLurker>(); }
    abilities::VisageSilentAsTheGrave SilentAsTheGrave() const noexcept { return GetAbility<abilities::VisageSilentAsTheGrave>(); }
    abilities::VisageSoulAssumption SoulAssumption() const noexcept { return GetAbility<abilities::VisageSoulAssumption>(); }
    abilities::VisageStoneFormSelfCast StoneFormSelfCast() const noexcept { return GetAbility<abilities::VisageStoneFormSelfCast>(); }
    abilities::VisageSummonFamiliars SummonFamiliars() const noexcept { return GetAbility<abilities::VisageSummonFamiliars>(); }
    abilities::VisageSummonFamiliarsStoneForm SummonFamiliarsStoneForm() const noexcept { return GetAbility<abilities::VisageSummonFamiliarsStoneForm>(); }
};
static_assert(sizeof(Visage) == sizeof(CHero) && __is_trivially_copyable(Visage), "Visage must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
