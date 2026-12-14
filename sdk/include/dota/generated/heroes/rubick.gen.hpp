#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Rubick (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/rubick.gen.hpp"

namespace dota::heroes {

class Rubick : public HeroOf<Rubick, HeroId::Rubick> {
public:
    using Base = HeroOf<Rubick, HeroId::Rubick>;
    using Base::Base;
    WorldPos TolenAbilityColorHSV1() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_stolenAbilityColorHSV1); } // m_stolenAbilityColorHSV1
    WorldPos TolenAbilityColorHSV2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_stolenAbilityColorHSV2); } // m_stolenAbilityColorHSV2
    WorldPos TolenAbilityFXColorHSV() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_stolenAbilityFXColorHSV); } // m_stolenAbilityFXColorHSV
    bool HasInitializedAbilityColors() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasInitializedAbilityColors); } // m_bHasInitializedAbilityColors
    WorldPos TartAbilityColorHSV1() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_startAbilityColorHSV1); } // m_startAbilityColorHSV1
    WorldPos TartAbilityColorHSV2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_startAbilityColorHSV2); } // m_startAbilityColorHSV2
    WorldPos TartAbilityFXColorHSV() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_startAbilityFXColorHSV); } // m_startAbilityFXColorHSV
    WorldPos UrrAbilityColorHSV1() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_currAbilityColorHSV1); } // m_currAbilityColorHSV1
    WorldPos UrrAbilityColorHSV2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_currAbilityColorHSV2); } // m_currAbilityColorHSV2
    WorldPos UrrAbilityFXColorHSV() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_currAbilityFXColorHSV); } // m_currAbilityFXColorHSV
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flStartTime); } // m_flStartTime
    abilities::RubickArcaneSupremacy ArcaneSupremacy() const noexcept { return GetAbility<abilities::RubickArcaneSupremacy>(); }
    abilities::RubickEmpty1 Empty1() const noexcept { return GetAbility<abilities::RubickEmpty1>(); }
    abilities::RubickEmpty2 Empty2() const noexcept { return GetAbility<abilities::RubickEmpty2>(); }
    abilities::RubickFadeBolt FadeBolt() const noexcept { return GetAbility<abilities::RubickFadeBolt>(); }
    abilities::RubickHidden1 Hidden1() const noexcept { return GetAbility<abilities::RubickHidden1>(); }
    abilities::RubickHidden2 Hidden2() const noexcept { return GetAbility<abilities::RubickHidden2>(); }
    abilities::RubickHidden3 Hidden3() const noexcept { return GetAbility<abilities::RubickHidden3>(); }
    abilities::RubickMightAndMagus MightAndMagus() const noexcept { return GetAbility<abilities::RubickMightAndMagus>(); }
    abilities::RubickNullField NullField() const noexcept { return GetAbility<abilities::RubickNullField>(); }
    abilities::RubickSpellSteal SpellSteal() const noexcept { return GetAbility<abilities::RubickSpellSteal>(); }
    abilities::RubickTelekinesis Telekinesis() const noexcept { return GetAbility<abilities::RubickTelekinesis>(); }
    abilities::RubickTelekinesisLand TelekinesisLand() const noexcept { return GetAbility<abilities::RubickTelekinesisLand>(); }
    abilities::RubickTelekinesisLandSelf TelekinesisLandSelf() const noexcept { return GetAbility<abilities::RubickTelekinesisLandSelf>(); }
};
static_assert(sizeof(Rubick) == sizeof(CHero) && __is_trivially_copyable(Rubick), "Rubick must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
