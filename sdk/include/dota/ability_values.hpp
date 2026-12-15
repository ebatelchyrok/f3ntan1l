#pragma once

// SAM-172 (plan_v3 D-06, O-20): constexpr KV formulas.
//
// Formulas reference game data instead of copying numbers: every value
// resolves through (ability, special) name hashes into the generated
// `ability_specials` rows (base + talent/scepter/shard runs), mirroring the
// host runtime math in host/src/schema_bridge_abi_entities.cpp. A patch
// changes one data row, never this code. See ability_traits.hpp for the
// compile-time trait layer over the generated spec tables.
// Header-only, constexpr-only, no CRT/STL containers, no exceptions.

#include "dota/generated/ability_specials.gen.hpp"
#include "fn/hash.hpp"

#include <cstdint>
#include <string_view>

namespace dota::values {

// Which upgrade runs apply on top of the per-level base run.
struct Gains {
  bool talent = false;
  bool scepter = false;
  bool shard = false;
};

// What: find the generated specials row for (ability, special) KV names.
// Low-level: none (pure over generated constexpr tables).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
constexpr const ability_specials::AbilitySpecialRow* FindRow(
    std::string_view ability, std::string_view key) noexcept {
  return ability_specials::FindAbilitySpecial(fn::Fnv1a32(ability),
                                             fn::Fnv1a32(key));
}

// What: sample one upgrade run at a 1-based level, clamped to the last entry.
// Low-level: none (pure over generated constexpr pool).
// Cost: O(1); free at runtime after const-eval.
// Thread: any (no shared state).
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

// What: resolve (ability, special) KV names at a level, no upgrades.
// Low-level: none (pure over generated constexpr tables).
// Cost: one binary search + O(1) samples; free at runtime after const-eval.
// Thread: any (no shared state).
constexpr float At(std::string_view ability, std::string_view key,
                   uint32_t level) noexcept {
  return Resolve(FindRow(ability, key), level, Gains{});
}

// What: resolve (ability, special) KV names at a level with upgrade gains.
// Low-level: none (pure over generated constexpr tables).
// Cost: one binary search + O(1) samples; free at runtime after const-eval.
// Thread: any (no shared state).
constexpr float AtGains(std::string_view ability, std::string_view key,
                        uint32_t level, Gains gains) noexcept {
  return Resolve(FindRow(ability, key), level, gains);
}

}  // namespace dota::values

// Formula proofs (SAM-172 acceptance): constexpr value equals the KV reference
// on five abilities, one per behavior kind. Numbers below are expectations,
// not data: the inputs stay in ability_specials.gen.hpp, referenced by name.
static_assert(dota::values::At("lion_finger_of_death", "damage", 3) == 800.0f);
static_assert(dota::values::AtGains("lion_finger_of_death", "damage", 3,
                                    {.scepter = true}) == 900.0f);
static_assert(dota::values::At("lion_impale", "damage", 2) == 170.0f);
static_assert(dota::values::At("lion_voodoo", "duration", 4) == 3.2f);
static_assert(dota::values::AtGains("lion_voodoo", "AbilityCooldown", 4,
                                    {.talent = true}) == 10.0f);
static_assert(dota::values::AtGains("lion_mana_drain", "mana_per_second", 4,
                                    {.talent = true}) == 165.0f);
static_assert(dota::values::At("item_black_king_bar", "duration", 1) == 9.0f);
