#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero ShadowDemon (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/shadow_demon.gen.hpp"

namespace dota::heroes {

class ShadowDemon : public HeroOf<ShadowDemon, HeroId::ShadowDemon> {
public:
    using Base = HeroOf<ShadowDemon, HeroId::ShadowDemon>;
    using Base::Base;
    abilities::ShadowDemonDemonicCleanse DemonicCleanse() const noexcept { return GetAbility<abilities::ShadowDemonDemonicCleanse>(); }
    abilities::ShadowDemonDemonicPurge DemonicPurge() const noexcept { return GetAbility<abilities::ShadowDemonDemonicPurge>(); }
    abilities::ShadowDemonDisruption Disruption() const noexcept { return GetAbility<abilities::ShadowDemonDisruption>(); }
    abilities::ShadowDemonDisseminate Disseminate() const noexcept { return GetAbility<abilities::ShadowDemonDisseminate>(); }
    abilities::ShadowDemonMenace Menace() const noexcept { return GetAbility<abilities::ShadowDemonMenace>(); }
    abilities::ShadowDemonShadowPoison ShadowPoison() const noexcept { return GetAbility<abilities::ShadowDemonShadowPoison>(); }
    abilities::ShadowDemonShadowPoisonRelease ShadowPoisonRelease() const noexcept { return GetAbility<abilities::ShadowDemonShadowPoisonRelease>(); }
    abilities::ShadowDemonShadowServant ShadowServant() const noexcept { return GetAbility<abilities::ShadowDemonShadowServant>(); }
    abilities::ShadowDemonSoulCatcher SoulCatcher() const noexcept { return GetAbility<abilities::ShadowDemonSoulCatcher>(); }
};
static_assert(sizeof(ShadowDemon) == sizeof(CHero) && __is_trivially_copyable(ShadowDemon), "ShadowDemon must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
