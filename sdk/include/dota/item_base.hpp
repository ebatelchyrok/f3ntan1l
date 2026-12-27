#pragma once

// ItemOf<Derived, ItemId> (SAM-144/К8): static item facts live here once,
// read from the host item/recipe rows (dota::host_data, SAM-136). Active items reuse the
// K6 cast surface: ItemOf derives AbilityOf with the Target the generator
// maps from AbilityBehavior, so CastOn/CastAt spellings match the item.

#include "dota/ability_base.hpp"
#include "dota/core_entities.hpp"
#include "dota/data_host.hpp"

#include <cstdint>
#include <span>

namespace dota {

template <typename Derived, ItemId Id, Target T = Target::Passive>
struct ItemOf : AbilityOf<ItemOf<Derived, Id, T>, T> {
    static constexpr ItemId kId = Id;
    // What: Gold shop cost of this item type (0 when the item is unknown).
    // Low-level: host_data::ItemCost, one Data_FindItemSpec verb (rows live in the host image).
    // Cost: no allocation; one verb call.
    // Thread: any thread; host rows are immutable.
    // Unit: Gold (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one verb call.
    // Source: Data_FindItemSpec
    // Since: —
    static Gold Cost() noexcept { return Gold{host_data::ItemCost(Id)}; }
    // What: Recipe components of the first recipe alternative of this item type.
    // Low-level: host_data::ComponentsOf over the Data_RecipesFor verb; span into host .rdata.
    // Cost: no allocation; one verb call.
    // Thread: any thread; the span stays valid for the host lifetime.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one verb call.
    // Source: Data_RecipesFor
    // Since: —
    static std::span<const ItemId> Components() noexcept { return host_data::ComponentsOf(Id); }
    // What: Neutral-item tier of this item type (0 when not a neutral item).
    // Low-level: host_data::NeutralTier, one Data_FindItemSpec verb.
    // Cost: no allocation; one verb call.
    // Thread: any thread; host rows are immutable.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one verb call.
    // Source: Data_FindItemSpec
    // Since: —
    static uint8_t NeutralTierOf() noexcept { return host_data::NeutralTier(Id); }
    using Base = AbilityOf<ItemOf<Derived, Id, T>, T>;
    using Base::Base;

    // Live item state (CItem handle view; the old C*Item bases exposed the
    // same surface over CAbility, so this keeps typed-item call sites whole).
    operator CItem() const noexcept { return CItem(this->h_); }
    // What: Views this typed item as the untyped CItem facade.
    // Low-level: wraps the same handle; no verbs.
    // Cost: no allocation; handle copy.
    // Thread: any thread; no entity read.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; handle copy.
    // Source: —
    // Since: —
    CItem AsItem() const noexcept { return CItem(this->h_); }
    // What: Returns the current charges of this item instance.
    // Low-level: CItem::Charges schema read.
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Costly — no allocation; one schema read.
    // Source: —
    // Since: —
    int32_t Charges() const noexcept { return CItem(this->h_).Charges(); }
    // What: Returns the inventory slot index holding this item.
    // Low-level: CItem::Slot schema read.
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Costly — no allocation; one schema read.
    // Source: —
    // Since: —
    int32_t Slot() const noexcept { return CItem(this->h_).Slot(); }
    // What: True when the item sits in one of the six active slots.
    // Low-level: CItem::InActiveSlot (slot index check).
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Costly — no allocation; one schema read.
    // Source: —
    // Since: —
    bool InActiveSlot() const noexcept { return CItem(this->h_).InActiveSlot(); }
    // What: True when the item sits in one of the three backpack slots.
    // Low-level: CItem::InBackpack (slot index check).
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Costly — no allocation; one schema read.
    // Source: —
    // Since: —
    bool InBackpack() const noexcept { return CItem(this->h_).InBackpack(); }
    // What: True when the item sits in one of the six stash slots.
    // Low-level: CItem::InStash (slot index check).
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Costly — no allocation; one schema read.
    // Source: —
    // Since: —
    bool InStash() const noexcept { return CItem(this->h_).InStash(); }
    // What: Typed usability (cooldown elapsed, no post-damage block).
    // Low-level: CItem::IsCastable (raw host usability: off-cooldown,
    // learned, unhidden — not the strict CAbility::Ready cast verdict:
    // a disabled owner still holds a usable item, and passive items are
    // never cast-Ready).
    // Cost: no allocation; one verb read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Cheap — no allocation; one verb read.
    // Source: —
    // Since: —
    bool Ready() const noexcept { return CItem(this->h_).IsCastable(); }
    // What: Returns the gold cost of this item.
    // Low-level: CItem::GetCost schema/table read.
    // Cost: no allocation; one read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Cheap — no allocation; one read.
    // Source: —
    // Since: —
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
