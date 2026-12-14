#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Marci (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/marci.gen.hpp"

namespace dota::heroes {

class Marci : public HeroOf<Marci, HeroId::Marci> {
public:
    using Base = HeroOf<Marci, HeroId::Marci>;
    using Base::Base;
    abilities::MarciBodyguard Bodyguard() const noexcept { return GetAbility<abilities::MarciBodyguard>(); }
    abilities::MarciCompanionRun CompanionRun() const noexcept { return GetAbility<abilities::MarciCompanionRun>(); }
    abilities::MarciGrapple Grapple() const noexcept { return GetAbility<abilities::MarciGrapple>(); }
    abilities::MarciGuardian Guardian() const noexcept { return GetAbility<abilities::MarciGuardian>(); }
    abilities::MarciSpecialDelivery SpecialDelivery() const noexcept { return GetAbility<abilities::MarciSpecialDelivery>(); }
    abilities::MarciUnleash Unleash() const noexcept { return GetAbility<abilities::MarciUnleash>(); }
};
static_assert(sizeof(Marci) == sizeof(CHero) && __is_trivially_copyable(Marci), "Marci must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
