#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Earthshaker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/earthshaker.gen.hpp"

namespace dota::heroes {

class Earthshaker : public HeroOf<Earthshaker, HeroId::Earthshaker> {
public:
    using Base = HeroOf<Earthshaker, HeroId::Earthshaker>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::EarthshakerAftershock Aftershock() const noexcept { return GetAbility<abilities::EarthshakerAftershock>(); }
    abilities::EarthshakerEchoSlam EchoSlam() const noexcept { return GetAbility<abilities::EarthshakerEchoSlam>(); }
    abilities::EarthshakerEnchantTotem EnchantTotem() const noexcept { return GetAbility<abilities::EarthshakerEnchantTotem>(); }
    abilities::EarthshakerFissure Fissure() const noexcept { return GetAbility<abilities::EarthshakerFissure>(); }
    abilities::EarthshakerSlugger Slugger() const noexcept { return GetAbility<abilities::EarthshakerSlugger>(); }
};
static_assert(sizeof(Earthshaker) == sizeof(CHero) && __is_trivially_copyable(Earthshaker), "Earthshaker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
