#pragma once

// SAM-136: verb-backed reads of the host-canonical data tables.
//
// The generated globals and game_database tables live in the host image
// (host/src/data_tables_globals.cpp and data_tables_db.cpp); plugin code
// reads rows through the Data_*Spec verbs so thin TUs never parse the tables.
// Bridge (COFF) builds therefore include no generated tables here at all:
// only the ID vocabulary (domain_ids) and the verb table (abi_autogen).
// Direct (hostless) builds keep the local constexpr tables as the fallback
// behind DOTA_BACKEND_DIRECT. Ability specials ride the existing
// Data_EvalAbilitySpecial and Data_FindAbilityVData verbs.

#include "dota/detail/abi_autogen.hpp"
#include "dota/generated/domain_ids.gen.hpp"
// Row structs (no tables): derived helpers dereference spec pointers in
// every backend, so the complete types are needed unconditionally.
#include "dota/generated/game_database_spec.gen.hpp"
#include "dota/units.hpp"

#include <span>

#if defined(DOTA_BACKEND_DIRECT)
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/globals.gen.hpp"
#endif

namespace dota::host_data {

// What: Looks up the static hero spec row for a hero id (base stats, attack shape, costs).
// Low-level: Data_FindHeroSpec verb in bridge builds, db::FindHero in Direct builds; null when absent.
// Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Source: Data_FindHeroSpec db::FindHero db::HeroSpec
// Since: —
inline const db::HeroSpec *FindHero(HeroId hero) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindHeroSpec) {
    return detail::g_Api->Data_FindHeroSpec(hero);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::FindHero(hero);
#else
  return nullptr;
#endif
}

// What: Looks up the static ability spec row for an ability id (behavior, damage, costs).
// Low-level: Data_FindAbilitySpec verb in bridge builds, db::FindAbility in Direct builds; null when absent.
// Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Source: Data_FindAbilitySpec db::AbilitySpec db::FindAbility
// Since: —
inline const db::AbilitySpec *FindAbility(AbilityId ability) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindAbilitySpec) {
    return detail::g_Api->Data_FindAbilitySpec(ability);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::FindAbility(ability);
#else
  return nullptr;
#endif
}

// What: Looks up the static item spec row for an item id (cost, behavior, ranges).
// Low-level: Data_FindItemSpec verb in bridge builds, db::FindItem in Direct builds; null when absent.
// Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Source: Data_FindItemSpec db::FindItem db::ItemSpec
// Since: —
inline const db::ItemSpec *FindItem(ItemId item) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindItemSpec) {
    return detail::g_Api->Data_FindItemSpec(item);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::FindItem(item);
#else
  return nullptr;
#endif
}

// What: Looks up an engine-global spec row by FNV-1a name hash (module, finder, size).
// Low-level: Data_FindGlobalSpec verb in bridge builds, globals::FindGlobal in Direct builds; null when absent.
// Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Source: Data_FindGlobalSpec
// Since: —
inline const globals::GlobalSpec *FindGlobal(uint32_t name_hash) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindGlobalSpec) {
    return detail::g_Api->Data_FindGlobalSpec(name_hash);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return globals::FindGlobal(name_hash);
#else
  return nullptr;
#endif
}

// Linken-popper set: a span over host .rdata (bridge) or the local constexpr
// array (Direct). ItemId is complete here via domain_ids.gen.hpp.
// What: Returns the set of items that pop Linken's Sphere.
// Low-level: Data_LinkensPoppers verb returns a span over host .rdata; Direct builds use db::LinkensPoppers.
// Cost: no allocation; one verb call, the span is not copied; it borrows host .rdata.
// Thread: any thread; the span stays valid for the host lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call, the span is not copied; it borrows host .rdata.
// Source: Data_LinkensPoppers db::LinkensPoppers
// Since: —
inline std::span<const ItemId> LinkensPoppers() noexcept {
  if (detail::g_Api && detail::g_Api->Data_LinkensPoppers) {
    return detail::g_Api->Data_LinkensPoppers();
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::LinkensPoppers();
#else
  return {};
#endif
}

// Static cast range of an item spec row, without exposing the row. Scalar verb
// so callers never have to dereference ItemSpec (whose definition stays in
// game_database.gen.hpp).
// What: Returns the static cast range of an item, 0 when the item is unknown.
// Low-level: Data_ItemCastRange scalar verb; Direct builds read db::FindItem(...)->cast_range.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_ItemCastRange db::FindItem
// Since: —
inline float ItemCastRange(ItemId item) noexcept {
  if (detail::g_Api && detail::g_Api->Data_ItemCastRange) {
    return detail::g_Api->Data_ItemCastRange(item);
  }
#if defined(DOTA_BACKEND_DIRECT)
  const db::ItemSpec *spec = db::FindItem(item);
  return spec != nullptr ? spec->cast_range : 0.0f;
#else
  return 0.0f;
#endif
}

// SAM-136 round-2: generic runtime lookups so thin TUs never parse the
// game_database/globals tables. Signatures mirror the db:: helpers; in
// Direct builds they forward to the local constexpr tables.
// What: Looks up the static threat spec row for a buff id (counter mask, timing, delivery).
// Low-level: Data_FindThreatSpec verb in bridge builds, db::FindThreat in Direct builds; null when absent.
// Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
// Source: Data_FindThreatSpec db::FindThreat db::ThreatSpec
// Since: —
inline const db::ThreatSpec *FindThreat(BuffId buff) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindThreatSpec) {
    return detail::g_Api->Data_FindThreatSpec(buff);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::FindThreat(buff);
#else
  return nullptr;
#endif
}

