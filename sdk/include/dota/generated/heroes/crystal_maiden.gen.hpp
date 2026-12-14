#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero CrystalMaiden (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/crystal_maiden.gen.hpp"

namespace dota::heroes {

class CrystalMaiden : public HeroOf<CrystalMaiden, HeroId::CrystalMaiden> {
public:
    using Base = HeroOf<CrystalMaiden, HeroId::CrystalMaiden>;
    using Base::Base;
    int32_t ParticleMouthIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iParticleMouthIndex); } // m_iParticleMouthIndex
    int32_t ParticleHandRIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iParticleHandRIndex); } // m_iParticleHandRIndex
    abilities::CrystalMaidenBlueheartFloe BlueheartFloe() const noexcept { return GetAbility<abilities::CrystalMaidenBlueheartFloe>(); }
    abilities::CrystalMaidenBrillianceAura BrillianceAura() const noexcept { return GetAbility<abilities::CrystalMaidenBrillianceAura>(); }
    abilities::CrystalMaidenCrystalClone CrystalClone() const noexcept { return GetAbility<abilities::CrystalMaidenCrystalClone>(); }
    abilities::CrystalMaidenCrystalNova CrystalNova() const noexcept { return GetAbility<abilities::CrystalMaidenCrystalNova>(); }
    abilities::CrystalMaidenFreezingField FreezingField() const noexcept { return GetAbility<abilities::CrystalMaidenFreezingField>(); }
    abilities::CrystalMaidenFreezingFieldStop FreezingFieldStop() const noexcept { return GetAbility<abilities::CrystalMaidenFreezingFieldStop>(); }
    abilities::CrystalMaidenFrostbite Frostbite() const noexcept { return GetAbility<abilities::CrystalMaidenFrostbite>(); }
    abilities::CrystalMaidenLetItGo LetItGo() const noexcept { return GetAbility<abilities::CrystalMaidenLetItGo>(); }
};
static_assert(sizeof(CrystalMaiden) == sizeof(CHero) && __is_trivially_copyable(CrystalMaiden), "CrystalMaiden must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
