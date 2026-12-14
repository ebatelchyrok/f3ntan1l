#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Huskar (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/huskar.gen.hpp"

namespace dota::heroes {

class Huskar : public HeroOf<Huskar, HeroId::Huskar> {
public:
    using Base = HeroOf<Huskar, HeroId::Huskar>;
    using Base::Base;
    abilities::HuskarBerserkersBlood BerserkersBlood() const noexcept { return GetAbility<abilities::HuskarBerserkersBlood>(); }
    abilities::HuskarBloodMagic BloodMagic() const noexcept { return GetAbility<abilities::HuskarBloodMagic>(); }
    abilities::HuskarBurningSpear BurningSpear() const noexcept { return GetAbility<abilities::HuskarBurningSpear>(); }
    abilities::HuskarInnerFire InnerFire() const noexcept { return GetAbility<abilities::HuskarInnerFire>(); }
    abilities::HuskarInnerVitality InnerVitality() const noexcept { return GetAbility<abilities::HuskarInnerVitality>(); }
    abilities::HuskarLifeBreak LifeBreak() const noexcept { return GetAbility<abilities::HuskarLifeBreak>(); }
};
static_assert(sizeof(Huskar) == sizeof(CHero) && __is_trivially_copyable(Huskar), "Huskar must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
