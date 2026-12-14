#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero NagaSiren (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/naga_siren.gen.hpp"

namespace dota::heroes {

class NagaSiren : public HeroOf<NagaSiren, HeroId::NagaSiren> {
public:
    using Base = HeroOf<NagaSiren, HeroId::NagaSiren>;
    using Base::Base;
    abilities::NagaSirenCrit Crit() const noexcept { return GetAbility<abilities::NagaSirenCrit>(); }
    abilities::NagaSirenDeluge Deluge() const noexcept { return GetAbility<abilities::NagaSirenDeluge>(); }
    abilities::NagaSirenEelskin Eelskin() const noexcept { return GetAbility<abilities::NagaSirenEelskin>(); }
    abilities::NagaSirenEnsnare Ensnare() const noexcept { return GetAbility<abilities::NagaSirenEnsnare>(); }
    abilities::NagaSirenMirrorImage MirrorImage() const noexcept { return GetAbility<abilities::NagaSirenMirrorImage>(); }
    abilities::NagaSirenReelIn ReelIn() const noexcept { return GetAbility<abilities::NagaSirenReelIn>(); }
    abilities::NagaSirenRipTide RipTide() const noexcept { return GetAbility<abilities::NagaSirenRipTide>(); }
    abilities::NagaSirenSongOfTheSiren SongOfTheSiren() const noexcept { return GetAbility<abilities::NagaSirenSongOfTheSiren>(); }
    abilities::NagaSirenSongOfTheSirenCancel SongOfTheSirenCancel() const noexcept { return GetAbility<abilities::NagaSirenSongOfTheSirenCancel>(); }
};
static_assert(sizeof(NagaSiren) == sizeof(CHero) && __is_trivially_copyable(NagaSiren), "NagaSiren must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
