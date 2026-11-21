// Minimal fixture for the committed netprops fallback path.
#pragma once
#ifndef SDK_GEN_DOTA2_NETPROPS_HPP
#define SDK_GEN_DOTA2_NETPROPS_HPP

#include <array>
#include <cstdint>

namespace schema_netprops {

struct FieldMeta {
  uint32_t class_hash;
  uint32_t field_hash;
  uint32_t meta_hash;
  const char *class_name;
  const char *field_name;
  const char *meta;
};

inline constexpr std::array<FieldMeta, 2> kFieldMeta = {{
    {0x11111111u, 0x00000000u, 0x22222222u, "C_Foo", "",
     "MPropertyFriendlyName"},
    {0x11111111u, 0x33333333u, 0x44444444u, "C_Foo", "m_iHealth",
     "MNetworkChangeCallback"},
}};

} // namespace schema_netprops

#endif // SDK_GEN_DOTA2_NETPROPS_HPP
