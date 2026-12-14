#pragma once

{{ banner }}

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::Enum {

enum class ConCommandId : uint32_t {
{%- for r in rows %}
  {{ r.ident }} = 0x{{ r.hash }}u,
{%- endfor %}
};

} // namespace dota::Enum

namespace dota {

// Compile-time console-command registry. Commands take free-form string
// args at call time (see ConCommand::Run in dota/query.hpp); typed arg
// descriptors are a follow-up needing callback-signature analysis.
struct ConCommandSpec {
  Enum::ConCommandId id;
  std::string_view name;
  std::uint64_t flags;
  bool cheat_protected = false;
  std::string_view help;
  std::uint32_t parent = 0; // 0 == root command
};

inline constexpr ConCommandSpec kConCommandSpecs[{{ count }}] = {
{%- for r in rows %}
  {Enum::ConCommandId::{{ r.ident }}, "{{ r.name }}", {{ r.flags }}, {{ r.cheat }}, "{{ r.help }}", {{ r.parent }}}, {{ r.doc }}
{%- endfor %}
};

namespace detail {

// FNV-1a 32 over the name, same function as dota::Hash32 (kept local so this
// header stays dependency-free).
consteval std::uint32_t ConCommandFnv1a32(std::string_view s) noexcept {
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
consteval bool ConCommandRegistryValid(const ConCommandSpec (&specs)[N]) noexcept {
  for (std::size_t i = 0; i < N; ++i) {
    const auto id = static_cast<std::uint32_t>(specs[i].id);
    if (id != ConCommandFnv1a32(specs[i].name)) return false;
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

static_assert(detail::ConCommandRegistryValid(kConCommandSpecs),
              "ConCommand registry: id != FNV-1a(name), duplicate id, or dangling parent");

[[nodiscard]] constexpr const ConCommandSpec *FindConCommandSpec(std::uint32_t name_hash) noexcept {
  for (const auto &spec : kConCommandSpecs) {
    if (static_cast<std::uint32_t>(spec.id) == name_hash) {
      return &spec;
    }
  }
  return nullptr;
}

[[nodiscard]] constexpr std::string_view ConCommandName(Enum::ConCommandId id) noexcept {
  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->name : std::string_view{};
}

[[nodiscard]] constexpr bool IsConCommandChildOf(Enum::ConCommandId parent,
                                   Enum::ConCommandId child) noexcept {
  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(child));
  return spec != nullptr && spec->parent != 0 &&
         spec->parent == static_cast<std::uint32_t>(parent);
}

} // namespace dota

