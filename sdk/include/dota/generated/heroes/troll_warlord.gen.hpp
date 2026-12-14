#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero TrollWarlord (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/troll_warlord.gen.hpp"

namespace dota::heroes {

class TrollWarlord : public HeroOf<TrollWarlord, HeroId::TrollWarlord> {
public:
    using Base = HeroOf<TrollWarlord, HeroId::TrollWarlord>;
    using Base::Base;
    abilities::TrollWarlordBattleTrance BattleTrance() const noexcept { return GetAbility<abilities::TrollWarlordBattleTrance>(); }
    abilities::TrollWarlordBerserkersRage BerserkersRage() const noexcept { return GetAbility<abilities::TrollWarlordBerserkersRage>(); }
    abilities::TrollWarlordFervor Fervor() const noexcept { return GetAbility<abilities::TrollWarlordFervor>(); }
    abilities::TrollWarlordInnateMasterful InnateMasterful() const noexcept { return GetAbility<abilities::TrollWarlordInnateMasterful>(); }
    abilities::TrollWarlordInnateUnflinching InnateUnflinching() const noexcept { return GetAbility<abilities::TrollWarlordInnateUnflinching>(); }
    abilities::TrollWarlordRampage Rampage() const noexcept { return GetAbility<abilities::TrollWarlordRampage>(); }
    abilities::TrollWarlordScepter Scepter() const noexcept { return GetAbility<abilities::TrollWarlordScepter>(); }
    abilities::TrollWarlordSwitchStance SwitchStance() const noexcept { return GetAbility<abilities::TrollWarlordSwitchStance>(); }
    abilities::TrollWarlordWhirlingAxesMelee WhirlingAxesMelee() const noexcept { return GetAbility<abilities::TrollWarlordWhirlingAxesMelee>(); }
    abilities::TrollWarlordWhirlingAxesRanged WhirlingAxesRanged() const noexcept { return GetAbility<abilities::TrollWarlordWhirlingAxesRanged>(); }
};
static_assert(sizeof(TrollWarlord) == sizeof(CHero) && __is_trivially_copyable(TrollWarlord), "TrollWarlord must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
