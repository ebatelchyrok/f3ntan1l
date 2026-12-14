#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Enchantress (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/enchantress.gen.hpp"

namespace dota::heroes {

class Enchantress : public HeroOf<Enchantress, HeroId::Enchantress> {
public:
    using Base = HeroOf<Enchantress, HeroId::Enchantress>;
    using Base::Base;
    abilities::EnchantressBunnyHop BunnyHop() const noexcept { return GetAbility<abilities::EnchantressBunnyHop>(); }
    abilities::EnchantressEnchant Enchant() const noexcept { return GetAbility<abilities::EnchantressEnchant>(); }
    abilities::EnchantressForestFreebie ForestFreebie() const noexcept { return GetAbility<abilities::EnchantressForestFreebie>(); }
    abilities::EnchantressImpetus Impetus() const noexcept { return GetAbility<abilities::EnchantressImpetus>(); }
    abilities::EnchantressLittleFriends LittleFriends() const noexcept { return GetAbility<abilities::EnchantressLittleFriends>(); }
    abilities::EnchantressNaturesAttendants NaturesAttendants() const noexcept { return GetAbility<abilities::EnchantressNaturesAttendants>(); }
    abilities::EnchantressUntouchable Untouchable() const noexcept { return GetAbility<abilities::EnchantressUntouchable>(); }
};
static_assert(sizeof(Enchantress) == sizeof(CHero) && __is_trivially_copyable(Enchantress), "Enchantress must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
