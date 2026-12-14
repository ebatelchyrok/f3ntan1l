#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Spectre (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/spectre.gen.hpp"

namespace dota::heroes {

class Spectre : public HeroOf<Spectre, HeroId::Spectre> {
public:
    using Base = HeroOf<Spectre, HeroId::Spectre>;
    using Base::Base;
    uint8_t CurrentArcanaKillStreak() const noexcept { return ReadField<uint8_t>(schema::FieldId::m_unCurrentArcanaKillStreak); } // m_unCurrentArcanaKillStreak
    uint8_t BestArcanaKillStreak() const noexcept { return ReadField<uint8_t>(schema::FieldId::m_unBestArcanaKillStreak); } // m_unBestArcanaKillStreak
    bool ArcanaKillstreakRecordBroken() const noexcept { return ReadField<bool>(schema::FieldId::m_bArcanaKillstreakRecordBroken); } // m_bArcanaKillstreakRecordBroken
    int32_t VictimPlayerID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nVictimPlayerID); } // m_nVictimPlayerID
    bool ArcanaKillstreakCompleted() const noexcept { return ReadField<bool>(schema::FieldId::m_bArcanaKillstreakCompleted); } // m_bArcanaKillstreakCompleted
    abilities::SpectreDesolate Desolate() const noexcept { return GetAbility<abilities::SpectreDesolate>(); }
    abilities::SpectreDispersion Dispersion() const noexcept { return GetAbility<abilities::SpectreDispersion>(); }
    abilities::SpectreHaunt Haunt() const noexcept { return GetAbility<abilities::SpectreHaunt>(); }
    abilities::SpectreHauntSingle HauntSingle() const noexcept { return GetAbility<abilities::SpectreHauntSingle>(); }
    abilities::SpectreReality Reality() const noexcept { return GetAbility<abilities::SpectreReality>(); }
    abilities::SpectreSpectral Spectral() const noexcept { return GetAbility<abilities::SpectreSpectral>(); }
    abilities::SpectreSpectralDagger SpectralDagger() const noexcept { return GetAbility<abilities::SpectreSpectralDagger>(); }
};
static_assert(sizeof(Spectre) == sizeof(CHero) && __is_trivially_copyable(Spectre), "Spectre must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
