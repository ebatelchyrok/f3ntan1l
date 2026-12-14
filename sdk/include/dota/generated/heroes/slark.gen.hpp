#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Slark (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/slark.gen.hpp"

namespace dota::heroes {

class Slark : public HeroOf<Slark, HeroId::Slark> {
public:
    using Base = HeroOf<Slark, HeroId::Slark>;
    using Base::Base;
    abilities::SlarkBarracuda Barracuda() const noexcept { return GetAbility<abilities::SlarkBarracuda>(); }
    abilities::SlarkDarkPact DarkPact() const noexcept { return GetAbility<abilities::SlarkDarkPact>(); }
    abilities::SlarkDepthShroud DepthShroud() const noexcept { return GetAbility<abilities::SlarkDepthShroud>(); }
    abilities::SlarkEssenceShift EssenceShift() const noexcept { return GetAbility<abilities::SlarkEssenceShift>(); }
    abilities::SlarkFishBait FishBait() const noexcept { return GetAbility<abilities::SlarkFishBait>(); }
    abilities::SlarkPounce Pounce() const noexcept { return GetAbility<abilities::SlarkPounce>(); }
    abilities::SlarkSaltwaterShiv SaltwaterShiv() const noexcept { return GetAbility<abilities::SlarkSaltwaterShiv>(); }
    abilities::SlarkShadowDance ShadowDance() const noexcept { return GetAbility<abilities::SlarkShadowDance>(); }
};
static_assert(sizeof(Slark) == sizeof(CHero) && __is_trivially_copyable(Slark), "Slark must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
