#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Medusa (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/medusa.gen.hpp"

namespace dota::heroes {

class Medusa : public HeroOf<Medusa, HeroId::Medusa> {
public:
    using Base = HeroOf<Medusa, HeroId::Medusa>;
    using Base::Base;
    abilities::MedusaColdBlooded ColdBlooded() const noexcept { return GetAbility<abilities::MedusaColdBlooded>(); }
    abilities::MedusaGorgonGrasp GorgonGrasp() const noexcept { return GetAbility<abilities::MedusaGorgonGrasp>(); }
    abilities::MedusaManaShield ManaShield() const noexcept { return GetAbility<abilities::MedusaManaShield>(); }
    abilities::MedusaMysticSnake MysticSnake() const noexcept { return GetAbility<abilities::MedusaMysticSnake>(); }
    abilities::MedusaSplitShot SplitShot() const noexcept { return GetAbility<abilities::MedusaSplitShot>(); }
    abilities::MedusaStoneGaze StoneGaze() const noexcept { return GetAbility<abilities::MedusaStoneGaze>(); }
    abilities::MedusaVenomedVolley VenomedVolley() const noexcept { return GetAbility<abilities::MedusaVenomedVolley>(); }
};
static_assert(sizeof(Medusa) == sizeof(CHero) && __is_trivially_copyable(Medusa), "Medusa must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
