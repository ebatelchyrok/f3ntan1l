// SAM-136: host-canonical game_database tables (data in host).
//
// The generated game_database.gen.hpp (~0.9 MB of constexpr tables) lives in
// the host image through this dedicated TU, mirroring the
// ability_specials_lookup.cpp pattern: including the data header in a huge
// TU (schema_bridge_*.cpp) pushes MSVC into C1060, so the table gets its own
// tiny TU. Plugins read rows through the Data_Find*Spec verbs
// (DOTA_SDK_API_TABLE); the definitions are declared in
// schema_bridge_internal.hpp and bound into CoreApiTable automatically.

#include "dota/detail/bridge_def.hpp"
#include "dota/generated/game_database.gen.hpp"

#include <cstddef>
#include <span>
#include <type_traits>

namespace host_impl {

// Drift guards: bridge_def.hpp only carries opaque ID declarations, so a
// generator change of an underlying type must fail here, not silently ODR.
static_assert(std::is_same_v<std::underlying_type_t<dota::HeroId>,
                             std::uint32_t>,
              "SAM-136: HeroId underlying type drifted");
static_assert(std::is_same_v<std::underlying_type_t<dota::AbilityId>,
                             std::uint32_t>,
              "SAM-136: AbilityId underlying type drifted");
static_assert(std::is_same_v<std::underlying_type_t<dota::ItemId>,
                             std::uint32_t>,
              "SAM-136: ItemId underlying type drifted");
static_assert(std::is_same_v<std::underlying_type_t<dota::BuffId>,
                             std::uint32_t>,
              "SAM-136: BuffId underlying type drifted");

const dota::db::HeroSpec *Data_FindHeroSpec(dota::HeroId hero) {
  return dota::db::FindHero(hero);
}

const dota::db::AbilitySpec *Data_FindAbilitySpec(dota::AbilityId ability) {
  return dota::db::FindAbility(ability);
}

const dota::db::ItemSpec *Data_FindItemSpec(dota::ItemId item) {
  return dota::db::FindItem(item);
}

// SAM-136 round-1: the Linken-popper set is host .rdata; the plugin wraps it
// in a span without parsing game_database.gen.hpp in its own TU.
std::span<const dota::ItemId> Data_LinkensPoppers() {
  return {dota::db::kLinkensPoppers.data(), dota::db::kLinkensPoppers.size()};
}

float Data_ItemCastRange(dota::ItemId item) {
  const dota::db::ItemSpec *spec = dota::db::FindItem(item);
  return spec != nullptr ? spec->cast_range : 0.0f;
}

// SAM-136 round-2: generic runtime lookups so thin TUs never parse the
// tables. Spans point at host .rdata (stable for the process lifetime,
// like Data_LinkensPoppers).
const dota::db::ThreatSpec *Data_FindThreatSpec(dota::BuffId buff) {
  return dota::db::FindThreat(buff);
}

std::span<const dota::db::RecipeSpec> Data_RecipesFor(dota::ItemId item) {
  return dota::db::RecipesFor(item);
}

std::span<const dota::AbilityId> Data_TalentsFor(dota::HeroId hero) {
  return dota::db::TalentsFor(hero);
}

std::span<const dota::db::HeroFacetSpec> Data_FacetsFor(dota::HeroId hero) {
  return dota::db::FacetsFor(hero);
}

const dota::db::HeroFacetSpec *Data_FindFacet(dota::HeroId hero,
                                             uint32_t name_hash) {
  return dota::db::FindFacet(hero, name_hash);
}

} // namespace host_impl
