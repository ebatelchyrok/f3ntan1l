#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Antimage (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/anti_mage.gen.hpp"

namespace dota::heroes {

class Antimage : public HeroOf<Antimage, HeroId::Antimage> {
public:
    using Base = HeroOf<Antimage, HeroId::Antimage>;
    using Base::Base;
    abilities::AntimageBlink Blink() const noexcept { return GetAbility<abilities::AntimageBlink>(); }
    abilities::AntimageCounterspell Counterspell() const noexcept { return GetAbility<abilities::AntimageCounterspell>(); }
    abilities::AntimageCounterspellAlly CounterspellAlly() const noexcept { return GetAbility<abilities::AntimageCounterspellAlly>(); }
    abilities::AntimageManaBreak ManaBreak() const noexcept { return GetAbility<abilities::AntimageManaBreak>(); }
    abilities::AntimageManaOverload ManaOverload() const noexcept { return GetAbility<abilities::AntimageManaOverload>(); }
    abilities::AntimageManaVoid ManaVoid() const noexcept { return GetAbility<abilities::AntimageManaVoid>(); }
    abilities::AntimagePersectur Persectur() const noexcept { return GetAbility<abilities::AntimagePersectur>(); }
    abilities::AntimageSpellShield SpellShield() const noexcept { return GetAbility<abilities::AntimageSpellShield>(); }
};
static_assert(sizeof(Antimage) == sizeof(CHero) && __is_trivially_copyable(Antimage), "Antimage must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
