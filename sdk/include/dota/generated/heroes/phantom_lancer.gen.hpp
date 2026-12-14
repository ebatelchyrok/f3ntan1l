#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero PhantomLancer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/phantom_lancer.gen.hpp"

namespace dota::heroes {

class PhantomLancer : public HeroOf<PhantomLancer, HeroId::PhantomLancer> {
public:
    using Base = HeroOf<PhantomLancer, HeroId::PhantomLancer>;
    using Base::Base;
    bool InventoryEnabled() const noexcept { return ReadField<bool>(schema::FieldId::m_bInventoryEnabled); } // m_bInventoryEnabled
    abilities::PhantomLancerDoppelwalk Doppelwalk() const noexcept { return GetAbility<abilities::PhantomLancerDoppelwalk>(); }
    abilities::PhantomLancerJuxtapose Juxtapose() const noexcept { return GetAbility<abilities::PhantomLancerJuxtapose>(); }
    abilities::PhantomLancerPhantomEdge PhantomEdge() const noexcept { return GetAbility<abilities::PhantomLancerPhantomEdge>(); }
    abilities::PhantomLancerSpiritLance SpiritLance() const noexcept { return GetAbility<abilities::PhantomLancerSpiritLance>(); }
};
static_assert(sizeof(PhantomLancer) == sizeof(CHero) && __is_trivially_copyable(PhantomLancer), "PhantomLancer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