// What: Returns every recipe alternative that combines into an item.
// Low-level: Data_RecipesFor verb returns a span over host .rdata; Direct builds use db::RecipesFor.
// Cost: no allocation; one verb call, the span is not copied; the span borrows host .rdata.
// Thread: any thread; the span stays valid for the host lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call, the span is not copied; the span borrows host .rdata.
// Source: Data_RecipesFor db::RecipeSpec db::RecipesFor
// Since: —
inline std::span<const db::RecipeSpec> RecipesFor(ItemId item) noexcept {
  if (detail::g_Api && detail::g_Api->Data_RecipesFor) {
    return detail::g_Api->Data_RecipesFor(item);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::RecipesFor(item);
#else
  return {};
#endif
}

// What: Returns the components of the first recipe alternative of an item.
// Low-level: first row of RecipesFor(item) (Data_RecipesFor verb); span into host .rdata.
// Cost: no allocation; one verb call.
// Thread: any thread; the span stays valid for the host lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_RecipesFor
// Since: —
inline std::span<const ItemId> ComponentsOf(ItemId item) noexcept {
  std::span<const db::RecipeSpec> recipes = RecipesFor(item);
  if (recipes.empty()) {
    return {};
  }
  return {recipes.front().components, recipes.front().component_count};
}

// What: Returns the level 10..25 talent abilities of a hero (may be empty).
// Low-level: Data_TalentsFor verb returns a span over host .rdata; Direct builds use db::TalentsFor.
// Cost: no allocation; one verb call, the span is not copied; the span borrows host .rdata.
// Thread: any thread; the span stays valid for the host lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call, the span is not copied; the span borrows host .rdata.
// Source: Data_TalentsFor db::TalentsFor
// Since: —
inline std::span<const AbilityId> TalentsFor(HeroId hero) noexcept {
  if (detail::g_Api && detail::g_Api->Data_TalentsFor) {
    return detail::g_Api->Data_TalentsFor(hero);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::TalentsFor(hero);
#else
  return {};
#endif
}

// What: Tests whether a hero has the given talent ability (whether the talent id is in the hero's list).
// Low-level: Linear scan over TalentsFor(hero) (at most 8 entries).
// Cost: no allocation; one TalentsFor verb call plus up to 8 compares.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one TalentsFor verb call plus up to 8 compares.
// Source: —
// Since: —
inline bool HasTalent(HeroId hero, AbilityId talent) noexcept {
  for (AbilityId id : TalentsFor(hero)) {
    if (id == talent) {
      return true;
    }
  }
  return false;
}

// What: Returns the selectable facets declared for a hero (name and hash only).
// Low-level: Data_FacetsFor verb returns a span over host .rdata; Direct builds use db::FacetsFor.
// Cost: no allocation; one verb call, the span is not copied; the span borrows host .rdata.
// Thread: any thread; the span stays valid for the host lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call, the span is not copied; the span borrows host .rdata.
// Source: Data_FacetsFor db::FacetsFor db::HeroFacetSpec
// Since: —
inline std::span<const db::HeroFacetSpec> FacetsFor(HeroId hero) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FacetsFor) {
    return detail::g_Api->Data_FacetsFor(hero);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::FacetsFor(hero);
#else
  return {};
#endif
}

// What: Finds one facet of a hero by FNV-1a name hash; null when absent.
// Low-level: Data_FindFacet verb in bridge builds, db::FindFacet in Direct builds.
// Cost: no allocation; one verb call; the pointer borrows host .rdata.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call; the pointer borrows host .rdata.
// Source: Data_FindFacet db::FindFacet db::HeroFacetSpec
// Since: —
inline const db::HeroFacetSpec *FindFacet(HeroId hero,
                                          uint32_t name_hash) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindFacet) {
    return detail::g_Api->Data_FindFacet(hero, name_hash);
  }
