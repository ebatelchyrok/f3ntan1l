#pragma once

// ItemOf<Derived, ItemId> (SAM-144/К8): static item facts live here once,
// read from the constexpr db::kItems/kRecipes tables. Active items reuse the
// K6 cast surface: ItemOf derives AbilityOf with the Target the generator
// maps from AbilityBehavior, so CastOn/CastAt spellings match the item.

#include "dota/ability_base.hpp"
#include "dota/core_entities.hpp"

#include <cstdint>
#include <span>

namespace dota {

template <typename Derived, ItemId Id, Target T = Target::Passive>
struct ItemOf : AbilityOf<ItemOf<Derived, Id, T>, T> {
    static constexpr ItemId kId = Id;
    static constexpr Gold kCost = Gold{db::ItemCost(Id)};
    static constexpr std::span<const ItemId> kComponents = db::ComponentsOf(Id);
    static constexpr uint8_t kNeutralTier = db::NeutralTier(Id);
    using Base = AbilityOf<ItemOf<Derived, Id, T>, T>;
    using Base::Base;

    // Live item state (CItem handle view; the old C*Item bases exposed the
    // same surface over CAbility, so this keeps typed-item call sites whole).
    operator CItem() const noexcept { return CItem(this->h_); }
    CItem AsItem() const noexcept { return CItem(this->h_); }
    int32_t Charges() const noexcept { return CItem(this->h_).Charges(); }
    int32_t Slot() const noexcept { return CItem(this->h_).Slot(); }
    bool InActiveSlot() const noexcept { return CItem(this->h_).InActiveSlot(); }
    int32_t GetCost() const noexcept { return CItem(this->h_).GetCost(); }
};

namespace detail {
struct ItemOfProbeActive : ItemOf<ItemOfProbeActive, ItemId::Blink, Target::Point> {};
struct ItemOfProbePassive : ItemOf<ItemOfProbePassive, ItemId::Sheepstick> {};
static_assert(sizeof(ItemOfProbeActive) == sizeof(Handle));
static_assert(sizeof(ItemOfProbePassive) == sizeof(Handle));
static_assert(std::is_trivially_copyable_v<ItemOfProbeActive>);
static_assert(std::is_trivially_copyable_v<ItemOfProbePassive>);
} // namespace detail

} // namespace dota
