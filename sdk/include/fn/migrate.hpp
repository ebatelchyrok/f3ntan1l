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
// Rules: a hop is honored only when it is explicitly declared — either its
// From is a dedicated stored layout (From != State) or the specialization
// sets kDeclared = true for a same-layout hop. The primary template below
// (From is State itself, kDeclared is false) is NEVER a migration route:
// dota::reload answers it with kNoRoute, puts the stash blob back untouched,
// and the host rolls back to the old generation instead of starting from
// zeroes. A hop that needs a layout change MUST specialize with From set to
// the stored layout; without it the old bytes stay owned by the old
// generation and the reload rolls back with the field named, never silently.
// Direct hops (one specialization per supported source version, FromV set to
// the stored version and ToV to the live one) migrate straight into the live
// type; consecutive links Migrator<T, k, k+1> compose into a chain 1 -> 2 ->
// 3 which the core walks link by link (dota::reload::RestoreMigrated) by
// FEED-FORWARD: link 1 validates its From against the original blob, every
// later link validates its From against the previous link's output
// (re-staged in memory, renames ride RenamedFrom markers). Any gap aborts
// the whole chain as kNoRoute/kFieldMismatch with the blob put back; Apply
// never sees defaulted inputs.
//
// Invariants (AGENTS.md §2/§3/§5): no macros, no exceptions, no RTTI, no
// CRT/STL containers; header-only, COFF .obj-safe.

#include <cstdint>

namespace fn {

// Versioned migration from schema FromV to schema ToV for plugin state.
// Specialize with a nested `From` type (the stored layout) and a static
// `Apply(const From&, State&)`; see the file header for the shape. A
// same-layout specialization (From is State) additionally sets
// `static constexpr bool kDeclared = true;` to mark the versions as
// intentionally compatible; without it the hop is treated as missing.
template <typename State, uint32_t FromV, uint32_t ToV> struct Migrator {
  using From = State;
  static constexpr bool kDeclared = false;
  // What: migrates one stored hop into the live state (same-layout default).
  // Low-level: plain field assignment; specializations replace From and body.
  // Cost: one state copy, no allocations, no locks.
  // Thread: any thread; runs on the reload path before the first tick.
  // Unit: —
  // Thread level: Any
  // Phase: any thread; runs on the reload path before the first tick.
  // Price: Cheap — one state copy, no allocations, no locks.
  // Source: —
  // Since: —
  static void Apply(const From& from, State& to) noexcept { to = from; }
};

} // namespace fn
