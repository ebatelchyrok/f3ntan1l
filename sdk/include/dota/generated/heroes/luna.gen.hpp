#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Luna (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/luna.gen.hpp"

namespace dota::heroes {

class Luna : public HeroOf<Luna, HeroId::Luna> {
public:
    using Base = HeroOf<Luna, HeroId::Luna>;
    using Base::Base;
    abilities::LunaEclipse Eclipse() const noexcept { return GetAbility<abilities::LunaEclipse>(); }
    abilities::LunaLucentBeam LucentBeam() const noexcept { return GetAbility<abilities::LunaLucentBeam>(); }
    abilities::LunaLunarBlessing LunarBlessing() const noexcept { return GetAbility<abilities::LunaLunarBlessing>(); }
    abilities::LunaLunarGrace LunarGrace() const noexcept { return GetAbility<abilities::LunaLunarGrace>(); }
    abilities::LunaLunarOrbit LunarOrbit() const noexcept { return GetAbility<abilities::LunaLunarOrbit>(); }
    abilities::LunaMoonGlaive MoonGlaive() const noexcept { return GetAbility<abilities::LunaMoonGlaive>(); }
    abilities::LunaSelemenesFavor SelemenesFavor() const noexcept { return GetAbility<abilities::LunaSelemenesFavor>(); }
};
static_assert(sizeof(Luna) == sizeof(CHero) && __is_trivially_copyable(Luna), "Luna must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
