// Minimal fixture for the committed game-events fallback path.
#pragma once

#include <array>
#include <cstdint>

namespace host::game_events {

struct Key {
  uint32_t event_id;
  uint32_t key_hash;
  const char *name;
  const char *type;
};

struct Event {
  uint32_t id;
  const char *name;
  uint32_t key_begin;
  uint32_t key_count;
};

inline constexpr std::array<Event, 1> kEvents = {{
    {0x00000001u, "evt_one", 0u, 1u},
}};

inline constexpr std::array<Key, 1> kKeys = {{
    {0x00000001u, 0x00000002u, "Key", "short"},
}};

} // namespace host::game_events
