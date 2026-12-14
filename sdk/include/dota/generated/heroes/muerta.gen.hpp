#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Muerta (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/muerta.gen.hpp"

namespace dota::heroes {

class Muerta : public HeroOf<Muerta, HeroId::Muerta> {
public:
    using Base = HeroOf<Muerta, HeroId::Muerta>;
    using Base::Base;
    Handle DoubleShotTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hDoubleShotTarget); } // m_hDoubleShotTarget
    QAngle StartAngle() const noexcept { return ReadField<QAngle>(schema::FieldId::m_qStartAngle); } // m_qStartAngle
    abilities::MuertaDeadShot DeadShot() const noexcept { return GetAbility<abilities::MuertaDeadShot>(); }
    abilities::MuertaGraveTracker GraveTracker() const noexcept { return GetAbility<abilities::MuertaGraveTracker>(); }
    abilities::MuertaGraveVisitation GraveVisitation() const noexcept { return GetAbility<abilities::MuertaGraveVisitation>(); }
    abilities::MuertaGunslinger Gunslinger() const noexcept { return GetAbility<abilities::MuertaGunslinger>(); }
    abilities::MuertaOfrenda Ofrenda() const noexcept { return GetAbility<abilities::MuertaOfrenda>(); }
    abilities::MuertaOfrendaDestroy OfrendaDestroy() const noexcept { return GetAbility<abilities::MuertaOfrendaDestroy>(); }
    abilities::MuertaPartingShot PartingShot() const noexcept { return GetAbility<abilities::MuertaPartingShot>(); }
    abilities::MuertaPierceTheVeil PierceTheVeil() const noexcept { return GetAbility<abilities::MuertaPierceTheVeil>(); }
    abilities::MuertaSpectralSlug SpectralSlug() const noexcept { return GetAbility<abilities::MuertaSpectralSlug>(); }
    abilities::MuertaSupernatural Supernatural() const noexcept { return GetAbility<abilities::MuertaSupernatural>(); }
    abilities::MuertaTheCalling TheCalling() const noexcept { return GetAbility<abilities::MuertaTheCalling>(); }
};
static_assert(sizeof(Muerta) == sizeof(CHero) && __is_trivially_copyable(Muerta), "Muerta must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
