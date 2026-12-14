#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Pangolier (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/pangolier.gen.hpp"

namespace dota::heroes {

class Pangolier : public HeroOf<Pangolier, HeroId::Pangolier> {
public:
    using Base = HeroOf<Pangolier, HeroId::Pangolier>;
    using Base::Base;
    abilities::PangolierFortuneFavorsTheBold FortuneFavorsTheBold() const noexcept { return GetAbility<abilities::PangolierFortuneFavorsTheBold>(); }
    abilities::PangolierGyroshell Gyroshell() const noexcept { return GetAbility<abilities::PangolierGyroshell>(); }
    abilities::PangolierGyroshellStop GyroshellStop() const noexcept { return GetAbility<abilities::PangolierGyroshellStop>(); }
    abilities::PangolierHeartpiercer Heartpiercer() const noexcept { return GetAbility<abilities::PangolierHeartpiercer>(); }
    abilities::PangolierLuckyShot LuckyShot() const noexcept { return GetAbility<abilities::PangolierLuckyShot>(); }
    abilities::PangolierRollup Rollup() const noexcept { return GetAbility<abilities::PangolierRollup>(); }
    abilities::PangolierRollupStop RollupStop() const noexcept { return GetAbility<abilities::PangolierRollupStop>(); }
    abilities::PangolierShieldCrash ShieldCrash() const noexcept { return GetAbility<abilities::PangolierShieldCrash>(); }
    abilities::PangolierSwashbuckle Swashbuckle() const noexcept { return GetAbility<abilities::PangolierSwashbuckle>(); }
};
static_assert(sizeof(Pangolier) == sizeof(CHero) && __is_trivially_copyable(Pangolier), "Pangolier must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
