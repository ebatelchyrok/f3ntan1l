#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Warlock (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/warlock.gen.hpp"

namespace dota::heroes {

class Warlock : public HeroOf<Warlock, HeroId::Warlock> {
public:
    using Base = HeroOf<Warlock, HeroId::Warlock>;
    using Base::Base;
    abilities::WarlockBlackGrimoire BlackGrimoire() const noexcept { return GetAbility<abilities::WarlockBlackGrimoire>(); }
    abilities::WarlockEldritchSummoning EldritchSummoning() const noexcept { return GetAbility<abilities::WarlockEldritchSummoning>(); }
    abilities::WarlockFatalBonds FatalBonds() const noexcept { return GetAbility<abilities::WarlockFatalBonds>(); }
    abilities::WarlockGolemFlamingFists GolemFlamingFists() const noexcept { return GetAbility<abilities::WarlockGolemFlamingFists>(); }
    abilities::WarlockGolemPermanentImmolation GolemPermanentImmolation() const noexcept { return GetAbility<abilities::WarlockGolemPermanentImmolation>(); }
    abilities::WarlockImpExplode ImpExplode() const noexcept { return GetAbility<abilities::WarlockImpExplode>(); }
    abilities::WarlockImpExplodeMajor ImpExplodeMajor() const noexcept { return GetAbility<abilities::WarlockImpExplodeMajor>(); }
    abilities::WarlockRainOfChaos RainOfChaos() const noexcept { return GetAbility<abilities::WarlockRainOfChaos>(); }
    abilities::WarlockShadowWord ShadowWord() const noexcept { return GetAbility<abilities::WarlockShadowWord>(); }
    abilities::WarlockUpheaval Upheaval() const noexcept { return GetAbility<abilities::WarlockUpheaval>(); }
};
static_assert(sizeof(Warlock) == sizeof(CHero) && __is_trivially_copyable(Warlock), "Warlock must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
