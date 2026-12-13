#pragma once

// SAM-136: verb-backed reads of the host-canonical data tables.
//
// The generated globals and game_database tables live in the host image
// (host/src/data_tables_globals.cpp and data_tables_db.cpp); these helpers
// let plugin code read rows without embedding the tables in every TU.
// Hosted mode goes through the Data_Find*Spec verbs; Direct (hostless) mode
// falls back to the local constexpr tables, so the same code builds and
// runs without a host. Ability specials ride the existing
// Data_EvalAbilitySpecial and Data_FindAbilityVData verbs.

#include "dota/detail/abi_autogen.hpp"
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/globals.gen.hpp"

namespace dota::host_data {

inline const db::HeroSpec *FindHero(HeroId hero) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindHeroSpec) {
    return detail::g_Api->Data_FindHeroSpec(hero);
  }
  return db::FindHero(hero);
}

inline const db::AbilitySpec *FindAbility(AbilityId ability) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindAbilitySpec) {
    return detail::g_Api->Data_FindAbilitySpec(ability);
  }
  return db::FindAbility(ability);
}

inline const db::ItemSpec *FindItem(ItemId item) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindItemSpec) {
    return detail::g_Api->Data_FindItemSpec(item);
  }
  return db::FindItem(item);
}

inline const globals::GlobalSpec *FindGlobal(uint32_t name_hash) noexcept {
  if (detail::g_Api && detail::g_Api->Data_FindGlobalSpec) {
    return detail::g_Api->Data_FindGlobalSpec(name_hash);
  }
  return globals::FindGlobal(name_hash);
}

} // namespace dota::host_data
