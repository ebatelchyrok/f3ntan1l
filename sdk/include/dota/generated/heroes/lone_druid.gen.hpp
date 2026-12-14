#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero LoneDruid (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/lone_druid.gen.hpp"

namespace dota::heroes {

class LoneDruid : public HeroOf<LoneDruid, HeroId::LoneDruid> {
public:
    using Base = HeroOf<LoneDruid, HeroId::LoneDruid>;
    using Base::Base;
    abilities::LoneDruidEntanglingClaws EntanglingClaws() const noexcept { return GetAbility<abilities::LoneDruidEntanglingClaws>(); }
    abilities::LoneDruidRabid Rabid() const noexcept { return GetAbility<abilities::LoneDruidRabid>(); }
    abilities::LoneDruidSavageRoar SavageRoar() const noexcept { return GetAbility<abilities::LoneDruidSavageRoar>(); }
    abilities::LoneDruidSavageRoarBear SavageRoarBear() const noexcept { return GetAbility<abilities::LoneDruidSavageRoarBear>(); }
    abilities::LoneDruidSpiritBear SpiritBear() const noexcept { return GetAbility<abilities::LoneDruidSpiritBear>(); }
    abilities::LoneDruidSpiritBearDefender SpiritBearDefender() const noexcept { return GetAbility<abilities::LoneDruidSpiritBearDefender>(); }
    abilities::LoneDruidSpiritBearDemolish SpiritBearDemolish() const noexcept { return GetAbility<abilities::LoneDruidSpiritBearDemolish>(); }
    abilities::LoneDruidSpiritBearEntangle SpiritBearEntangle() const noexcept { return GetAbility<abilities::LoneDruidSpiritBearEntangle>(); }
    abilities::LoneDruidSpiritBearFetch SpiritBearFetch() const noexcept { return GetAbility<abilities::LoneDruidSpiritBearFetch>(); }
    abilities::LoneDruidSpiritBearReturn SpiritBearReturn() const noexcept { return GetAbility<abilities::LoneDruidSpiritBearReturn>(); }
    abilities::LoneDruidSpiritBearSpiritLink SpiritBearSpiritLink() const noexcept { return GetAbility<abilities::LoneDruidSpiritBearSpiritLink>(); }
    abilities::LoneDruidSpiritLink SpiritLink() const noexcept { return GetAbility<abilities::LoneDruidSpiritLink>(); }
    abilities::LoneDruidTrueForm TrueForm() const noexcept { return GetAbility<abilities::LoneDruidTrueForm>(); }
    abilities::LoneDruidTrueFormBattleCry TrueFormBattleCry() const noexcept { return GetAbility<abilities::LoneDruidTrueFormBattleCry>(); }
    abilities::LoneDruidTrueFormDruid TrueFormDruid() const noexcept { return GetAbility<abilities::LoneDruidTrueFormDruid>(); }
};
static_assert(sizeof(LoneDruid) == sizeof(CHero) && __is_trivially_copyable(LoneDruid), "LoneDruid must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
