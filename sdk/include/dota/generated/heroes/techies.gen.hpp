#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Techies (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/techies.gen.hpp"

namespace dota::heroes {

class Techies : public HeroOf<Techies, HeroId::Techies> {
public:
    using Base = HeroOf<Techies, HeroId::Techies>;
    using Base::Base;
    bool LastDeathFromSuicide() const noexcept { return ReadField<bool>(schema::FieldId::m_bLastDeathFromSuicide); } // m_bLastDeathFromSuicide
    abilities::TechiesFocusedDetonate FocusedDetonate() const noexcept { return GetAbility<abilities::TechiesFocusedDetonate>(); }
    abilities::TechiesLandMines LandMines() const noexcept { return GetAbility<abilities::TechiesLandMines>(); }
    abilities::TechiesMinefieldSign MinefieldSign() const noexcept { return GetAbility<abilities::TechiesMinefieldSign>(); }
    abilities::TechiesReactiveTazer ReactiveTazer() const noexcept { return GetAbility<abilities::TechiesReactiveTazer>(); }
    abilities::TechiesReactiveTazerStop ReactiveTazerStop() const noexcept { return GetAbility<abilities::TechiesReactiveTazerStop>(); }
    abilities::TechiesRemoteMines RemoteMines() const noexcept { return GetAbility<abilities::TechiesRemoteMines>(); }
    abilities::TechiesRemoteMinesSelfDetonate RemoteMinesSelfDetonate() const noexcept { return GetAbility<abilities::TechiesRemoteMinesSelfDetonate>(); }
    abilities::TechiesSpoonsStash SpoonsStash() const noexcept { return GetAbility<abilities::TechiesSpoonsStash>(); }
    abilities::TechiesSqueesScope SqueesScope() const noexcept { return GetAbility<abilities::TechiesSqueesScope>(); }
    abilities::TechiesStasisTrap StasisTrap() const noexcept { return GetAbility<abilities::TechiesStasisTrap>(); }
    abilities::TechiesStickyBomb StickyBomb() const noexcept { return GetAbility<abilities::TechiesStickyBomb>(); }
    abilities::TechiesSuicide Suicide() const noexcept { return GetAbility<abilities::TechiesSuicide>(); }
};
static_assert(sizeof(Techies) == sizeof(CHero) && __is_trivially_copyable(Techies), "Techies must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
