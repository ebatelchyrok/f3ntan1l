#pragma once

// SAM-172 (plan_v3 D-06, O-20): constexpr KV formulas.
//
// Formulas reference game data instead of copying numbers: every value
// resolves through typed enum IDs (AbilityId/ItemId plus SpecialKey) into the
// generated `ability_specials` rows (base + talent/scepter/shard runs),
// mirroring the host runtime math in host/src/schema_bridge_abi_entities.cpp.
// A patch changes one data row, never this code. See ability_traits.hpp for
// the compile-time trait layer over the generated spec tables.
// Header-only, constexpr-only, no CRT/STL containers, no exceptions.

#include "dota/generated/ability_specials.gen.hpp"
#include "dota/generated/domain_ids.gen.hpp"

#include <cstdint>

namespace dota::values {

// Which upgrade runs apply on top of the per-level base run.
struct Gains {
  bool talent = false;
  bool scepter = false;
  bool shard = false;
};

// What: find the generated specials row for a pre-hashed (ability, key) pair.
// Low-level: none (pure over generated constexpr tables).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr const ability_specials::AbilitySpecialRow* FindRow(
    uint32_t ability_hash, uint32_t key_hash) noexcept {
  return ability_specials::FindAbilitySpecial(ability_hash, key_hash);
}

// What: find the generated specials row for an ability and special key.
// Low-level: none (pure over generated constexpr tables).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr const ability_specials::AbilitySpecialRow* FindRow(
    AbilityId ability, SpecialKey key) noexcept {
  return FindRow(static_cast<uint32_t>(ability), static_cast<uint32_t>(key));
}

// What: find the generated specials row for an item and special key.
// Low-level: none (pure over generated constexpr tables).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr const ability_specials::AbilitySpecialRow* FindRow(
    ItemId item, SpecialKey key) noexcept {
  return FindRow(static_cast<uint32_t>(item), static_cast<uint32_t>(key));
}

// What: sample one upgrade run at a 1-based level, clamped to the last entry.
// Low-level: none (pure over generated constexpr pool).
// Cost: O(1); free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — O(1); free at runtime after const-eval.
// Source: —
// Since: —
constexpr float SampleRun(ability_specials::PoolSpan span, uint32_t level,
                          const float* pool) noexcept {
  if (span.count == 0) {
    return 0.0f;
  }
  uint32_t idx = level > 0 ? level - 1u : 0u;
  if (idx >= span.count) {
    idx = span.count - 1u;
  }
  return pool[span.offset + idx];
}

// What: resolve a specials row at a level with upgrade gains applied.
// Low-level: none (pure over generated constexpr tables).
// Cost: O(1) span samples; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — O(1) span samples; free at runtime after const-eval.
// Source: —
// Since: —
constexpr float Resolve(const ability_specials::AbilitySpecialRow* row,
                        uint32_t level, Gains gains,
                        const float* pool =
                            ability_specials::kAbilitySpecialValuePool) noexcept {
  if (row == nullptr) {
    return 0.0f;
  }
  float value = SampleRun(row->base, level, pool);
  if (gains.talent) {
    value += SampleRun(row->talent, level, pool);
  }
  if (gains.scepter) {
    value += SampleRun(row->scepter, level, pool);
  }
  if (gains.shard) {
    value += SampleRun(row->shard, level, pool);
  }
  return value;
}

// What: resolve an ability special at a level, no upgrades.
// Low-level: none (pure over generated constexpr tables).
// Cost: one binary search + O(1) samples; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one binary search + O(1) samples; free at runtime after const-eval.
// Source: —
// Since: —
constexpr float At(AbilityId ability, SpecialKey key, uint32_t level) noexcept {
  return Resolve(FindRow(ability, key), level, Gains{});
}

// What: resolve an item special at a level, no upgrades.
// Low-level: none (pure over generated constexpr tables).
// Cost: one binary search + O(1) samples; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one binary search + O(1) samples; free at runtime after const-eval.
// Source: —
// Since: —
constexpr float At(ItemId item, SpecialKey key, uint32_t level) noexcept {
  return Resolve(FindRow(item, key), level, Gains{});
}

// What: resolve an ability special at a level with upgrade gains.
// Low-level: none (pure over generated constexpr tables).
// Cost: one binary search + O(1) samples; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one binary search + O(1) samples; free at runtime after const-eval.
// Source: —
// Since: —
constexpr float AtGains(AbilityId ability, SpecialKey key, uint32_t level,
                        Gains gains) noexcept {
  return Resolve(FindRow(ability, key), level, gains);
}

// What: resolve an item special at a level with upgrade gains.
// Low-level: none (pure over generated constexpr tables).
// Cost: one binary search + O(1) samples; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one binary search + O(1) samples; free at runtime after const-eval.
// Source: —
// Since: —
constexpr float AtGains(ItemId item, SpecialKey key, uint32_t level,
                        Gains gains) noexcept {
  return Resolve(FindRow(item, key), level, gains);
}

}  // namespace dota::values

// Formula proofs (SAM-172 acceptance): constexpr value equals the KV reference
// on five KV references (four abilities plus one item). Expectations only;
// the inputs stay in ability_specials.gen.hpp, referenced by typed IDs
// (no string literals, so the no-handwritten gate stays green). Behavior-kind
// coverage lives in ability_traits.hpp (TargetOf mapping over raw flags).
static_assert(dota::values::At(dota::AbilityId::LionFingerOfDeath,
                               dota::SpecialKey::Damage, 3) == 800.0f);
static_assert(dota::values::AtGains(dota::AbilityId::LionFingerOfDeath,
                                    dota::SpecialKey::Damage, 3,
                                    {.scepter = true}) == 900.0f);
static_assert(dota::values::At(dota::AbilityId::LionImpale,
                               dota::SpecialKey::Damage, 2) == 170.0f);
static_assert(dota::values::At(dota::AbilityId::LionVoodoo,
                               dota::SpecialKey::Duration, 4) == 3.2f);
static_assert(dota::values::AtGains(dota::AbilityId::LionVoodoo,
                                    dota::SpecialKey::AbilityCooldown, 4,
                                    {.talent = true}) == 10.0f);
static_assert(dota::values::AtGains(dota::AbilityId::LionManaDrain,
                                    dota::SpecialKey::ManaPerSecond, 4,
                                    {.talent = true}) == 165.0f);
static_assert(dota::values::At(dota::ItemId::BlackKingBar,
                               dota::SpecialKey::Duration, 1) == 9.0f);
