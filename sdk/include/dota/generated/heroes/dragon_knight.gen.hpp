#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero DragonKnight (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/dragon_knight.gen.hpp"

namespace dota::heroes {

class DragonKnight : public HeroOf<DragonKnight, HeroId::DragonKnight> {
public:
    using Base = HeroOf<DragonKnight, HeroId::DragonKnight>;
    using Base::Base;
    abilities::DragonKnightBreatheFire BreatheFire() const noexcept { return GetAbility<abilities::DragonKnightBreatheFire>(); }
    abilities::DragonKnightDragonBlood DragonBlood() const noexcept { return GetAbility<abilities::DragonKnightDragonBlood>(); }
    abilities::DragonKnightDragonTail DragonTail() const noexcept { return GetAbility<abilities::DragonKnightDragonTail>(); }
    abilities::DragonKnightElderDragonForm ElderDragonForm() const noexcept { return GetAbility<abilities::DragonKnightElderDragonForm>(); }
    abilities::DragonKnightFireball Fireball() const noexcept { return GetAbility<abilities::DragonKnightFireball>(); }
    abilities::DragonKnightFrostBreath FrostBreath() const noexcept { return GetAbility<abilities::DragonKnightFrostBreath>(); }
    abilities::DragonKnightInheritedVigor InheritedVigor() const noexcept { return GetAbility<abilities::DragonKnightInheritedVigor>(); }
    abilities::DragonKnightWyrmsWrath WyrmsWrath() const noexcept { return GetAbility<abilities::DragonKnightWyrmsWrath>(); }
};
static_assert(sizeof(DragonKnight) == sizeof(CHero) && __is_trivially_copyable(DragonKnight), "DragonKnight must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
