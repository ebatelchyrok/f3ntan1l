#pragma once

{{ banner }}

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

constexpr const ConCommandSpec *FindConCommandSpec(std::uint32_t name_hash) noexcept {
  for (const auto &spec : kConCommandSpecs) {
    if (static_cast<std::uint32_t>(spec.id) == name_hash) {
      return &spec;
    }
  }
  return nullptr;
}

constexpr std::string_view ConCommandName(Enum::ConCommandId id) noexcept {
  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->name : std::string_view{};
}

constexpr bool IsConCommandChildOf(Enum::ConCommandId parent,
                                   Enum::ConCommandId child) noexcept {
  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(child));
  return spec != nullptr && spec->parent != 0 &&
         spec->parent == static_cast<std::uint32_t>(parent);
}

} // namespace dota

