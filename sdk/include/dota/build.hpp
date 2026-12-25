#pragma once

// Item-build purchase planning over existing ABI data.
//
// Uses only already-exposed surfaces: host_data::RecipesFor, Shop::{
// CanPurchase, ItemCost }, CPlayer gold (Players::OfHero / Players::Local),
// CNPC::IsInRangeOfShop. No new ABI.
//
// NOTE: NPC_IsInRangeOfShop IS the existing ABI used for the shop-range flag
// (no new API was added).

#include "dota/data_host.hpp"
#include "dota/entities.hpp"
#include "dota/player_economy.hpp"

#include <span>

namespace dota::build {

struct BuyStep {
  ItemId next_component{};
  ItemId buy_now{};
  Gold missing{};
  bool in_shop_range = false;
  bool can_purchase = false;

  constexpr bool operator==(const BuyStep &) const noexcept = default;
};

// Recursive total cost of `id` over recipe alternatives, depth-capped at 4,
// no allocations. Takes the cheapest alternative recipe set; a bare item
// (no recipe) costs its own Shop/db price.
// Unit: Gold (тип возврата)
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Gold BuildCost(ItemId id, int32_t depth = 0) noexcept {
  if (id == ItemId{}) {
    return Gold{0};
  }
  constexpr int32_t kMaxDepth = 4;
  const std::span<const db::RecipeSpec> recipes = host_data::RecipesFor(id);
  if (recipes.empty() || depth >= kMaxDepth) {
    return Shop::ItemCost(id);
  }
  int32_t best = -1;
  for (const db::RecipeSpec &r : recipes) {
    int32_t sum = 0;
    for (uint8_t i = 0; i < r.component_count; ++i) {
      sum += BuildCost(r.components[i], depth + 1).amount;
    }
    if (best < 0 || sum < best) {
      best = sum;
    }
  }
  if (best < 0) {
    return Shop::ItemCost(id);
  }
  // Guard against degenerate DB entries (e.g. recipe cheaper than the
  // item's own listed price): never report below the direct price when the
  // direct price is positive.
  const int32_t direct = Shop::ItemCost(id).amount;
  if (direct > 0 && best < direct) {
    return Gold{direct};
  }
  return Gold{best};
}

// First unowned entry of `build` (in order) with purchase state.
// buy_now = the item itself when affordable + purchasable, else the first
// affordable + purchasable missing component, else {}.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline BuyStep NextBuy(CNPC me, std::span<const ItemId> build) noexcept {
  BuyStep step{};
  if (!me) {
    return step;
  }
  CPlayer player = Players::OfHero(CHero(me.Id()));
  if (!player.IsValid()) {
    player = Players::Local();
  }
  const int32_t gold = player.IsValid() ? player.TotalGold().amount : 0;

  step.in_shop_range = me.IsInRangeOfShop();

  for (ItemId id : build) {
    if (id == ItemId{}) {
      continue;
    }
    if (me.GetItemById(static_cast<Hash32>(id), false)) {
      continue; // already owned (active slots + backpack)
    }
    const Gold cost = BuildCost(id);
    const int32_t missing = cost.amount - gold;
    step.missing = Gold{missing > 0 ? missing : 0};
    step.can_purchase = Shop::CanPurchase(id, me);

    // First missing component of the cheapest recipe (or the item
    // itself when it has no recipe).
    ItemId need = id;
    const std::span<const db::RecipeSpec> recipes = host_data::RecipesFor(id);
    if (!recipes.empty()) {
      const db::RecipeSpec &r = recipes[0];
      for (uint8_t i = 0; i < r.component_count; ++i) {
        const ItemId comp = r.components[i];
        if (comp != ItemId{} &&
            !me.GetItemById(static_cast<Hash32>(comp), false)) {
          need = comp;
          break;
        }
      }
      if (need == id) {
        // All components owned but the result is not (e.g. recipe
        // not yet combined): the result itself is the next buy.
        need = id;
      }
    }
    step.next_component = need;

    if (step.missing.amount <= 0 && step.can_purchase) {
      step.buy_now = id;
    } else if (need != id) {
      const Gold comp_cost = BuildCost(need);
      if (gold >= comp_cost.amount && Shop::CanPurchase(need, me)) {
        step.buy_now = need;
      }
    }
    return step;
  }
  return step;
}

} // namespace dota::build
