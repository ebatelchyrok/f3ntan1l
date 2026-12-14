#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero WinterWyvern (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/winter_wyvern.gen.hpp"

namespace dota::heroes {

class WinterWyvern : public HeroOf<WinterWyvern, HeroId::WinterWyvern> {
public:
    using Base = HeroOf<WinterWyvern, HeroId::WinterWyvern>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::WinterWyvernArcticBurn ArcticBurn() const noexcept { return GetAbility<abilities::WinterWyvernArcticBurn>(); }
    abilities::WinterWyvernColdEmbrace ColdEmbrace() const noexcept { return GetAbility<abilities::WinterWyvernColdEmbrace>(); }
    abilities::WinterWyvernDragonSight DragonSight() const noexcept { return GetAbility<abilities::WinterWyvernDragonSight>(); }
    abilities::WinterWyvernEldwurmScholar EldwurmScholar() const noexcept { return GetAbility<abilities::WinterWyvernEldwurmScholar>(); }
    abilities::WinterWyvernEssenceOfTheBlueheart EssenceOfTheBlueheart() const noexcept { return GetAbility<abilities::WinterWyvernEssenceOfTheBlueheart>(); }
    abilities::WinterWyvernSplinterBlast SplinterBlast() const noexcept { return GetAbility<abilities::WinterWyvernSplinterBlast>(); }
    abilities::WinterWyvernWintersCurse WintersCurse() const noexcept { return GetAbility<abilities::WinterWyvernWintersCurse>(); }
};
static_assert(sizeof(WinterWyvern) == sizeof(CHero) && __is_trivially_copyable(WinterWyvern), "WinterWyvern must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
