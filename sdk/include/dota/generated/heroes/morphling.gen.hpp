#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Morphling (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/morphling.gen.hpp"

namespace dota::heroes {

class Morphling : public HeroOf<Morphling, HeroId::Morphling> {
public:
    using Base = HeroOf<Morphling, HeroId::Morphling>;
    using Base::Base;
    abilities::MorphlingAccumulation Accumulation() const noexcept { return GetAbility<abilities::MorphlingAccumulation>(); }
    abilities::MorphlingAdaptiveStrikeAgi AdaptiveStrikeAgi() const noexcept { return GetAbility<abilities::MorphlingAdaptiveStrikeAgi>(); }
    abilities::MorphlingAdaptiveStrikeStr AdaptiveStrikeStr() const noexcept { return GetAbility<abilities::MorphlingAdaptiveStrikeStr>(); }
    abilities::MorphlingEbb Ebb() const noexcept { return GetAbility<abilities::MorphlingEbb>(); }
    abilities::MorphlingFlow Flow() const noexcept { return GetAbility<abilities::MorphlingFlow>(); }
    abilities::MorphlingHybrid Hybrid() const noexcept { return GetAbility<abilities::MorphlingHybrid>(); }
    abilities::MorphlingMorph Morph() const noexcept { return GetAbility<abilities::MorphlingMorph>(); }
    abilities::MorphlingMorphAgi MorphAgi() const noexcept { return GetAbility<abilities::MorphlingMorphAgi>(); }
    abilities::MorphlingMorphReplicate MorphReplicate() const noexcept { return GetAbility<abilities::MorphlingMorphReplicate>(); }
    abilities::MorphlingMorphStr MorphStr() const noexcept { return GetAbility<abilities::MorphlingMorphStr>(); }
    abilities::MorphlingReplicate Replicate() const noexcept { return GetAbility<abilities::MorphlingReplicate>(); }
    abilities::MorphlingWaveform Waveform() const noexcept { return GetAbility<abilities::MorphlingWaveform>(); }
};
static_assert(sizeof(Morphling) == sizeof(CHero) && __is_trivially_copyable(Morphling), "Morphling must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
