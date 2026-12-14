#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero SkeletonKing (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/skeleton_king.gen.hpp"

namespace dota::heroes {

class SkeletonKing : public HeroOf<SkeletonKing, HeroId::SkeletonKing> {
public:
    using Base = HeroOf<SkeletonKing, HeroId::SkeletonKing>;
    using Base::Base;
    int32_t SkeletonWarriors() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSkeletonWarriors); } // m_nSkeletonWarriors
    abilities::SkeletonKingBoneGuard BoneGuard() const noexcept { return GetAbility<abilities::SkeletonKingBoneGuard>(); }
    abilities::SkeletonKingHellfireBlast HellfireBlast() const noexcept { return GetAbility<abilities::SkeletonKingHellfireBlast>(); }
    abilities::SkeletonKingMortalStrike MortalStrike() const noexcept { return GetAbility<abilities::SkeletonKingMortalStrike>(); }
    abilities::SkeletonKingReincarnation Reincarnation() const noexcept { return GetAbility<abilities::SkeletonKingReincarnation>(); }
    abilities::SkeletonKingSpectralBlade SpectralBlade() const noexcept { return GetAbility<abilities::SkeletonKingSpectralBlade>(); }
    abilities::SkeletonKingVampiricAura VampiricAura() const noexcept { return GetAbility<abilities::SkeletonKingVampiricAura>(); }
    abilities::SkeletonKingVampiricSpirit VampiricSpirit() const noexcept { return GetAbility<abilities::SkeletonKingVampiricSpirit>(); }
};
static_assert(sizeof(SkeletonKing) == sizeof(CHero) && __is_trivially_copyable(SkeletonKing), "SkeletonKing must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
