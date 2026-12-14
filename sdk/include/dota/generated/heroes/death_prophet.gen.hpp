#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero DeathProphet (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/death_prophet.gen.hpp"

namespace dota::heroes {

class DeathProphet : public HeroOf<DeathProphet, HeroId::DeathProphet> {
public:
    using Base = HeroOf<DeathProphet, HeroId::DeathProphet>;
    using Base::Base;
    abilities::DeathProphetCarrionSwarm CarrionSwarm() const noexcept { return GetAbility<abilities::DeathProphetCarrionSwarm>(); }
    abilities::DeathProphetExorcism Exorcism() const noexcept { return GetAbility<abilities::DeathProphetExorcism>(); }
    abilities::DeathProphetInnateHealingMastery InnateHealingMastery() const noexcept { return GetAbility<abilities::DeathProphetInnateHealingMastery>(); }
    abilities::DeathProphetSilence Silence() const noexcept { return GetAbility<abilities::DeathProphetSilence>(); }
    abilities::DeathProphetSpiritCollector SpiritCollector() const noexcept { return GetAbility<abilities::DeathProphetSpiritCollector>(); }
    abilities::DeathProphetSpiritSiphon SpiritSiphon() const noexcept { return GetAbility<abilities::DeathProphetSpiritSiphon>(); }
    abilities::DeathProphetWitchcraft Witchcraft() const noexcept { return GetAbility<abilities::DeathProphetWitchcraft>(); }
};
static_assert(sizeof(DeathProphet) == sizeof(CHero) && __is_trivially_copyable(DeathProphet), "DeathProphet must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
