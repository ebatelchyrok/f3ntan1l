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
    // What: Compile-time list of recipe components of this item type.
    // Low-level: db::ComponentsOf over constexpr tables, evaluated at compile time.
    // Cost: zero at runtime; no allocation.
    // Thread: any thread; constant data.
    static constexpr std::span<const ItemId> kComponents = db::ComponentsOf(Id);
    // What: Compile-time neutral-item tier of this item type (0 when not a neutral item).
    // Low-level: db::NeutralTier over constexpr tables, evaluated at compile time.
    // Cost: zero at runtime; no allocation.
    // Thread: any thread; constant data.
    static constexpr uint8_t kNeutralTier = db::NeutralTier(Id);
    using Base = AbilityOf<ItemOf<Derived, Id, T>, T>;
    using Base::Base;

    // Live item state (CItem handle view; the old C*Item bases exposed the
    // same surface over CAbility, so this keeps typed-item call sites whole).
    operator CItem() const noexcept { return CItem(this->h_); }
    // What: Views this typed item as the untyped CItem facade.
    // Low-level: wraps the same handle; no verbs.
    // Cost: no allocation; handle copy.
    // Thread: any thread; no entity read.
    CItem AsItem() const noexcept { return CItem(this->h_); }
    // What: Returns the current charges of this item instance.
    // Low-level: CItem::Charges schema read.
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    int32_t Charges() const noexcept { return CItem(this->h_).Charges(); }
    // What: Returns the inventory slot index holding this item.
    // Low-level: CItem::Slot schema read.
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    int32_t Slot() const noexcept { return CItem(this->h_).Slot(); }
    // What: True when the item sits in one of the six active slots.
    // Low-level: CItem::InActiveSlot (slot index check).
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    bool InActiveSlot() const noexcept { return CItem(this->h_).InActiveSlot(); }
    // What: Returns the gold cost of this item.
    // Low-level: CItem::GetCost schema/table read.
    // Cost: no allocation; one read.
    // Thread: game thread, tick phase that may read entities.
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
