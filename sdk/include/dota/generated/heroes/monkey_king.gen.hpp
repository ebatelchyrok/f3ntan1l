#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero MonkeyKing (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/monkey_king.gen.hpp"

namespace dota::heroes {

class MonkeyKing : public HeroOf<MonkeyKing, HeroId::MonkeyKing> {
public:
    using Base = HeroOf<MonkeyKing, HeroId::MonkeyKing>;
    using Base::Base;
    uint32_t TreeDisguise() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nTreeDisguise); } // m_nTreeDisguise
    uint32_t PerchedTree() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nPerchedTree); } // m_nPerchedTree
    Handle TreeDisguiseEnt() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTreeDisguiseEnt); } // m_hTreeDisguiseEnt
    WorldPos LastPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastPos); } // m_vLastPos
    bool IsOnCloud() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsOnCloud); } // m_bIsOnCloud
    float TotalDistOnCloud() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalDistOnCloud); } // m_fTotalDistOnCloud
    float TotalDistoffCloud() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalDistoffCloud); } // m_fTotalDistoffCloud
    float BackOnCloudThresh() const noexcept { return ReadField<float>(schema::FieldId::m_fBackOnCloudThresh); } // m_fBackOnCloudThresh
    abilities::MonkeyKingBoundlessStrike BoundlessStrike() const noexcept { return GetAbility<abilities::MonkeyKingBoundlessStrike>(); }
    abilities::MonkeyKingJinguMastery JinguMastery() const noexcept { return GetAbility<abilities::MonkeyKingJinguMastery>(); }
    abilities::MonkeyKingMischief Mischief() const noexcept { return GetAbility<abilities::MonkeyKingMischief>(); }
    abilities::MonkeyKingPrimalSpring PrimalSpring() const noexcept { return GetAbility<abilities::MonkeyKingPrimalSpring>(); }
    abilities::MonkeyKingPrimalSpringEarly PrimalSpringEarly() const noexcept { return GetAbility<abilities::MonkeyKingPrimalSpringEarly>(); }
    abilities::MonkeyKingTreeDance TreeDance() const noexcept { return GetAbility<abilities::MonkeyKingTreeDance>(); }
    abilities::MonkeyKingUntransform Untransform() const noexcept { return GetAbility<abilities::MonkeyKingUntransform>(); }
    abilities::MonkeyKingWukongsCommand WukongsCommand() const noexcept { return GetAbility<abilities::MonkeyKingWukongsCommand>(); }
};
static_assert(sizeof(MonkeyKing) == sizeof(CHero) && __is_trivially_copyable(MonkeyKing), "MonkeyKing must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
