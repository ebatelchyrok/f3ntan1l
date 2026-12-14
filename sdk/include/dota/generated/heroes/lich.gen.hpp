#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Lich (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/lich.gen.hpp"

namespace dota::heroes {

class Lich : public HeroOf<Lich, HeroId::Lich> {
public:
    using Base = HeroOf<Lich, HeroId::Lich>;
    using Base::Base;
    abilities::LichChainFrost ChainFrost() const noexcept { return GetAbility<abilities::LichChainFrost>(); }
    abilities::LichDarkSorcery DarkSorcery() const noexcept { return GetAbility<abilities::LichDarkSorcery>(); }
    abilities::LichDeathCharge DeathCharge() const noexcept { return GetAbility<abilities::LichDeathCharge>(); }
    abilities::LichFrostArmor FrostArmor() const noexcept { return GetAbility<abilities::LichFrostArmor>(); }
    abilities::LichFrostAura FrostAura() const noexcept { return GetAbility<abilities::LichFrostAura>(); }
    abilities::LichFrostNova FrostNova() const noexcept { return GetAbility<abilities::LichFrostNova>(); }
    abilities::LichFrostShield FrostShield() const noexcept { return GetAbility<abilities::LichFrostShield>(); }
    abilities::LichIceSpire IceSpire() const noexcept { return GetAbility<abilities::LichIceSpire>(); }
    abilities::LichInnateChainFrostBounces InnateChainFrostBounces() const noexcept { return GetAbility<abilities::LichInnateChainFrostBounces>(); }
    abilities::LichInnateChainFrostProjectileSpeed InnateChainFrostProjectileSpeed() const noexcept { return GetAbility<abilities::LichInnateChainFrostProjectileSpeed>(); }
    abilities::LichSinisterGaze SinisterGaze() const noexcept { return GetAbility<abilities::LichSinisterGaze>(); }
    abilities::LichVariantIceRite VariantIceRite() const noexcept { return GetAbility<abilities::LichVariantIceRite>(); }
};
static_assert(sizeof(Lich) == sizeof(CHero) && __is_trivially_copyable(Lich), "Lich must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
