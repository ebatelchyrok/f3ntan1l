#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Chen (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/chen.gen.hpp"

namespace dota::heroes {

class Chen : public HeroOf<Chen, HeroId::Chen> {
public:
    using Base = HeroOf<Chen, HeroId::Chen>;
    using Base::Base;
    abilities::ChenDivineFavor DivineFavor() const noexcept { return GetAbility<abilities::ChenDivineFavor>(); }
    abilities::ChenHandOfGod HandOfGod() const noexcept { return GetAbility<abilities::ChenHandOfGod>(); }
    abilities::ChenHolyPersuasion HolyPersuasion() const noexcept { return GetAbility<abilities::ChenHolyPersuasion>(); }
    abilities::ChenInnateCheckForTeamChange InnateCheckForTeamChange() const noexcept { return GetAbility<abilities::ChenInnateCheckForTeamChange>(); }
    abilities::ChenMartyrdom Martyrdom() const noexcept { return GetAbility<abilities::ChenMartyrdom>(); }
    abilities::ChenPenitence Penitence() const noexcept { return GetAbility<abilities::ChenPenitence>(); }
    abilities::ChenSummonConvert SummonConvert() const noexcept { return GetAbility<abilities::ChenSummonConvert>(); }
    abilities::ChenTestOfFaith TestOfFaith() const noexcept { return GetAbility<abilities::ChenTestOfFaith>(); }
    abilities::ChenTestOfFaithTeleport TestOfFaithTeleport() const noexcept { return GetAbility<abilities::ChenTestOfFaithTeleport>(); }
};
static_assert(sizeof(Chen) == sizeof(CHero) && __is_trivially_copyable(Chen), "Chen must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
