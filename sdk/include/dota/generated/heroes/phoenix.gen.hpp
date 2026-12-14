#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Phoenix (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/phoenix.gen.hpp"

namespace dota::heroes {

class Phoenix : public HeroOf<Phoenix, HeroId::Phoenix> {
public:
    using Base = HeroOf<Phoenix, HeroId::Phoenix>;
    using Base::Base;
    bool DetermineAmbientEffect() const noexcept { return ReadField<bool>(schema::FieldId::m_bDetermineAmbientEffect); } // m_bDetermineAmbientEffect
    int32_t FXAmbientSpirits() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXAmbientSpirits); } // m_nFXAmbientSpirits
    abilities::PhoenixBlindingSun BlindingSun() const noexcept { return GetAbility<abilities::PhoenixBlindingSun>(); }
    abilities::PhoenixDyingLight DyingLight() const noexcept { return GetAbility<abilities::PhoenixDyingLight>(); }
    abilities::PhoenixFireSpirits FireSpirits() const noexcept { return GetAbility<abilities::PhoenixFireSpirits>(); }
    abilities::PhoenixIcarusDive IcarusDive() const noexcept { return GetAbility<abilities::PhoenixIcarusDive>(); }
    abilities::PhoenixIcarusDiveStop IcarusDiveStop() const noexcept { return GetAbility<abilities::PhoenixIcarusDiveStop>(); }
    abilities::PhoenixLaunchFireSpirit LaunchFireSpirit() const noexcept { return GetAbility<abilities::PhoenixLaunchFireSpirit>(); }
    abilities::PhoenixSunRay SunRay() const noexcept { return GetAbility<abilities::PhoenixSunRay>(); }
    abilities::PhoenixSunRayStop SunRayStop() const noexcept { return GetAbility<abilities::PhoenixSunRayStop>(); }
    abilities::PhoenixSunRayToggleMove SunRayToggleMove() const noexcept { return GetAbility<abilities::PhoenixSunRayToggleMove>(); }
    abilities::PhoenixSupernova Supernova() const noexcept { return GetAbility<abilities::PhoenixSupernova>(); }
};
static_assert(sizeof(Phoenix) == sizeof(CHero) && __is_trivially_copyable(Phoenix), "Phoenix must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
