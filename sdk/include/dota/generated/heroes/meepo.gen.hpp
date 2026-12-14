#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Meepo (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/meepo.gen.hpp"

namespace dota::heroes {

class Meepo : public HeroOf<Meepo, HeroId::Meepo> {
public:
    using Base = HeroOf<Meepo, HeroId::Meepo>;
    using Base::Base;
    int32_t WhichMeepo() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWhichMeepo); } // m_nWhichMeepo
    bool RecursionGuard() const noexcept { return ReadField<bool>(schema::FieldId::m_bRecursionGuard); } // m_bRecursionGuard
    abilities::MeepoDividedWeStand DividedWeStand() const noexcept { return GetAbility<abilities::MeepoDividedWeStand>(); }
    abilities::MeepoEarthbind Earthbind() const noexcept { return GetAbility<abilities::MeepoEarthbind>(); }
    abilities::MeepoGeostrike Geostrike() const noexcept { return GetAbility<abilities::MeepoGeostrike>(); }
    abilities::MeepoMegameepo Megameepo() const noexcept { return GetAbility<abilities::MeepoMegameepo>(); }
    abilities::MeepoMegameepoFling MegameepoFling() const noexcept { return GetAbility<abilities::MeepoMegameepoFling>(); }
    abilities::MeepoPackRat PackRat() const noexcept { return GetAbility<abilities::MeepoPackRat>(); }
    abilities::MeepoPetrify Petrify() const noexcept { return GetAbility<abilities::MeepoPetrify>(); }
    abilities::MeepoPoof Poof() const noexcept { return GetAbility<abilities::MeepoPoof>(); }
    abilities::MeepoRansack Ransack() const noexcept { return GetAbility<abilities::MeepoRansack>(); }
    abilities::MeepoStickyFingers StickyFingers() const noexcept { return GetAbility<abilities::MeepoStickyFingers>(); }
};
static_assert(sizeof(Meepo) == sizeof(CHero) && __is_trivially_copyable(Meepo), "Meepo must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
