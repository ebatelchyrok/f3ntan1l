#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero LifeStealer (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/life_stealer.gen.hpp"

namespace dota::heroes {

class LifeStealer : public HeroOf<LifeStealer, HeroId::LifeStealer> {
public:
    using Base = HeroOf<LifeStealer, HeroId::LifeStealer>;
    using Base::Base;
    abilities::LifeStealerAssimilate Assimilate() const noexcept { return GetAbility<abilities::LifeStealerAssimilate>(); }
    abilities::LifeStealerAssimilateEject AssimilateEject() const noexcept { return GetAbility<abilities::LifeStealerAssimilateEject>(); }
    abilities::LifeStealerConsume Consume() const noexcept { return GetAbility<abilities::LifeStealerConsume>(); }
    abilities::LifeStealerControl Control() const noexcept { return GetAbility<abilities::LifeStealerControl>(); }
    abilities::LifeStealerCorpseEater CorpseEater() const noexcept { return GetAbility<abilities::LifeStealerCorpseEater>(); }
    abilities::LifeStealerEmpty1 Empty1() const noexcept { return GetAbility<abilities::LifeStealerEmpty1>(); }
    abilities::LifeStealerEmpty2 Empty2() const noexcept { return GetAbility<abilities::LifeStealerEmpty2>(); }
    abilities::LifeStealerEmpty3 Empty3() const noexcept { return GetAbility<abilities::LifeStealerEmpty3>(); }
    abilities::LifeStealerEmpty4 Empty4() const noexcept { return GetAbility<abilities::LifeStealerEmpty4>(); }
    abilities::LifeStealerFeast Feast() const noexcept { return GetAbility<abilities::LifeStealerFeast>(); }
    abilities::LifeStealerGhoulFrenzy GhoulFrenzy() const noexcept { return GetAbility<abilities::LifeStealerGhoulFrenzy>(); }
    abilities::LifeStealerInfest Infest() const noexcept { return GetAbility<abilities::LifeStealerInfest>(); }
    abilities::LifeStealerOpenWounds OpenWounds() const noexcept { return GetAbility<abilities::LifeStealerOpenWounds>(); }
    abilities::LifeStealerRage Rage() const noexcept { return GetAbility<abilities::LifeStealerRage>(); }
    abilities::LifeStealerUnfettered Unfettered() const noexcept { return GetAbility<abilities::LifeStealerUnfettered>(); }
};
static_assert(sizeof(LifeStealer) == sizeof(CHero) && __is_trivially_copyable(LifeStealer), "LifeStealer must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
