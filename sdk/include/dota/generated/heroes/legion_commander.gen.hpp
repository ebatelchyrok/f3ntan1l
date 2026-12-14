#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero LegionCommander (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/legion_commander.gen.hpp"

namespace dota::heroes {

class LegionCommander : public HeroOf<LegionCommander, HeroId::LegionCommander> {
public:
    using Base = HeroOf<LegionCommander, HeroId::LegionCommander>;
    using Base::Base;
    uint32_t DuelsWon() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unDuelsWon); } // m_unDuelsWon
    abilities::LegionCommanderDuel Duel() const noexcept { return GetAbility<abilities::LegionCommanderDuel>(); }
    abilities::LegionCommanderMomentOfCourage MomentOfCourage() const noexcept { return GetAbility<abilities::LegionCommanderMomentOfCourage>(); }
    abilities::LegionCommanderOutfightThem OutfightThem() const noexcept { return GetAbility<abilities::LegionCommanderOutfightThem>(); }
    abilities::LegionCommanderOverwhelmingOdds OverwhelmingOdds() const noexcept { return GetAbility<abilities::LegionCommanderOverwhelmingOdds>(); }
    abilities::LegionCommanderPressTheAttack PressTheAttack() const noexcept { return GetAbility<abilities::LegionCommanderPressTheAttack>(); }
};
static_assert(sizeof(LegionCommander) == sizeof(CHero) && __is_trivially_copyable(LegionCommander), "LegionCommander must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
