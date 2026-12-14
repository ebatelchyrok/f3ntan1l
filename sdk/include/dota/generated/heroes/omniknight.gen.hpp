#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Omniknight (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/omniknight.gen.hpp"

namespace dota::heroes {

class Omniknight : public HeroOf<Omniknight, HeroId::Omniknight> {
public:
    using Base = HeroOf<Omniknight, HeroId::Omniknight>;
    using Base::Base;
    abilities::OmniknightAngelicFlight AngelicFlight() const noexcept { return GetAbility<abilities::OmniknightAngelicFlight>(); }
    abilities::OmniknightDegenAura DegenAura() const noexcept { return GetAbility<abilities::OmniknightDegenAura>(); }
    abilities::OmniknightGuardianAngel GuardianAngel() const noexcept { return GetAbility<abilities::OmniknightGuardianAngel>(); }
    abilities::OmniknightHammerOfPurity HammerOfPurity() const noexcept { return GetAbility<abilities::OmniknightHammerOfPurity>(); }
    abilities::OmniknightHealingHammer HealingHammer() const noexcept { return GetAbility<abilities::OmniknightHealingHammer>(); }
    abilities::OmniknightMartyr Martyr() const noexcept { return GetAbility<abilities::OmniknightMartyr>(); }
    abilities::OmniknightPacify Pacify() const noexcept { return GetAbility<abilities::OmniknightPacify>(); }
    abilities::OmniknightPurification Purification() const noexcept { return GetAbility<abilities::OmniknightPurification>(); }
    abilities::OmniknightRepel Repel() const noexcept { return GetAbility<abilities::OmniknightRepel>(); }
};
static_assert(sizeof(Omniknight) == sizeof(CHero) && __is_trivially_copyable(Omniknight), "Omniknight must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
