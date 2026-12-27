#pragma once

// Per-hero data packs (plan_v3 D-24): one on-demand view per hero.
//
// A pack is typed data about a hero, not behavior: base spec, roles,
// talents, facets, plus the live spell list ordered as a combo seed for
// combo::PlanCombo. It composes only committed sources (constexpr db::
// tables, live CNPC::AbilitiesInto); per-hero code still lives in the
// on-demand dota/heroes/<name>.hpp split, this header only aggregates.
//
// Honest gaps (no fabricated data, AGENTS.md §2): per-hero particle/sound
// script names have no committed table (ParticleId/SoundId are hash-only
// and arrive live via OnParticleCreate/OnGameSound), and buffs arrive live
// via CNPC::ModifiersInto — the pack carries no invented script names.

#include "dota/ability_traits.hpp"
#include "dota/core_entities.hpp"

#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::pack {

// What: Non-owning view of one hero's static data pack (spec, roles, talents, facets).
// Low-level: constexpr db:: lookups over the committed game tables; borrows table memory.
// Cost: no allocation; binary searches, free at runtime after const-eval.
// Thread: any thread; table rows are immutable for the process lifetime.
struct HeroPack {
  HeroId hero = HeroId{};
  const db::HeroSpec *spec = nullptr;
  const db::HeroRoleSpec *roles = nullptr;
  std::span<const AbilityId> talents{};
  std::span<const db::HeroFacetSpec> facets{};

  // What: Reports whether the pack holds a known hero (spec row present).
  // Low-level: null check on the spec pointer; no verbs.
  // Cost: O(1), no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr bool valid() const noexcept { return spec != nullptr; }

  // What: Compares two packs field-by-field (MSVC rejects defaulted ==
  // over std::span members, C2280: span is not equality-comparable there).
  // Low-level: content compares of the borrowed rows (spec via its
  // defaulted ==, roles field-by-field) and element-wise compares of the
  // borrowed spans; facet names compare by content (null-safe), so packs
  // from distinct table copies still match.
  // Cost: O(talents + facets), no allocation.
  // Thread: any.
  constexpr bool operator==(const HeroPack &o) const noexcept {
    if (hero != o.hero) {
      return false;
    }
    if ((spec == nullptr) != (o.spec == nullptr) ||
        (roles == nullptr) != (o.roles == nullptr)) {
      return false;
    }
    if (spec != nullptr && !(*spec == *o.spec)) {
      return false;
    }
    if (roles != nullptr) {
      const db::HeroRoleSpec &a = *roles;
      const db::HeroRoleSpec &b = *o.roles;
      if (a.hero != b.hero || a.roles != b.roles ||
          a.complexity != b.complexity) {
        return false;
      }
      for (size_t i = 0; i < 8; ++i) {
        if (a.role_levels[i] != b.role_levels[i]) {
          return false;
        }
      }
    }
    if (talents.size() != o.talents.size() ||
        facets.size() != o.facets.size()) {
      return false;
    }
    for (size_t i = 0; i < talents.size(); ++i) {
      if (talents[i] != o.talents[i]) {
        return false;
      }
    }
    for (size_t i = 0; i < facets.size(); ++i) {
      const db::HeroFacetSpec &a = facets[i];
      const db::HeroFacetSpec &b = o.facets[i];
      if (a.hero != b.hero || a.name_hash != b.name_hash) {
        return false;
      }
      const char *x = a.name;
      const char *y = b.name;
      if (x == y) {
        continue;
      }
      if (x == nullptr || y == nullptr) {
        return false;
      }
      while (*x != '\0' && *x == *y) {
        ++x;
        ++y;
      }
      if (*x != *y) {
        return false;
      }
    }
    return true;
  }
};

// What: Returns the static data pack for a hero id (invalid view when the hero is unknown).
// Low-level: db::FindHero/FindHeroRoles/TalentsFor/FacetsFor over constexpr tables.
// Cost: no allocation; binary searches, free at runtime after const-eval.
// Thread: any thread; table rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — no allocation; binary searches, free at runtime after const-eval.
// Source: db::FindHero
// Since: —
inline HeroPack For(HeroId hero) noexcept {
  HeroPack out{};
  out.hero = hero;
  out.spec = db::FindHero(hero);
  if (out.spec == nullptr) {
    return out;
  }
  out.roles = db::FindHeroRoles(hero);
  out.talents = db::TalentsFor(hero);
  out.facets = db::FacetsFor(hero);
  return out;
}

// What: Returns the static data pack for a typed hero (heroes::Lion etc.), same rows as For(HeroId).
// Low-level: forwards to For(HeroT::kHeroId); no verbs beyond the id overload.
// Cost: no allocation; same as For(HeroId).
// Thread: any thread; table rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; same as For(HeroId).
// Source: —
// Since: —
template <typename HeroT> inline HeroPack For() noexcept {
  return For(HeroT::kHeroId);
}

// What: Fills out with the hero's combo-ready abilities (caller storage), disables first and ultimate last.
// Low-level: CNPC::AbilitiesInto into a fixed stack buffer, then traits::SpecOf flags;
//   talents and non-active/unknown abilities are skipped, order is stable per rank.
// Cost: no allocation; one entity read plus one spec lookup per ability, all caller-owned buffers.
// Thread: game thread, tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, tick phase that may read entities.
// Price: Costly — no allocation; one entity read plus one spec lookup per ability, all caller-owned buffers.
// Source: —
// Since: —
inline size_t ComboSeed(HeroId hero, CHero me, CAbility *out,
                        size_t cap) noexcept {
  if (out == nullptr || cap == 0 || !me) {
    return 0;
  }
  CAbility buf[64]{};
  const size_t n = me.AbilitiesInto(std::span<CAbility>(buf, 64));
  const std::span<const AbilityId> talents = db::TalentsFor(hero);
  size_t m = 0;
  // Rank: 0 disables, 1 nukes, 2 other active spells, 3 ultimates.
  // The order is a documented heuristic seed for combo::PlanCombo, not a
  // per-patch combo table (plan_v3 D-24 lists typical combos as pack data;
  // the committed KV dump carries no per-hero combo rows yet).
  for (int pass = 0; pass < 4 && m < cap; ++pass) {
    for (size_t i = 0; i < n && m < cap; ++i) {
      if (!buf[i]) {
        continue;
      }
      const AbilityId id = static_cast<AbilityId>(buf[i].NameHash());
      bool is_talent = false;
      for (AbilityId t : talents) {
        if (t == id) {
          is_talent = true;
          break;
        }
      }
      if (is_talent) {
        continue;
      }
      const db::AbilitySpec *s = traits::SpecOf(id);
      if (s == nullptr || !s->is_active) {
        continue;
      }
      int rank = 2;
      if (s->is_ultimate) {
        rank = 3;
      } else if (s->is_stun_or_disable) {
        rank = 0;
      } else if (s->is_nuke) {
        rank = 1;
      }
      if (rank == pass) {
        out[m++] = buf[i];
      }
    }
  }
  return m;
}

} // namespace dota::pack
