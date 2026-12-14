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

// Static cast range of an item spec row. Scalar verb so callers never have to
// dereference ItemSpec (whose definition stays in game_database_spec.gen.hpp).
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

inline bool HasTalent(HeroId hero, AbilityId talent) noexcept {
  for (AbilityId id : TalentsFor(hero)) {
    if (id == talent) {
      return true;
    }
  }
  return false;
}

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
inline Enum::SaveKind ThreatCounterMask(BuffId buff) noexcept {
  const db::ThreatSpec *threat = FindThreat(buff);
  return threat != nullptr ? threat->counter_mask : Enum::SaveKind::None;
}

inline Enum::SaveKind ItemSaveKinds(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? spec->save_kinds : Enum::SaveKind::None;
}

inline int32_t ItemCost(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? static_cast<int32_t>(spec->cost) : 0;
}

inline uint8_t NeutralTier(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return spec != nullptr ? spec->neutral_tier : 0u;
}

inline Distance ItemPushDistance(ItemId item) noexcept {
  const db::ItemSpec *spec = FindItem(item);
  return Distance{spec != nullptr ? spec->push_distance : 0.0f};
}

inline Distance TetherBreakRange(BuffId buff) noexcept {
  const db::ThreatSpec *threat = FindThreat(buff);
  return Distance{threat != nullptr ? threat->tether_break_range : 0.0f};
}

inline bool IsNuke(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr && (spec->is_nuke || spec->damage > 0.0f);
}

inline bool IsDisable(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr && spec->is_stun_or_disable;
}

inline bool IsSave(AbilityId id) noexcept {
  const db::AbilitySpec *spec = FindAbility(id);
  return spec != nullptr &&
         (spec->is_heal || spec->is_shield || spec->is_mana_restore);
}

} // namespace dota::host_data
