#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Invoker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/invoker.gen.hpp"

namespace dota::heroes {

class Invoker : public HeroOf<Invoker, HeroId::Invoker> {
public:
    using Base = HeroOf<Invoker, HeroId::Invoker>;
    using Base::Base;
    abilities::InvokerAlacrity Alacrity() const noexcept { return GetAbility<abilities::InvokerAlacrity>(); }
    abilities::InvokerAlacrityAd AlacrityAd() const noexcept { return GetAbility<abilities::InvokerAlacrityAd>(); }
    abilities::InvokerAttributeBonus AttributeBonus() const noexcept { return GetAbility<abilities::InvokerAttributeBonus>(); }
    abilities::InvokerChaosMeteor ChaosMeteor() const noexcept { return GetAbility<abilities::InvokerChaosMeteor>(); }
    abilities::InvokerChaosMeteorAd ChaosMeteorAd() const noexcept { return GetAbility<abilities::InvokerChaosMeteorAd>(); }
    abilities::InvokerColdSnap ColdSnap() const noexcept { return GetAbility<abilities::InvokerColdSnap>(); }
    abilities::InvokerColdSnapAd ColdSnapAd() const noexcept { return GetAbility<abilities::InvokerColdSnapAd>(); }
    abilities::InvokerDeafeningBlast DeafeningBlast() const noexcept { return GetAbility<abilities::InvokerDeafeningBlast>(); }
    abilities::InvokerDeafeningBlastAd DeafeningBlastAd() const noexcept { return GetAbility<abilities::InvokerDeafeningBlastAd>(); }
    abilities::InvokerEmp Emp() const noexcept { return GetAbility<abilities::InvokerEmp>(); }
    abilities::InvokerEmpAd EmpAd() const noexcept { return GetAbility<abilities::InvokerEmpAd>(); }
    abilities::InvokerEmpty1 Empty1() const noexcept { return GetAbility<abilities::InvokerEmpty1>(); }
    abilities::InvokerEmpty2 Empty2() const noexcept { return GetAbility<abilities::InvokerEmpty2>(); }
    abilities::InvokerExort Exort() const noexcept { return GetAbility<abilities::InvokerExort>(); }
    abilities::InvokerForgeSpirit ForgeSpirit() const noexcept { return GetAbility<abilities::InvokerForgeSpirit>(); }
    abilities::InvokerForgeSpiritAd ForgeSpiritAd() const noexcept { return GetAbility<abilities::InvokerForgeSpiritAd>(); }
    abilities::InvokerGhostWalk GhostWalk() const noexcept { return GetAbility<abilities::InvokerGhostWalk>(); }
    abilities::InvokerGhostWalkAd GhostWalkAd() const noexcept { return GetAbility<abilities::InvokerGhostWalkAd>(); }
    abilities::InvokerIceWall IceWall() const noexcept { return GetAbility<abilities::InvokerIceWall>(); }
    abilities::InvokerIceWallAd IceWallAd() const noexcept { return GetAbility<abilities::InvokerIceWallAd>(); }
    abilities::InvokerInvoke Invoke() const noexcept { return GetAbility<abilities::InvokerInvoke>(); }
    abilities::InvokerMastermind Mastermind() const noexcept { return GetAbility<abilities::InvokerMastermind>(); }
    abilities::InvokerQuas Quas() const noexcept { return GetAbility<abilities::InvokerQuas>(); }
    abilities::InvokerSpellExtends SpellExtends() const noexcept { return GetAbility<abilities::InvokerSpellExtends>(); }
    abilities::InvokerSunStrike SunStrike() const noexcept { return GetAbility<abilities::InvokerSunStrike>(); }
    abilities::InvokerSunStrikeAd SunStrikeAd() const noexcept { return GetAbility<abilities::InvokerSunStrikeAd>(); }
    abilities::InvokerTornado Tornado() const noexcept { return GetAbility<abilities::InvokerTornado>(); }
    abilities::InvokerTornadoAd TornadoAd() const noexcept { return GetAbility<abilities::InvokerTornadoAd>(); }
    abilities::InvokerWex Wex() const noexcept { return GetAbility<abilities::InvokerWex>(); }
};
static_assert(sizeof(Invoker) == sizeof(CHero) && __is_trivially_copyable(Invoker), "Invoker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
