#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Bloodseeker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/bloodseeker.gen.hpp"

namespace dota::heroes {

class Bloodseeker : public HeroOf<Bloodseeker, HeroId::Bloodseeker> {
public:
    using Base = HeroOf<Bloodseeker, HeroId::Bloodseeker>;
    using Base::Base;
    abilities::BloodseekerBloodBath BloodBath() const noexcept { return GetAbility<abilities::BloodseekerBloodBath>(); }
    abilities::BloodseekerBloodMist BloodMist() const noexcept { return GetAbility<abilities::BloodseekerBloodMist>(); }
    abilities::BloodseekerBloodrage Bloodrage() const noexcept { return GetAbility<abilities::BloodseekerBloodrage>(); }
    abilities::BloodseekerRupture Rupture() const noexcept { return GetAbility<abilities::BloodseekerRupture>(); }
    abilities::BloodseekerSanguivore Sanguivore() const noexcept { return GetAbility<abilities::BloodseekerSanguivore>(); }
    abilities::BloodseekerThirst Thirst() const noexcept { return GetAbility<abilities::BloodseekerThirst>(); }
};
static_assert(sizeof(Bloodseeker) == sizeof(CHero) && __is_trivially_copyable(Bloodseeker), "Bloodseeker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
