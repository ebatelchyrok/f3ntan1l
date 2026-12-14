#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero ChaosKnight (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/chaos_knight.gen.hpp"

namespace dota::heroes {

class ChaosKnight : public HeroOf<ChaosKnight, HeroId::ChaosKnight> {
public:
    using Base = HeroOf<ChaosKnight, HeroId::ChaosKnight>;
    using Base::Base;
    abilities::ChaosKnightChaosBolt ChaosBolt() const noexcept { return GetAbility<abilities::ChaosKnightChaosBolt>(); }
    abilities::ChaosKnightChaosStrike ChaosStrike() const noexcept { return GetAbility<abilities::ChaosKnightChaosStrike>(); }
    abilities::ChaosKnightInnateSpellRefund InnateSpellRefund() const noexcept { return GetAbility<abilities::ChaosKnightInnateSpellRefund>(); }
    abilities::ChaosKnightPhantasm Phantasm() const noexcept { return GetAbility<abilities::ChaosKnightPhantasm>(); }
    abilities::ChaosKnightPhantasmagoria Phantasmagoria() const noexcept { return GetAbility<abilities::ChaosKnightPhantasmagoria>(); }
    abilities::ChaosKnightRealityRift RealityRift() const noexcept { return GetAbility<abilities::ChaosKnightRealityRift>(); }
    abilities::ChaosKnightReinsOfChaos ReinsOfChaos() const noexcept { return GetAbility<abilities::ChaosKnightReinsOfChaos>(); }
};
static_assert(sizeof(ChaosKnight) == sizeof(CHero) && __is_trivially_copyable(ChaosKnight), "ChaosKnight must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
