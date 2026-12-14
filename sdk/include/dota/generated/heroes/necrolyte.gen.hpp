#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Necrolyte (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/necrolyte.gen.hpp"

namespace dota::heroes {

class Necrolyte : public HeroOf<Necrolyte, HeroId::Necrolyte> {
public:
    using Base = HeroOf<Necrolyte, HeroId::Necrolyte>;
    using Base::Base;
    abilities::NecrolyteDeathPulse DeathPulse() const noexcept { return GetAbility<abilities::NecrolyteDeathPulse>(); }
    abilities::NecrolyteDeathSeeker DeathSeeker() const noexcept { return GetAbility<abilities::NecrolyteDeathSeeker>(); }
    abilities::NecrolyteGhostShroud GhostShroud() const noexcept { return GetAbility<abilities::NecrolyteGhostShroud>(); }
    abilities::NecrolyteHeartstopperAura HeartstopperAura() const noexcept { return GetAbility<abilities::NecrolyteHeartstopperAura>(); }
    abilities::NecrolyteReapersScythe ReapersScythe() const noexcept { return GetAbility<abilities::NecrolyteReapersScythe>(); }
    abilities::NecrolyteSadist Sadist() const noexcept { return GetAbility<abilities::NecrolyteSadist>(); }
    abilities::NecrolyteSadistStop SadistStop() const noexcept { return GetAbility<abilities::NecrolyteSadistStop>(); }
};
static_assert(sizeof(Necrolyte) == sizeof(CHero) && __is_trivially_copyable(Necrolyte), "Necrolyte must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
