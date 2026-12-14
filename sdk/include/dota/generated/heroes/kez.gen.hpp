#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Kez (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/kez.gen.hpp"

namespace dota::heroes {

class Kez : public HeroOf<Kez, HeroId::Kez> {
public:
    using Base = HeroOf<Kez, HeroId::Kez>;
    using Base::Base;
    abilities::KezEchoSlash EchoSlash() const noexcept { return GetAbility<abilities::KezEchoSlash>(); }
    abilities::KezFalconRush FalconRush() const noexcept { return GetAbility<abilities::KezFalconRush>(); }
    abilities::KezGrapplingClaw GrapplingClaw() const noexcept { return GetAbility<abilities::KezGrapplingClaw>(); }
    abilities::KezKazuraiKatana KazuraiKatana() const noexcept { return GetAbility<abilities::KezKazuraiKatana>(); }
    abilities::KezRaptorDance RaptorDance() const noexcept { return GetAbility<abilities::KezRaptorDance>(); }
    abilities::KezRavensVeil RavensVeil() const noexcept { return GetAbility<abilities::KezRavensVeil>(); }
    abilities::KezShadowhawkPassive ShadowhawkPassive() const noexcept { return GetAbility<abilities::KezShadowhawkPassive>(); }
    abilities::KezShodoSai ShodoSai() const noexcept { return GetAbility<abilities::KezShodoSai>(); }
    abilities::KezShodoSaiParryCancel ShodoSaiParryCancel() const noexcept { return GetAbility<abilities::KezShodoSaiParryCancel>(); }
    abilities::KezSwitchWeapons SwitchWeapons() const noexcept { return GetAbility<abilities::KezSwitchWeapons>(); }
    abilities::KezTalonToss TalonToss() const noexcept { return GetAbility<abilities::KezTalonToss>(); }
};
static_assert(sizeof(Kez) == sizeof(CHero) && __is_trivially_copyable(Kez), "Kez must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
