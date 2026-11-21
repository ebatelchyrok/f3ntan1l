// Minimal fixture for the committed localization fallback path.
#pragma once

#include <array>
#include <cstdint>

namespace dota::loc {

struct Entry {
  uint32_t token;
  uint32_t internal_hash;
  uint8_t kind;
};

inline constexpr std::array<Entry, 2> kEntries = {{
    {0x11111111u, 0x22222222u, 0u},
    {0x33333333u, 0x44444444u, 1u},
}};

} // namespace dota::loc
