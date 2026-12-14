#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Puck (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/puck.gen.hpp"

namespace dota::heroes {

class Puck : public HeroOf<Puck, HeroId::Puck> {
public:
    using Base = HeroOf<Puck, HeroId::Puck>;
    using Base::Base;
    abilities::PuckDreamCoil DreamCoil() const noexcept { return GetAbility<abilities::PuckDreamCoil>(); }
    abilities::PuckEtherealJaunt EtherealJaunt() const noexcept { return GetAbility<abilities::PuckEtherealJaunt>(); }
    abilities::PuckIllusoryOrb IllusoryOrb() const noexcept { return GetAbility<abilities::PuckIllusoryOrb>(); }
    abilities::PuckPhaseShift PhaseShift() const noexcept { return GetAbility<abilities::PuckPhaseShift>(); }
    abilities::PuckPuckish Puckish() const noexcept { return GetAbility<abilities::PuckPuckish>(); }
    abilities::PuckWaningRift WaningRift() const noexcept { return GetAbility<abilities::PuckWaningRift>(); }
};
static_assert(sizeof(Puck) == sizeof(CHero) && __is_trivially_copyable(Puck), "Puck must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
