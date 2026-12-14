#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.
// hero Pudge (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/hero_base.hpp"
#include "dota/generated/abilities/pudge.gen.hpp"

namespace dota::heroes {

class Pudge : public HeroOf<Pudge, HeroId::Pudge> {
public:
    using Base = HeroOf<Pudge, HeroId::Pudge>;
    using Base::Base;
    abilities::PudgeDismember Dismember() const noexcept { return GetAbility<abilities::PudgeDismember>(); }
    abilities::PudgeEject Eject() const noexcept { return GetAbility<abilities::PudgeEject>(); }
    abilities::PudgeFleshHeap FleshHeap() const noexcept { return GetAbility<abilities::PudgeFleshHeap>(); }
    abilities::PudgeInnateGraftFlesh InnateGraftFlesh() const noexcept { return GetAbility<abilities::PudgeInnateGraftFlesh>(); }
    abilities::PudgeMeatHook MeatHook() const noexcept { return GetAbility<abilities::PudgeMeatHook>(); }
    abilities::PudgeRot Rot() const noexcept { return GetAbility<abilities::PudgeRot>(); }
};
static_assert(sizeof(Pudge) == sizeof(CHero) && __is_trivially_copyable(Pudge), "Pudge must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
