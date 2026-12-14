#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero AbyssalUnderlord (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/abyssal_underlord.gen.hpp"

namespace dota::heroes {

class AbyssalUnderlord : public HeroOf<AbyssalUnderlord, HeroId::AbyssalUnderlord> {
public:
    using Base = HeroOf<AbyssalUnderlord, HeroId::AbyssalUnderlord>;
    using Base::Base;
    int32_t RangeFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iRangeFX); } // m_iRangeFX
    abilities::AbyssalUnderlordAbyssalHorde AbyssalHorde() const noexcept { return GetAbility<abilities::AbyssalUnderlordAbyssalHorde>(); }
    abilities::AbyssalUnderlordAtrophyAura AtrophyAura() const noexcept { return GetAbility<abilities::AbyssalUnderlordAtrophyAura>(); }
    abilities::AbyssalUnderlordCancelDarkRift CancelDarkRift() const noexcept { return GetAbility<abilities::AbyssalUnderlordCancelDarkRift>(); }
    abilities::AbyssalUnderlordDarkPortal DarkPortal() const noexcept { return GetAbility<abilities::AbyssalUnderlordDarkPortal>(); }
    abilities::AbyssalUnderlordDarkRift DarkRift() const noexcept { return GetAbility<abilities::AbyssalUnderlordDarkRift>(); }
    abilities::AbyssalUnderlordFirestorm Firestorm() const noexcept { return GetAbility<abilities::AbyssalUnderlordFirestorm>(); }
    abilities::AbyssalUnderlordPitOfMalice PitOfMalice() const noexcept { return GetAbility<abilities::AbyssalUnderlordPitOfMalice>(); }
    abilities::AbyssalUnderlordRaidBoss RaidBoss() const noexcept { return GetAbility<abilities::AbyssalUnderlordRaidBoss>(); }
};
static_assert(sizeof(AbyssalUnderlord) == sizeof(CHero) && __is_trivially_copyable(AbyssalUnderlord), "AbyssalUnderlord must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
