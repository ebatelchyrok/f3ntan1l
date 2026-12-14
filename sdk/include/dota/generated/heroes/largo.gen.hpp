#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Largo (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/largo.gen.hpp"

namespace dota::heroes {

class Largo : public HeroOf<Largo, HeroId::Largo> {
public:
    using Base = HeroOf<Largo, HeroId::Largo>;
    using Base::Base;
    abilities::LargoAmphibianRhapsody AmphibianRhapsody() const noexcept { return GetAbility<abilities::LargoAmphibianRhapsody>(); }
    abilities::LargoCatchyLick CatchyLick() const noexcept { return GetAbility<abilities::LargoCatchyLick>(); }
    abilities::LargoCroakOfGenius CroakOfGenius() const noexcept { return GetAbility<abilities::LargoCroakOfGenius>(); }
    abilities::LargoEncore Encore() const noexcept { return GetAbility<abilities::LargoEncore>(); }
    abilities::LargoFrogstomp Frogstomp() const noexcept { return GetAbility<abilities::LargoFrogstomp>(); }
    abilities::LargoSongDoubleTime SongDoubleTime() const noexcept { return GetAbility<abilities::LargoSongDoubleTime>(); }
    abilities::LargoSongFightSong SongFightSong() const noexcept { return GetAbility<abilities::LargoSongFightSong>(); }
    abilities::LargoSongGoodVibrations SongGoodVibrations() const noexcept { return GetAbility<abilities::LargoSongGoodVibrations>(); }
};
static_assert(sizeof(Largo) == sizeof(CHero) && __is_trivially_copyable(Largo), "Largo must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
