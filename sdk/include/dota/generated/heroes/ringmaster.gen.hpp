#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Ringmaster (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/ringmaster.gen.hpp"

namespace dota::heroes {

class Ringmaster : public HeroOf<Ringmaster, HeroId::Ringmaster> {
public:
    using Base = HeroOf<Ringmaster, HeroId::Ringmaster>;
    using Base::Base;
    abilities::RingmasterCrystalBall CrystalBall() const noexcept { return GetAbility<abilities::RingmasterCrystalBall>(); }
    abilities::RingmasterDarkCarnivalSouvenirs DarkCarnivalSouvenirs() const noexcept { return GetAbility<abilities::RingmasterDarkCarnivalSouvenirs>(); }
    abilities::RingmasterEmptySouvenir EmptySouvenir() const noexcept { return GetAbility<abilities::RingmasterEmptySouvenir>(); }
    abilities::RingmasterFunhouseMirror FunhouseMirror() const noexcept { return GetAbility<abilities::RingmasterFunhouseMirror>(); }
    abilities::RingmasterImpalement Impalement() const noexcept { return GetAbility<abilities::RingmasterImpalement>(); }
    abilities::RingmasterSpotlight Spotlight() const noexcept { return GetAbility<abilities::RingmasterSpotlight>(); }
    abilities::RingmasterStrongmanTonic StrongmanTonic() const noexcept { return GetAbility<abilities::RingmasterStrongmanTonic>(); }
    abilities::RingmasterSummonUnicycle SummonUnicycle() const noexcept { return GetAbility<abilities::RingmasterSummonUnicycle>(); }
    abilities::RingmasterTameTheBeasts TameTheBeasts() const noexcept { return GetAbility<abilities::RingmasterTameTheBeasts>(); }
    abilities::RingmasterTameTheBeastsCrack TameTheBeastsCrack() const noexcept { return GetAbility<abilities::RingmasterTameTheBeastsCrack>(); }
    abilities::RingmasterTheBox TheBox() const noexcept { return GetAbility<abilities::RingmasterTheBox>(); }
    abilities::RingmasterWeightedPie WeightedPie() const noexcept { return GetAbility<abilities::RingmasterWeightedPie>(); }
    abilities::RingmasterWheel Wheel() const noexcept { return GetAbility<abilities::RingmasterWheel>(); }
    abilities::RingmasterWhoopeeCushion WhoopeeCushion() const noexcept { return GetAbility<abilities::RingmasterWhoopeeCushion>(); }
};
static_assert(sizeof(Ringmaster) == sizeof(CHero) && __is_trivially_copyable(Ringmaster), "Ringmaster must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
