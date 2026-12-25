#pragma once

// Save / dispel / neutral-item selection over existing ABI data.
//
// Uses only already-exposed surfaces: host_data::ThreatCounterMask
// (ThreatSpec::counter_mask), host_data::ItemSaveKinds
// (ItemSpec::save_kinds), CNPC::QueryCapabilities<traits::IShieldOrSave>
// (host-side Traits_ClassifyAbility), host_data::NeutralTier /
// host_data::ItemCost,
// CPlayer::NeutralInfo (Player_GetNeutralInfo). No new ABI, no allocations.
//
// Ranking: DispelStrong > Invuln > DispelBasic > absorb barrier.
// BestNeutralFor interprets `role_tag` as a preferred neutral tier
// (1..5); the ABI exposes no role-to-neutral mapping, so that mapping is a
// documented heuristic (UNVERIFIED): out-of-range tags fall back to the
// highest unlocked tier, with a second pass over any unlocked tier.

#include "dota/data_host.hpp"
#include "dota/entities.hpp"
#include "dota/player_economy.hpp"
#include "dota/tactical_intelligence.hpp"
#include "dota/traits.hpp"

#include <cstdint>

namespace dota::save_select {

namespace detail_save_select {

inline float RankSave(const traits::IShieldOrSave &sv) noexcept {
  float score = 0.0f;
  if (sv.dispels_strong) {
    score += 1000.0f;
  }
  if (sv.grants_invulnerability) {
    score += 800.0f;
  }
  if (sv.dispels_basic) {
    score += 500.0f;
  }
  score += sv.absorb_capacity;
  return score;
}

} // namespace detail_save_select

// Best ready shield/save item on `me` that counters `threat` for `ally`.
// Empty ally = self-save mode; a dead ally has nobody to save -> empty.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CItem> BestSaveFor(CHero me, CNPC ally,
                                     BuffId threat) noexcept {
  if (!me || !me.IsAlive() || !me.CanUseItems()) {
    return {};
  }
  if (ally && !ally.IsAlive()) {
    return {};
  }
  Enum::SaveKind mask = host_data::ThreatCounterMask(threat);
  if (mask == Enum::SaveKind::None) {
    mask = defense::ThreatCounterMask(threat);
  }

  CItem best{};
  float best_score = 0.0f;
  bool have = false;
  const auto shield_saves = me.QueryCapabilitiesVec<traits::IShieldOrSave>(true);
  for (const traits::IShieldOrSave &sv : shield_saves) {
    CItem it(sv.ability.Id());
    if (!it || !it.IsCastable() || !it.InActiveSlot()) {
      continue;
    }
    if (it.ManaCost() > me.Mana().ValueOr(0.0f)) {
      continue;
    }
    const Enum::SaveKind kinds =
        host_data::ItemSaveKinds(static_cast<ItemId>(it.NameHash()));
    if ((kinds & mask) == Enum::SaveKind::None) {
      continue;
    }
    const float score = detail_save_select::RankSave(sv);
    if (!have || score > best_score) {
      best = it;
      best_score = score;
      have = true;
    }
  }
  if (!have) {
    return {};
  }
  return best;
}

// Best ready dispel item on `me`: strong dispel when `need_strong`, else any
// basic-or-strong dispel (strong preferred).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<CItem> BestDispel(CHero me, bool need_strong) noexcept {
  if (!me || !me.IsAlive() || !me.CanUseItems()) {
    return {};
  }
  CItem best{};
  float best_score = 0.0f;
  bool have = false;
  const auto shield_saves = me.QueryCapabilitiesVec<traits::IShieldOrSave>(true);
  for (const traits::IShieldOrSave &sv : shield_saves) {
    if (need_strong && !sv.dispels_strong) {
      continue;
    }
    if (!need_strong && !sv.dispels_basic && !sv.dispels_strong) {
      continue;
    }
    CItem it(sv.ability.Id());
    if (!it || !it.IsCastable() || !it.InActiveSlot()) {
      continue;
    }
    if (it.ManaCost() > me.Mana().ValueOr(0.0f)) {
      continue;
    }
    float score = detail_save_select::RankSave(sv);
    score -= it.Cooldown(); // prefer the most available among equals
    if (!have || score > best_score) {
      best = it;
      best_score = score;
      have = true;
    }
  }
  if (!have) {
    return {};
  }
  return best;
}

// Best neutral item id from the current tier choices for the local player.
// `role_tag` is a preferred-tier hint (1..5); UNVERIFIED heuristic, see header
// comment. Returns empty when no unlocked choice exists (e.g. headless mock
// without a neutral token equipped).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<ItemId> BestNeutralFor(CHero me, uint8_t role_tag) noexcept {
  if (!me || !me.IsAlive()) {
    return {};
  }
  const CPlayer p = Players::Local();
  if (!p.IsValid()) {
    return {};
  }
  const PlayerNeutralInfoAbi info = p.NeutralInfo();
  uint8_t want =
      (role_tag >= 1 && role_tag <= 5) ? role_tag : info.highest_unlocked_tier;
  if (want == 0) {
    return {};
  }

  ItemId best{};
  int32_t best_cost = -1;
  // First pass: exact preferred tier; second pass: any unlocked tier.
  for (uint8_t pass = 0; pass < 2; ++pass) {
    for (Hash32 h : info.current_tier_choices) {
      if (h == 0u) {
        continue;
      }
      const ItemId id = static_cast<ItemId>(h);
      const uint8_t tier = host_data::NeutralTier(id);
      if (tier == 0 || tier > info.highest_unlocked_tier) {
        continue;
      }
      if (pass == 0 && tier != want) {
        continue;
      }
      const int32_t cost = host_data::ItemCost(id);
      if (best == ItemId{} || cost > best_cost) {
        best = id;
        best_cost = cost;
      }
    }
    if (best != ItemId{}) {
      return best;
    }
  }
  return {};
}

} // namespace dota::save_select
