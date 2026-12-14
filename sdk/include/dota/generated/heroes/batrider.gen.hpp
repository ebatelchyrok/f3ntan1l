#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Batrider (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/batrider.gen.hpp"

namespace dota::heroes {

class Batrider : public HeroOf<Batrider, HeroId::Batrider> {
public:
    using Base = HeroOf<Batrider, HeroId::Batrider>;
    using Base::Base;
    abilities::BatriderFirefly Firefly() const noexcept { return GetAbility<abilities::BatriderFirefly>(); }
    abilities::BatriderFlamebreak Flamebreak() const noexcept { return GetAbility<abilities::BatriderFlamebreak>(); }
    abilities::BatriderFlamingLasso FlamingLasso() const noexcept { return GetAbility<abilities::BatriderFlamingLasso>(); }
    abilities::BatriderSmolderingResin SmolderingResin() const noexcept { return GetAbility<abilities::BatriderSmolderingResin>(); }
    abilities::BatriderStickyNapalm StickyNapalm() const noexcept { return GetAbility<abilities::BatriderStickyNapalm>(); }
    abilities::BatriderStickyNapalmApplicationDamage StickyNapalmApplicationDamage() const noexcept { return GetAbility<abilities::BatriderStickyNapalmApplicationDamage>(); }
    abilities::BatriderStoked Stoked() const noexcept { return GetAbility<abilities::BatriderStoked>(); }
};
static_assert(sizeof(Batrider) == sizeof(CHero) && __is_trivially_copyable(Batrider), "Batrider must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
