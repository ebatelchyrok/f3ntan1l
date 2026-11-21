#pragma once

// Thin accessor over the generated VPK AbilityValues table
// (dota/generated/ability_specials.gen.hpp).
//
// The table header is ~1 MB of constexpr data. schema_bridge.cpp is already a
// huge translation unit, so including the data header there pushes MSVC into
// C1060 (out of compiler heap). A dedicated tiny TU includes the generated
// header and exposes these POD views; callers binary-search by
// (ability_hash, key_hash) and sample level-indexed float runs lazily.

#include <cstdint>

namespace host {

// Mirrors dota::ability_specials::PoolSpan.
struct AbilitySpecialSpan {
  uint32_t offset;
  uint16_t count;
};

// Mirrors dota::ability_specials::AbilitySpecialRow (without ability/key).
struct AbilitySpecialRowView {
  uint32_t talent_hash;
  AbilitySpecialSpan base;
  AbilitySpecialSpan talent;
  AbilitySpecialSpan scepter;
  AbilitySpecialSpan shard;
};

// False when (ability_hash, key_hash) has no VPK AbilityValues row.
bool FindAbilitySpecialRow(uint32_t ability_hash, uint32_t key_hash,
                           AbilitySpecialRowView *out);

// Level is clamped into [1, count]; count == 0 yields 0.
float SampleAbilitySpecialSpan(AbilitySpecialSpan span, int32_t level);

} // namespace host