#if defined(DOTA_BACKEND_DIRECT)
  return db::FindFacet(hero, name_hash);
#else
  return nullptr;
#endif
}

// What: Returns the number of known engine-global spec rows.
// Low-level: Data_GlobalCount verb; Direct builds use globals::kGlobalCount.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable; the census is fixed for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_GlobalCount
// Since: —
inline std::size_t GlobalCount() noexcept {
  if (detail::g_Api && detail::g_Api->Data_GlobalCount) {
    return detail::g_Api->Data_GlobalCount();
  }
#if defined(DOTA_BACKEND_DIRECT)
  return globals::kGlobalCount;
#else
  return 0u;
#endif
}

// Derived scalar reads used by the migrated SDK headers. Each is a thin
// wrapper over one primitive verb (bridge) or db:: helper (Direct), so
// plugin TUs never parse the tables for them.
// What: Returns which save kinds counter a threat (None when unknown).
// Low-level: FindThreat(buff)->counter_mask, i.e. one Data_FindThreatSpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindThreatSpec
// Since: —
inline Enum::SaveKind ThreatCounterMask(BuffId buff) noexcept {
  const db::ThreatSpec *threat = FindThreat(buff);
  return threat != nullptr ? threat->counter_mask : Enum::SaveKind::None;
}

// What: Returns the save kinds an item provides (None for ordinary items, None when unknown).
// Low-level: FindItem(item)->save_kinds, i.e. one Data_FindItemSpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindItemSpec
// Since: —
inline Enum::SaveKind ItemSaveKinds(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? spec->save_kinds : Enum::SaveKind::None;
}

// What: Returns the shop cost of an item in gold, 0 when unknown or the row is missing.
// Low-level: FindItem(item)->cost, i.e. one Data_FindItemSpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindItemSpec
// Since: —
inline int32_t ItemCost(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? static_cast<int32_t>(spec->cost) : 0;
}

// What: Returns the neutral-drop tier of an item, 0 for non-neutral drops.
// Low-level: FindItem(item)->neutral_tier, i.e. one Data_FindItemSpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindItemSpec
// Since: —
inline uint8_t NeutralTier(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? spec->neutral_tier : 0u;
}

// What: Returns how far an item pushes its target as a typed Distance, 0 when the row is missing.
// Low-level: FindItem(item)->push_distance, i.e. one Data_FindItemSpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: Distance (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindItemSpec
// Since: —
inline Distance ItemPushDistance(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return Distance{spec != nullptr ? spec->push_distance : 0.0f};
}

// What: Returns the range at which a tether buff breaks as a typed Distance, 0 when unknown.
// Low-level: FindThreat(buff)->tether_break_range, i.e. one Data_FindThreatSpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: Distance (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindThreatSpec
// Since: —
inline Distance TetherBreakRange(BuffId buff) noexcept {
  const db::ThreatSpec *threat = FindThreat(buff);
  return Distance{threat != nullptr ? threat->tether_break_range : 0.0f};
}

// What: Tests whether an ability deals damage and is classified as a nuke (flagged nuke or damage > 0).
// Low-level: FindAbility(id) flags is_nuke or damage > 0, i.e. one Data_FindAbilitySpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindAbilitySpec
// Since: —
inline bool IsNuke(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr && (spec->is_nuke || spec->damage > 0.0f);
}

// What: Tests whether an ability stuns or otherwise disables (a stun or other hard disable).
// Low-level: FindAbility(id)->is_stun_or_disable, i.e. one Data_FindAbilitySpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindAbilitySpec
// Since: —
inline bool IsDisable(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr && spec->is_stun_or_disable;
}

// What: Tests whether an ability heals, shields or restores mana (a save).
// Low-level: FindAbility(id) flags is_heal/is_shield/is_mana_restore, i.e. one Data_FindAbilitySpec verb.
// Cost: no allocation; one verb call.
// Thread: any thread; host rows are immutable for the process lifetime.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one verb call.
// Source: Data_FindAbilitySpec
// Since: —
inline bool IsSave(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr &&
         (spec->is_heal || spec->is_shield || spec->is_mana_restore);
}

} // namespace dota::host_data
