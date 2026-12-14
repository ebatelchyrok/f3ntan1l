#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Kunkka (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/kunkka.gen.hpp"

namespace dota::heroes {

class Kunkka : public HeroOf<Kunkka, HeroId::Kunkka> {
public:
    using Base = HeroOf<Kunkka, HeroId::Kunkka>;
    using Base::Base;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    abilities::KunkkaAdmiralsRum AdmiralsRum() const noexcept { return GetAbility<abilities::KunkkaAdmiralsRum>(); }
    abilities::KunkkaGhostShipFireCannons GhostShipFireCannons() const noexcept { return GetAbility<abilities::KunkkaGhostShipFireCannons>(); }
    abilities::KunkkaGhostship Ghostship() const noexcept { return GetAbility<abilities::KunkkaGhostship>(); }
    abilities::KunkkaInnateKunkkasFlask InnateKunkkasFlask() const noexcept { return GetAbility<abilities::KunkkaInnateKunkkasFlask>(); }
    abilities::KunkkaInnateKunkkasSpyglass InnateKunkkasSpyglass() const noexcept { return GetAbility<abilities::KunkkaInnateKunkkasSpyglass>(); }
    abilities::KunkkaReturn Return() const noexcept { return GetAbility<abilities::KunkkaReturn>(); }
    abilities::KunkkaTidalWave TidalWave() const noexcept { return GetAbility<abilities::KunkkaTidalWave>(); }
    abilities::KunkkaTidebringer Tidebringer() const noexcept { return GetAbility<abilities::KunkkaTidebringer>(); }
    abilities::KunkkaTorrent Torrent() const noexcept { return GetAbility<abilities::KunkkaTorrent>(); }
    abilities::KunkkaTorrentStorm TorrentStorm() const noexcept { return GetAbility<abilities::KunkkaTorrentStorm>(); }
    abilities::KunkkaXMarksTheSpot XMarksTheSpot() const noexcept { return GetAbility<abilities::KunkkaXMarksTheSpot>(); }
};
static_assert(sizeof(Kunkka) == sizeof(CHero) && __is_trivially_copyable(Kunkka), "Kunkka must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
