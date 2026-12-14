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

// What: hero spec row for a hero id (base stats, attack shape, costs).
// Low-level: Data_FindHeroSpec bridge verb; Direct falls back to db::FindHero.
// Cost: one verb call, no allocation; the pointer borrows host .rdata.
// Thread: any; rows are immutable for the process lifetime.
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

// What: ability spec row for an ability id (behavior, damage, costs).
// Low-level: Data_FindAbilitySpec bridge verb; Direct falls back to db::FindAbility.
// Cost: one verb call, no allocation; the pointer borrows host .rdata.
// Thread: any; rows are immutable for the process lifetime.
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

// What: item spec row for an item id (cost, behavior, ranges).
// Low-level: Data_FindItemSpec bridge verb; Direct falls back to db::FindItem.
// Cost: one verb call, no allocation; the pointer borrows host .rdata.
// Thread: any; rows are immutable for the process lifetime.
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

// What: engine-global spec row by FNV-1a name hash (module, finder, size).
// Low-level: Data_FindGlobalSpec bridge verb; Direct falls back to globals::FindGlobal.
// Cost: one verb call, no allocation; the pointer borrows host .rdata.
// Thread: any; rows are immutable for the process lifetime.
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

// What: span of item ids whose active pops Linken's Sphere.
// Low-level: Data_LinkensPoppers bridge verb; Direct falls back to db::LinkensPoppers.
// Cost: one verb call, no allocation; the span borrows host .rdata.
// Thread: any; the array is immutable for the process lifetime.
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

// What: static cast range of an item spec row, without exposing the row.
// Low-level: Data_ItemCastRange bridge verb; Direct reads db::FindItem once.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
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

// What: threat spec row for a buff id (counter mask, timing, delivery).
// Low-level: Data_FindThreatSpec bridge verb; Direct falls back to db::FindThreat.
// Cost: one verb call, no allocation; the pointer borrows host .rdata.
// Thread: any; rows are immutable for the process lifetime.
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

// What: every recipe alternative combining into an item.
// Low-level: Data_RecipesFor bridge verb; Direct falls back to db::RecipesFor.
// Cost: one verb call, no allocation; the span borrows host .rdata.
// Thread: any; tables are immutable for the process lifetime.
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

// What: level 10..25 talent ability ids of a hero (may be empty).
// Low-level: Data_TalentsFor bridge verb; Direct falls back to db::TalentsFor.
// Cost: one verb call, no allocation; the span borrows host .rdata.
// Thread: any; tables are immutable for the process lifetime.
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

// What: whether a talent ability id is in the hero's talent list.
// Low-level: linear scan over TalentsFor (at most 8 entries).
// Cost: one TalentsFor verb call plus up to 8 comparisons, no allocation.
// Thread: any; tables are immutable for the process lifetime.
inline bool HasTalent(HeroId hero, AbilityId talent) noexcept {
  for (AbilityId id : TalentsFor(hero)) {
    if (id == talent) {
      return true;
    }
  }
  return false;
}

// What: selectable facets declared for a hero (name only).
// Low-level: Data_FacetsFor bridge verb; Direct falls back to db::FacetsFor.
// Cost: one verb call, no allocation; the span borrows host .rdata.
// Thread: any; tables are immutable for the process lifetime.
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

// What: one facet of a hero by FNV-1a name hash, null when absent.
// Low-level: Data_FindFacet bridge verb; Direct falls back to db::FindFacet.
// Cost: one verb call, no allocation; the pointer borrows host .rdata.
// Thread: any; tables are immutable for the process lifetime.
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

// What: how many engine globals the host image exposes.
// Low-level: Data_GlobalCount bridge verb; Direct falls back to globals::kGlobalCount.
// Cost: one verb call, no allocation.
// Thread: any; the census is fixed for the process lifetime.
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

// What: SaveKind bits that counter a threat buff (None when unknown).
// Low-level: one FindThreat read, then the row's counter_mask field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline Enum::SaveKind ThreatCounterMask(BuffId buff) noexcept {
  const db::ThreatSpec *threat = FindThreat(buff);
  return threat != nullptr ? threat->counter_mask : Enum::SaveKind::None;
}

// What: SaveKind bits an item provides (None for ordinary items).
// Low-level: one FindItem read, then the row's save_kinds field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline Enum::SaveKind ItemSaveKinds(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? spec->save_kinds : Enum::SaveKind::None;
}

// What: shop gold cost of an item, 0 when the row is missing.
// Low-level: one FindItem read, then the row's cost field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline int32_t ItemCost(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? static_cast<int32_t>(spec->cost) : 0;
}

// What: neutral-drop tier of an item, 0 for non-neutral drops.
// Low-level: one FindItem read, then the row's neutral_tier field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline uint8_t NeutralTier(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? spec->neutral_tier : 0u;
}

// What: push distance of an item effect, 0 when the row is missing.
// Low-level: one FindItem read, then the row's push_distance field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline Distance ItemPushDistance(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return Distance{spec != nullptr ? spec->push_distance : 0.0f};
}

// What: distance that breaks a threat tether, 0 when unknown.
// Low-level: one FindThreat read, then the row's tether_break_range field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline Distance TetherBreakRange(BuffId buff) noexcept {
  const db::ThreatSpec *threat = FindThreat(buff);
  return Distance{threat != nullptr ? threat->tether_break_range : 0.0f};
}

// What: whether an ability deals damage (flagged nuke or positive damage).
// Low-level: one FindAbility read, then is_nuke/damage fields.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline bool IsNuke(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr && (spec->is_nuke || spec->damage > 0.0f);
}

// What: whether an ability stuns or otherwise disables.
// Low-level: one FindAbility read, then the is_stun_or_disable field.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline bool IsDisable(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr && spec->is_stun_or_disable;
}

// What: whether an ability heals, shields, or restores mana.
// Low-level: one FindAbility read, then is_heal/is_shield/is_mana_restore.
// Cost: one verb call, no allocation.
// Thread: any; rows are immutable for the process lifetime.
inline bool IsSave(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr &&
         (spec->is_heal || spec->is_shield || spec->is_mana_restore);
}

} // namespace dota::host_data
