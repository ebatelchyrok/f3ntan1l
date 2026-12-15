#pragma once

// SAM-164 (plan_v3 K-05): verb descriptors. Each DOTA_SDK_API_TABLE row is a
// syscall with a level, a capability, a group + since version and a cost
// class. Unannotated rows default to level=Unmarked (game thread only,
// plan_v3 R-08/Q-07), cap=None, cost=Normal; tools/gen_api_verbs.py merges
// the table + DOTA_VERB annotations into api_verbs_gen.hpp (one table).
//
// CRT-free: only constexpr, string_view and uint64_t; no containers.

#include "dota/coff_caps.hpp"
#include "dota/detail/bridge_def.hpp"

#include <cstdint>
#include <string_view>

namespace dota::abi {

// R-08 levels. Unmarked = not inventoried yet (wave 2); effective level is
// Game until the row is marked (Q-07).
enum class ApiVerbLevel : std::uint8_t {
  Unmarked = 0,
  Any = 1,
  ReadPhase = 2,
  Game = 3,
  Draw = 4,
  Raw = 5,
};

// K-05 price class (coarse; exact numbers live in bench/ for hot verbs).
enum class ApiVerbCost : std::uint8_t {
  Trivial = 0,
  Cheap = 1,
  Normal = 2,
  Heavy = 3,
};

struct ApiVerbDesc {
  const char *name = "";
  const char *group = "";
  ApiVerbLevel level = ApiVerbLevel::Unmarked;
  // Required dota::coff:: capability bits (0 = none). kCapRaw (Unsafe group)
  // and kCapServices (Service_* open/provide) are used; the field is a mask
  // so more rights can gate verbs without layout churn (mask width is fixed).
  std::uint64_t cap = 0;
  std::uint16_t since_major = 0;
  std::uint16_t since_minor = 0;
  ApiVerbCost cost = ApiVerbCost::Normal;
};

// What: effective thread level of a verb (R-08 default rule).
// Low-level: pure constexpr over the descriptor, no verbs.
// Cost: none (compile time).
// Thread: any.
inline constexpr ApiVerbLevel EffectiveLevel(ApiVerbDesc d) noexcept {
  return d.level == ApiVerbLevel::Unmarked ? ApiVerbLevel::Game : d.level;
}

// What: level name for diagnostics (import denial, dev thread check).
// Low-level: none. Cost: none. Thread: any.
inline constexpr std::string_view LevelName(ApiVerbLevel l) noexcept {
  switch (l) {
  case ApiVerbLevel::Any:
    return "Any";
  case ApiVerbLevel::ReadPhase:
    return "ReadPhase";
  case ApiVerbLevel::Game:
    return "Game";
  case ApiVerbLevel::Draw:
    return "Draw";
  case ApiVerbLevel::Raw:
    return "Raw";
  default:
    return "Unmarked";
  }
}

// Generated table (api_verbs_gen.hpp) holds one row per X entry in table
// order plus FindVerbDesc; this header holds only the vocabulary.

} // namespace dota::abi
