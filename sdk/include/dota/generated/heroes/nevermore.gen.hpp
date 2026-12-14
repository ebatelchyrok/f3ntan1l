#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Nevermore (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/nevermore.gen.hpp"

namespace dota::heroes {

class Nevermore : public HeroOf<Nevermore, HeroId::Nevermore> {
public:
    using Base = HeroOf<Nevermore, HeroId::Nevermore>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::NevermoreDarkLord DarkLord() const noexcept { return GetAbility<abilities::NevermoreDarkLord>(); }
    abilities::NevermoreFrenzy Frenzy() const noexcept { return GetAbility<abilities::NevermoreFrenzy>(); }
    abilities::NevermoreNecromastery Necromastery() const noexcept { return GetAbility<abilities::NevermoreNecromastery>(); }
    abilities::NevermoreRequiem Requiem() const noexcept { return GetAbility<abilities::NevermoreRequiem>(); }
    abilities::NevermoreShadowraze1 Shadowraze1() const noexcept { return GetAbility<abilities::NevermoreShadowraze1>(); }
    abilities::NevermoreShadowraze2 Shadowraze2() const noexcept { return GetAbility<abilities::NevermoreShadowraze2>(); }
    abilities::NevermoreShadowraze3 Shadowraze3() const noexcept { return GetAbility<abilities::NevermoreShadowraze3>(); }
};
static_assert(sizeof(Nevermore) == sizeof(CHero) && __is_trivially_copyable(Nevermore), "Nevermore must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
