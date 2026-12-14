#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Wisp (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/wisp.gen.hpp"

namespace dota::heroes {

class Wisp : public HeroOf<Wisp, HeroId::Wisp> {
public:
    using Base = HeroOf<Wisp, HeroId::Wisp>;
    using Base::Base;
    bool ParticleHexed() const noexcept { return ReadField<bool>(schema::FieldId::m_bParticleHexed); } // m_bParticleHexed
    bool ParticleStunned() const noexcept { return ReadField<bool>(schema::FieldId::m_bParticleStunned); } // m_bParticleStunned
    bool DetermineAmbientEffect() const noexcept { return ReadField<bool>(schema::FieldId::m_bDetermineAmbientEffect); } // m_bDetermineAmbientEffect
    float PrevHealth() const noexcept { return ReadField<float>(schema::FieldId::m_flPrevHealth); } // m_flPrevHealth
    int32_t AmbientFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAmbientFXIndex); } // m_nAmbientFXIndex
    int32_t StunnedFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nStunnedFXIndex); } // m_nStunnedFXIndex
    int32_t TalkFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTalkFXIndex); } // m_nTalkFXIndex
    int32_t IllusionFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nIllusionFXIndex); } // m_nIllusionFXIndex
    abilities::WispEssenceConduction EssenceConduction() const noexcept { return GetAbility<abilities::WispEssenceConduction>(); }
    abilities::WispOvercharge Overcharge() const noexcept { return GetAbility<abilities::WispOvercharge>(); }
    abilities::WispRelocate Relocate() const noexcept { return GetAbility<abilities::WispRelocate>(); }
    abilities::WispSightSeer SightSeer() const noexcept { return GetAbility<abilities::WispSightSeer>(); }
    abilities::WispSpirits Spirits() const noexcept { return GetAbility<abilities::WispSpirits>(); }
    abilities::WispSpiritsIn SpiritsIn() const noexcept { return GetAbility<abilities::WispSpiritsIn>(); }
    abilities::WispSpiritsOut SpiritsOut() const noexcept { return GetAbility<abilities::WispSpiritsOut>(); }
    abilities::WispTether Tether() const noexcept { return GetAbility<abilities::WispTether>(); }
    abilities::WispTetherBreak TetherBreak() const noexcept { return GetAbility<abilities::WispTetherBreak>(); }
};
static_assert(sizeof(Wisp) == sizeof(CHero) && __is_trivially_copyable(Wisp), "Wisp must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
