#pragma once

{{ banner }}

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::Enum {

enum class ConVarId : uint32_t {
{%- for r in rows %}
  {{ r.ident }} = 0x{{ r.hash }}u,
{%- endfor %}
};

} // namespace dota::Enum

namespace dota {

// Engine value type of a registered ConVar (client.dll type table:
// 0=int8 1=uint8 2=int16 3=uint16 4=int32 5=uint32 6=int64 7=uint64
// 8=float32 9=float64 10=string 11=color 12=vector2 13=vector3
// 14=vector4 15=qangle 16=vectorws 17=undefined).
enum class ConVarKind : uint8_t {
  Int8,
  UInt8,
  Int16,
  UInt16,
  Int32,
  UInt32,
  Int64,
  UInt64,
  Float32,
  Float64,
  String,
  Color,
  Vector2,
  Vector3,
  Vector4,
  QAngle,
  VectorWs,
  Undefined,
  Unknown,
};

struct ConVarSpec {
  Enum::ConVarId id;
  std::string_view name;
  ConVarKind kind;
  std::uint64_t flags;
  bool cheat_protected = false;
  std::string_view help;
  std::uint32_t parent = 0; // 0 == root ConVar (uint32_t keeps this header dependency-free)
};

inline constexpr ConVarSpec kConVarSpecs[{{ count }}] = {
{%- for r in rows %}
  {Enum::ConVarId::{{ r.ident }}, "{{ r.name }}", ConVarKind::{{ r.kind }}, {{ r.flags }}, {{ r.cheat }}, "{{ r.help }}", {{ r.parent }}},{{ r.doc }}
{%- endfor %}
};

namespace detail {

// FNV-1a 32 over the name, same function as dota::Hash32 (kept local so this
// header stays dependency-free).
consteval std::uint32_t ConVarFnv1a32(std::string_view s) noexcept {
  std::uint32_t h = 2166136261u;
  for (const char c : s) {
    h ^= static_cast<std::uint8_t>(c);
    h *= 16777619u;
  }
  return h;
}

// Compile-time registry self-check: every id is the FNV-1a of its name, ids
// are unique, and every non-zero parent names another entry.
template <std::size_t N>
consteval bool ConVarRegistryValid(const ConVarSpec (&specs)[N]) noexcept {
  for (std::size_t i = 0; i < N; ++i) {
    const auto id = static_cast<std::uint32_t>(specs[i].id);
    if (id != ConVarFnv1a32(specs[i].name)) return false;
    for (std::size_t j = i + 1; j < N; ++j) {
      if (id == static_cast<std::uint32_t>(specs[j].id)) return false;
    }
    if (specs[i].parent != 0) {
      bool found = false;
      for (std::size_t j = 0; j < N; ++j) {
        found = found || specs[i].parent == static_cast<std::uint32_t>(specs[j].id);
      }
      if (!found) return false;
    }
  }
  return true;
}

} // namespace detail

static_assert(detail::ConVarRegistryValid(kConVarSpecs),
              "ConVar registry: id != FNV-1a(name), duplicate id, or dangling parent");

[[nodiscard]] constexpr const ConVarSpec *FindConVarSpec(std::uint32_t name_hash) noexcept {
  for (const auto &spec : kConVarSpecs) {
    if (static_cast<std::uint32_t>(spec.id) == name_hash) {
      return &spec;
    }
  }
  return nullptr;
}

[[nodiscard]] constexpr std::string_view ConVarName(Enum::ConVarId id) noexcept {
  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->name : std::string_view{};
}

[[nodiscard]] constexpr bool IsConVarChildOf(Enum::ConVarId parent,
                               Enum::ConVarId child) noexcept {
  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(child));
  return spec != nullptr && spec->parent != 0 &&
         spec->parent == static_cast<std::uint32_t>(parent);
}

[[nodiscard]] constexpr ConVarKind ConVarKindOf(Enum::ConVarId id) noexcept {
  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->kind : ConVarKind::Unknown;
}

} // namespace dota

