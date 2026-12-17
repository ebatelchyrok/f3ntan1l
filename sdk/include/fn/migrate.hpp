#pragma once

// SAM-196 [plan_v3 K-10]: versioned plugin-state migration, no macros.
//
// A state type opts into migration between stored schema versions with one
// explicit specialization (the example mirrors plan_v3 §K-10 verbatim):
//
//   struct StateV2 { int cooldown_sec; };
//   struct State { Duration cooldown; };              // version 3
//
//   template <> struct fn::Migrator<State, 2, 3> {
//     using From = StateV2;
//     static void Apply(const From& from, State& to) noexcept {
//       to.cooldown = Duration::Seconds(from.cooldown_sec);
//     }
//   };
//
// Rules: the primary template migrates same-layout states field-by-field
// (its From is State itself, so an unmigrated hop degrades to the safe
// name+type-checked restore, never to a reinterpreted blob). A hop that
// needs a layout change MUST specialize: without it the old bytes stay
// owned by the old generation (dota::reload puts the stash back) and the
// reload rolls back instead of starting from zeroes. Chains (1 -> 2 -> 3)
// are one specialization per supported source version; the restore picks
// the hop matching the stored version, it never guesses.
//
// Invariants (AGENTS.md §2/§3/§5): no macros, no exceptions, no RTTI, no
// CRT/STL containers; header-only, COFF .obj-safe.

#include <cstdint>

namespace fn {

// Versioned migration from schema FromV to schema ToV for plugin state.
// Specialize with a nested `From` type (the stored layout) and a static
// `Apply(const From&, State&)`; see the file header for the shape.
template <typename State, uint32_t FromV, uint32_t ToV> struct Migrator {
  using From = State;
  // What: migrates one stored hop into the live state (same-layout default).
  // Low-level: plain field assignment; specializations replace From and body.
  // Cost: one state copy, no allocations, no locks.
  // Thread: any thread; runs on the reload path before the first tick.
  static void Apply(const From& from, State& to) noexcept { to = from; }
};

} // namespace fn
