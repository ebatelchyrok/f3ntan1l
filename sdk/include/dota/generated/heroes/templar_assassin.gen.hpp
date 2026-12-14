#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero TemplarAssassin (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/templar_assassin.gen.hpp"

namespace dota::heroes {

class TemplarAssassin : public HeroOf<TemplarAssassin, HeroId::TemplarAssassin> {
public:
    using Base = HeroOf<TemplarAssassin, HeroId::TemplarAssassin>;
    using Base::Base;
    abilities::TemplarAssassinMeld Meld() const noexcept { return GetAbility<abilities::TemplarAssassinMeld>(); }
    abilities::TemplarAssassinPsiBlades PsiBlades() const noexcept { return GetAbility<abilities::TemplarAssassinPsiBlades>(); }
    abilities::TemplarAssassinPsionicTrap PsionicTrap() const noexcept { return GetAbility<abilities::TemplarAssassinPsionicTrap>(); }
    abilities::TemplarAssassinRefraction Refraction() const noexcept { return GetAbility<abilities::TemplarAssassinRefraction>(); }
    abilities::TemplarAssassinSelfTrap SelfTrap() const noexcept { return GetAbility<abilities::TemplarAssassinSelfTrap>(); }
    abilities::TemplarAssassinTrap Trap() const noexcept { return GetAbility<abilities::TemplarAssassinTrap>(); }
    abilities::TemplarAssassinTrapTeleport TrapTeleport() const noexcept { return GetAbility<abilities::TemplarAssassinTrapTeleport>(); }
};
static_assert(sizeof(TemplarAssassin) == sizeof(CHero) && __is_trivially_copyable(TemplarAssassin), "TemplarAssassin must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
