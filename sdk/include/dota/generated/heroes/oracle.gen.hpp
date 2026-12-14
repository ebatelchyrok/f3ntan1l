#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Oracle (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/oracle.gen.hpp"

namespace dota::heroes {

class Oracle : public HeroOf<Oracle, HeroId::Oracle> {
public:
    using Base = HeroOf<Oracle, HeroId::Oracle>;
    using Base::Base;
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    abilities::OracleClairvoyantCure ClairvoyantCure() const noexcept { return GetAbility<abilities::OracleClairvoyantCure>(); }
    abilities::OracleClairvoyantCurse ClairvoyantCurse() const noexcept { return GetAbility<abilities::OracleClairvoyantCurse>(); }
    abilities::OracleFalsePromise FalsePromise() const noexcept { return GetAbility<abilities::OracleFalsePromise>(); }
    abilities::OracleFatesEdict FatesEdict() const noexcept { return GetAbility<abilities::OracleFatesEdict>(); }
    abilities::OracleFortunesEnd FortunesEnd() const noexcept { return GetAbility<abilities::OracleFortunesEnd>(); }
    abilities::OraclePrognosticate Prognosticate() const noexcept { return GetAbility<abilities::OraclePrognosticate>(); }
    abilities::OraclePurifyingFlames PurifyingFlames() const noexcept { return GetAbility<abilities::OraclePurifyingFlames>(); }
    abilities::OracleRainOfDestiny RainOfDestiny() const noexcept { return GetAbility<abilities::OracleRainOfDestiny>(); }
};
static_assert(sizeof(Oracle) == sizeof(CHero) && __is_trivially_copyable(Oracle), "Oracle must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
