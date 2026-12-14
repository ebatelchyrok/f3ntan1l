#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero PhantomAssassin (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/phantom_assassin.gen.hpp"

namespace dota::heroes {

class PhantomAssassin : public HeroOf<PhantomAssassin, HeroId::PhantomAssassin> {
public:
    using Base = HeroOf<PhantomAssassin, HeroId::PhantomAssassin>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::PhantomAssassinBlur Blur() const noexcept { return GetAbility<abilities::PhantomAssassinBlur>(); }
    abilities::PhantomAssassinCoupDeGrace CoupDeGrace() const noexcept { return GetAbility<abilities::PhantomAssassinCoupDeGrace>(); }
    abilities::PhantomAssassinFanOfKnives FanOfKnives() const noexcept { return GetAbility<abilities::PhantomAssassinFanOfKnives>(); }
    abilities::PhantomAssassinImmaterial Immaterial() const noexcept { return GetAbility<abilities::PhantomAssassinImmaterial>(); }
    abilities::PhantomAssassinPhantomStrike PhantomStrike() const noexcept { return GetAbility<abilities::PhantomAssassinPhantomStrike>(); }
    abilities::PhantomAssassinStiflingDagger StiflingDagger() const noexcept { return GetAbility<abilities::PhantomAssassinStiflingDagger>(); }
};
static_assert(sizeof(PhantomAssassin) == sizeof(CHero) && __is_trivially_copyable(PhantomAssassin), "PhantomAssassin must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
