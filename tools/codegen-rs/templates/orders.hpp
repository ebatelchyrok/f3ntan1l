#pragma once

{{ banner }}

#include <array>
#include <cstdint>

namespace dota::Enum {

enum class UnitOrder : uint32_t {
{%- for r in rows %}
  {{ r.ident }} = {{ r.value }},
{%- endfor %}
};

// Bitmask of OrderEvent fields populated by an order.
inline constexpr uint8_t kOrderArgTarget = 1u;
inline constexpr uint8_t kOrderArgPos = 2u;
inline constexpr uint8_t kOrderArgDir = 4u;
inline constexpr uint8_t kOrderArgAbility = 8u;
inline constexpr uint8_t kOrderArgNum = 16u;

struct OrderDescriptor {
  UnitOrder id;
  const char *schema_name;
  uint8_t args;
  const char *doc;
};

inline constexpr OrderDescriptor kOrderDescriptors[{{ count }}] = {
{%- for r in rows %}
  {UnitOrder::{{ r.ident }}, "{{ r.schema }}", 0x{{ r.mask }}u, "{{ r.doc }}"},
{%- endfor %}
};

constexpr const OrderDescriptor *FindOrderDescriptor(UnitOrder id) noexcept {
  for (const auto &d : kOrderDescriptors) {
    if (d.id == id) return &d;
  }
  return nullptr;
}

} // namespace dota::Enum

