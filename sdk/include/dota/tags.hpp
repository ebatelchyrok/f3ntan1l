#pragma once

// Plan_v3 A-07 tail: canonical modifier namespace, codegen tag-table checks,
// and per-unit plugin marks with a game-time expiry (dota::PluginTag).
//
// - `dota::modifiers` is the canonical name for generated buffs
//   (the frozen codegen header keeps its historical spelling; V3-24 removes
//   the old name, the alias below keeps both working until then).
// - The kCodedTags entries in buff_types.hpp are checked here against the
//   generated kStates facts, so codegen drift breaks the build instead of
//   silently changing Has(Tag) results.
// - PluginTag is the "already tried to blink" mark from A-07: plain data with
//   a timer on the target, no engine modifier involved.
//
// No new ABI: NPC_GetModifiers / Modifier_GetCaster / GameRules_GetGameTime
// already exist in DOTA_SDK_API_TABLE. Inline only, no macros, no strings,
// no exceptions, no RTTI, no STL; Direct and COFF share this header.

#include "dota/entities.hpp"
#include "dota/generated/buffs.gen.hpp"

namespace dota {

// Canonical buff namespace (plan_v3 A-07: modifiers::X). The generated header
// keeps its historical namespace (dota::buffs) and dota::modifiers already
// holds the generated string-view facts (omni_enums.hpp, merged here like
// dota::abilities), so a namespace alias would collide (MSVC C2386).
// The using-declarations below import the buff types the SDK uses into
// dota::modifiers until V3-24 renames the codegen namespace; extend this
// list (not new asserts) when more buffs need the canonical spelling.
namespace modifiers {
using buffs::BottleRegen;
using buffs::FountainAura;
using buffs::LionVoodoo;
using buffs::Modifier_Stunned;
using buffs::SheepstickHex;
} // namespace modifiers

// Codegen-fact pin: every kCodedTags row must equal the generated kStates
// fact for that buff. Add rows here (not new asserts) when codegen facts grow.
static_assert(modifiers::SheepstickHex::kStates ==
              (State::Disarmed | State::Hexed | State::Silenced));
static_assert(modifiers::LionVoodoo::kStates == (StateSet{} | State::Hexed));

// Own plugin effect as data with a timer on the target (plan_v3 A-07:
// пометки «уже пытались блинковать»). Fixed-cap value table keyed by unit
// handle; entries expire on game time and are reclaimed lazily on access.
// T must be copyable (stored by value); the table never allocates.
template <typename T, size_t Cap = 32> class PluginTag {
public:
  static constexpr size_t kCapacity = Cap;

  // What: mark `target` with `value` for `ttl` of game time (overwrites any
  // previous mark on the same unit; when full, the most-expired slot is
  // reused so a stale mark never blocks a live one).
  // Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
  // Cost: O(Cap) scan; no allocation, no locks.
  // Thread: game thread (marks are tick-local plugin state).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (marks are tick-local plugin state).
  // Price: Cheap — O(Cap) scan; no allocation, no locks.
  // Source: —
  // Since: —
  void Mark(CNPC target, T value, Duration ttl) noexcept {
    const float now = Now();
    const float expire = now + ttl.seconds;
    size_t free_idx = Cap;
    size_t oldest_idx = 0;
    // Full scan: an earlier free slot must not shadow a live mark for the
    // same target in a later slot (re-mark would duplicate the row and
    // overcount Size while Clear hides the stale duplicate from Has/Get).
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].used && slots_[i].target == target.Id()) {
        slots_[i].value = value;
        slots_[i].expire = expire;
        return;
      }
      if (!slots_[i].used) {
        if (free_idx == Cap)
          free_idx = i;
      } else if (slots_[i].expire < slots_[oldest_idx].expire) {
        oldest_idx = i;
      }
    }
    if (free_idx < Cap) {
      slots_[free_idx] = Slot{target.Id(), value, expire, true};
      return;
    }
    slots_[oldest_idx] = Slot{target.Id(), value, expire, true};
  }

  // What: live mark on `target` (empty when absent or expired; an expired
  // slot is reclaimed on read).
  // Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
  // Cost: O(Cap) scan; no allocation, no locks.
  // Thread: game thread (marks are tick-local plugin state).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (marks are tick-local plugin state).
  // Price: Cheap — O(Cap) scan; no allocation, no locks.
  // Source: —
  // Since: —
  fn::Option<T> Get(CNPC target) noexcept {
    const float now = Now();
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].used && slots_[i].target == target.Id()) {
        if (slots_[i].expire <= now) {
          slots_[i].used = false;
          return {};
        }
        return fn::Option<T>{slots_[i].value};
      }
    }
    return {};
  }

  // What: true when `target` carries a live (unexpired) mark.
  // Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
  // Cost: O(Cap) scan; no allocation, no locks.
  // Thread: game thread (marks are tick-local plugin state).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (marks are tick-local plugin state).
  // Price: Cheap — O(Cap) scan; no allocation, no locks.
  // Source: —
  // Since: —
  bool Has(CNPC target) noexcept { return Get(target).HasValue(); }

  // What: drop the mark on `target` (no-op when absent).
  // Low-level: slot scan only; no verbs.
  // Cost: O(Cap) scan; no allocation, no locks.
  // Thread: game thread (marks are tick-local plugin state).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (marks are tick-local plugin state).
  // Price: Cheap — O(Cap) scan; no allocation, no locks.
  // Source: —
  // Since: —
  void Clear(CNPC target) noexcept {
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].used && slots_[i].target == target.Id()) {
        slots_[i].used = false;
        return;
      }
    }
  }

  // What: reclaim every expired slot (sweep path for idle ticks).
  // Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
  // Cost: O(Cap) scan; no allocation, no locks.
  // Thread: game thread (marks are tick-local plugin state).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (marks are tick-local plugin state).
  // Price: Cheap — O(Cap) scan; no allocation, no locks.
  // Source: —
  // Since: —
  void Sweep() noexcept {
    const float now = Now();
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].used && slots_[i].expire <= now)
        slots_[i].used = false;
    }
  }

  // What: number of live (unexpired, unreclaimed) slots.
  // Low-level: slot scan only; no verbs, no clock read.
  // Cost: O(Cap) scan; no allocation, no locks.
  // Thread: any thread (reads instance memory only).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(Cap) scan; no allocation, no locks.
  // Source: —
  // Since: —
  size_t Size() const noexcept {
    size_t n = 0;
    for (size_t i = 0; i < Cap; ++i)
      n += (slots_[i].used ? 1 : 0);
    return n;
  }

private:
  struct Slot {
    Handle target{};
    T value{};
    float expire = 0.0f;
    bool used = false;
  };

  // What: game clock for expiry (single call site for the whole table).
  // Low-level: one GameRules_GetGameTime verb (0.0 when the bridge is absent).
  // Cost: one verb; no allocation, no locks.
  // Thread: game thread, any tick phase that may read entities.
  // Unit: —
  // Thread level: Game
  // Phase: game thread, any tick phase that may read entities.
  // Price: Cheap — one verb; no allocation, no locks.
  // Source: —
  // Since: —
  static float Now() noexcept {
    return detail::g_Api && detail::g_Api->GameRules_GetGameTime
               ? detail::g_Api->GameRules_GetGameTime()
               : 0.0f;
  }

  Slot slots_[Cap]{};
};

} // namespace dota
