#pragma once

// SAM-230 (plan_v3 V-03): edition gate shared by the COFF, DLL and
// manual-map load paths (all three call this). Separated from host_core.hpp:
// only <fn/manifest.hpp> + std, no Windows.h, so the verdict mapping and
// the refusal texts are pinnable by tests/fentanyl_sdk_tests.cpp (which
// includes this file as "../host/include/edition_gate.hpp", like replay.hpp).
#include <fn/manifest.hpp>

#include <cstdint>
#include <string>

namespace host {

// Returns "" when the plugin may load; otherwise the user-facing reason:
// an older edition names the `f3n migrate` command that rewrites it, a
// newer edition asks for a newer host. A plugin without the
// DotaPluginEdition export (legacy, has_edition false) loads as before:
// the table is append-only.
inline std::string EditionGateCheck(bool plugin_has_edition,
                                    uint32_t plugin_edition) {
  const ::fn::EditionVerdict v = ::fn::CheckEdition(
      ::fn::kCurrentEdition, plugin_has_edition, plugin_edition);
  if (v == ::fn::EditionVerdict::Load)
    return {};
  if (v == ::fn::EditionVerdict::Migrate)
    return "plugin edition " + std::to_string(plugin_edition) +
           " does not match host edition " +
           std::to_string(::fn::kCurrentEdition) +
           " (run `f3n migrate --edition " +
           std::to_string(::fn::kCurrentEdition) +
           "`, see docs/migrate.md)";
  return "plugin edition " + std::to_string(plugin_edition) +
         " needs a newer host (host edition " +
         std::to_string(::fn::kCurrentEdition) + "; see docs/migrate.md)";
}

}  // namespace host
