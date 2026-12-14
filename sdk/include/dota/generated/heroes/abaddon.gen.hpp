#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Abaddon (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/abaddon.gen.hpp"

namespace dota::heroes {

class Abaddon : public HeroOf<Abaddon, HeroId::Abaddon> {
public:
    using Base = HeroOf<Abaddon, HeroId::Abaddon>;
    using Base::Base;
    abilities::AbaddonAphoticShield AphoticShield() const noexcept { return GetAbility<abilities::AbaddonAphoticShield>(); }
    abilities::AbaddonBorrowedTime BorrowedTime() const noexcept { return GetAbility<abilities::AbaddonBorrowedTime>(); }
    abilities::AbaddonDeathCoil DeathCoil() const noexcept { return GetAbility<abilities::AbaddonDeathCoil>(); }
    abilities::AbaddonFontOfAvernus FontOfAvernus() const noexcept { return GetAbility<abilities::AbaddonFontOfAvernus>(); }
    abilities::AbaddonFrostmourne Frostmourne() const noexcept { return GetAbility<abilities::AbaddonFrostmourne>(); }
    abilities::AbaddonSoulSuck SoulSuck() const noexcept { return GetAbility<abilities::AbaddonSoulSuck>(); }
    abilities::AbaddonTheQuickening TheQuickening() const noexcept { return GetAbility<abilities::AbaddonTheQuickening>(); }
    abilities::AbaddonWitheringMist WitheringMist() const noexcept { return GetAbility<abilities::AbaddonWitheringMist>(); }
};
static_assert(sizeof(Abaddon) == sizeof(CHero) && __is_trivially_copyable(Abaddon), "Abaddon must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
