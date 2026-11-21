#pragma once
#ifndef FENTANYL_CODEGEN_LUA_FALLBACK_HPP
#define FENTANYL_CODEGEN_LUA_FALLBACK_HPP

// Offline fallbacks for the ThreatData tables, ported from
// tools/gen_domain_sdk.py FALLBACK_THREATS / FALLBACK_TETHER_RANGES.
//
// The reference seeds its Lua database with these entries and then overlays the
// real dumps on top, so a modifier that exists in the fallback but not in the
// current dump still becomes a `kThreats` row. On the current build that is
// `modifier_skywrath_mage_mystic_flare` (the dump lost its THREAT_PROFILE
// entry), which is why the committed header carries 260 threats rather than
// the 259 the dump alone yields.
//
// The data is kept as Lua source text so it is parsed by the same reader as the
// dumps: no second encoding can drift from the reference's literal semantics.
// Items / heroes / save-kind fallbacks are *not* seeded (documented gap): the
// dumps always carry those tables, and without any Lua lib the tool refuses to
// invent gameplay rows.

#include <string_view>

namespace fentanyl::codegen {

std::string_view FallbackThreatProfileLua();
std::string_view FallbackThreatTetherRangeLua();

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_LUA_FALLBACK_HPP
