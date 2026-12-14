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
// dereference ItemSpec (whose definition stays in game_database.gen.hpp).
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

} // namespace dota::host_data
