// `--emit engine-interfaces` -> engine_interfaces.gen.hpp (registry v2).
//
// The emitter is deliberately split from the data: src/interface_registry.cpp
// holds the IDA-verified seed, this file only derives the identity hashes,
// validates the invariants, renders the header and checks it against the
// committed v1 artifacts. No IR, VPK or game process is involved, so the output
// depends on the seed alone and is byte-stable by construction.

#include "fentanyl/codegen/emit_engine_interfaces.hpp"

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

using Spec = EngineInterfaceDescriptor;

bool EndsWith(std::string_view text, std::string_view suffix) noexcept {
  return text.size() >= suffix.size() &&
         text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

// "tier0.dll" -> "tier0"; empty when the module is not a DLL name.
std::string ModuleStem(std::string_view module) {
  if (!EndsWith(module, ".dll")) {
    return {};
  }
  return std::string(module.substr(0, module.size() - 4));
}

// dota::InterfaceId member spelling: "<stem>_dll::<name>".
std::string InterfaceIdKey(std::string_view module, std::string_view name) {
  const std::string stem = ModuleStem(module);
  if (stem.empty() || name.empty()) {
    return {};
  }
  std::string key = stem;
  key += "_dll::";
  key += name;
  return key;
}

// "<stem>_dll_<name>": the committed InterfaceId enum member.
std::string InterfaceIdMember(std::string_view module, std::string_view name) {
  const std::string stem = ModuleStem(module);
  if (stem.empty() || name.empty()) {
    return {};
  }
  std::string member = stem;
  member += "_dll_";
  member += name;
  return member;
}

std::string Hex8(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%08x", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

bool SpecLess(const Spec &a, const Spec &b) noexcept {
  const std::string_view a_module =
      a.module == nullptr ? std::string_view{} : std::string_view{a.module};
  const std::string_view b_module =
      b.module == nullptr ? std::string_view{} : std::string_view{b.module};
  if (a_module != b_module) {
    return a_module < b_module;
  }
  const std::string_view a_name =
      a.names[0] == nullptr ? std::string_view{} : std::string_view{a.names[0]};
  const std::string_view b_name =
      b.names[0] == nullptr ? std::string_view{} : std::string_view{b.names[0]};
  return a_name < b_name;
}

std::string RowLabel(const Spec &spec, std::size_t index) {
  std::string label = "row " + std::to_string(index) + " (";
  label += spec.module == nullptr ? "?" : spec.module;
  label += "/";
  label += spec.names[0] == nullptr ? "?" : spec.names[0];
  label += ")";
  return label;
}

bool ParseHex32(std::string_view text, std::size_t at, std::uint32_t &value) {
  if (at == std::string_view::npos || at + 2 > text.size() || text[at] != '0' ||
      (text[at + 1] != 'x' && text[at + 1] != 'X')) {
    return false;
  }
  std::size_t begin = at + 2;
  std::size_t end = begin;
  while (end < text.size() && ((text[end] >= '0' && text[end] <= '9') ||
                               (text[end] >= 'a' && text[end] <= 'f') ||
                               (text[end] >= 'A' && text[end] <= 'F'))) {
    ++end;
  }
  if (end == begin) {
    return false;
  }
  std::uint32_t parsed = 0;
  const auto result =
      std::from_chars(text.data() + begin, text.data() + end, parsed, 16);
  if (result.ec != std::errc() || result.ptr != text.data() + end) {
    return false;
  }
  value = parsed;
  return true;
}

std::string Trim(std::string_view text) {
  std::size_t begin = 0;
  std::size_t end = text.size();
  while (begin < end &&
         (text[begin] == ' ' || text[begin] == '\t' || text[begin] == '\r')) {
    ++begin;
  }
  while (end > begin && (text[end - 1] == ' ' || text[end - 1] == '\t' ||
                         text[end - 1] == '\r')) {
    --end;
  }
  return std::string(text.substr(begin, end - begin));
}

// `using Name = InterfaceDescriptor<InterfaceId::member, 0xMOD, 0xVER>;`
struct CommittedDescriptor {
  std::uint32_t module_hash = 0;
  std::uint32_t name_hash = 0;
};

void ParseCommittedInterfaces(std::string_view text,
                              std::map<std::string, CommittedDescriptor> &out) {
  constexpr std::string_view kUsing = "using ";
  constexpr std::string_view kDescriptor = "InterfaceDescriptor<InterfaceId::";
  std::size_t at = 0;
  while ((at = text.find(kUsing, at)) != std::string_view::npos) {
    const std::size_t using_end = at + kUsing.size();
    const std::size_t equals = text.find(" = ", using_end);
    if (equals == std::string_view::npos) {
      break;
    }
    const std::size_t descriptor = text.find(kDescriptor, equals);
    if (descriptor == std::string_view::npos) {
      break;
    }
    // Never attach a descriptor that belongs to a later `using` statement: an
    // alias of another template type ends with ';' before any descriptor text.
    const std::size_t statement_end = text.find(';', equals);
    if (statement_end != std::string_view::npos && statement_end < descriptor) {
      at = using_end;
      continue;
    }
    const std::size_t member_begin = descriptor + kDescriptor.size();
    const std::size_t member_end = text.find(',', member_begin);
    if (member_end == std::string_view::npos) {
      break;
    }
    const std::string member =
        Trim(text.substr(member_begin, member_end - member_begin));
    CommittedDescriptor descriptor_row;
    std::uint32_t module_hash = 0;
    std::size_t cursor = member_end + 1;
    if (!ParseHex32(text, text.find("0x", cursor), module_hash)) {
      break;
    }
    cursor = text.find(',', text.find("0x", cursor));
    if (cursor == std::string_view::npos) {
      break;
    }
    std::uint32_t name_hash = 0;
    if (!ParseHex32(text, text.find("0x", cursor), name_hash)) {
      break;
    }
    descriptor_row.module_hash = module_hash;
    descriptor_row.name_hash = name_hash;
    out[member] = descriptor_row;
    at = member_end;
  }
}

// `enum class InterfaceId : uint32_t {` ... `};` -> member -> numeric value.
void ParseCommittedInterfaceIds(std::string_view text,
                                std::map<std::string, std::uint32_t> &out) {
  const std::size_t block = text.find("enum class InterfaceId : uint32_t {");
  if (block == std::string_view::npos) {
    return;
  }
  std::size_t at = text.find('\n', block);
  while (at != std::string_view::npos && at < text.size()) {
    const std::size_t line_end = text.find('\n', at + 1);
    const std::string_view line = text.substr(
        at + 1, (line_end == std::string_view::npos ? text.size() : line_end) -
                    (at + 1));
    if (line.find("=") != std::string_view::npos &&
        line.find("0x") != std::string_view::npos) {
      const std::size_t equals = line.find('=');
      const std::string member = Trim(line.substr(0, equals));
      std::uint32_t value = 0;
      if (!member.empty() && ParseHex32(line, line.find("0x"), value)) {
        out[member] = value;
      }
    }
    if (line.find("};") != std::string_view::npos) {
      return;
    }
    at = line_end;
  }
}

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendRow(std::string &out, const Spec &spec) {
  const std::string_view module = spec.module == nullptr
                                      ? std::string_view{}
                                      : std::string_view{spec.module};
  const std::string_view name = spec.names[0] == nullptr
                                    ? std::string_view{}
                                    : std::string_view{spec.names[0]};
  Append(out, "    // ");
  Append(out, module);
  Append(out, " / ");
  Append(out, name);
  Append(out, "\n    // id = FNV-1a 32(\"");
  Append(out, InterfaceIdKey(module, name));
  Append(out, "\") = dota::InterfaceId::");
  Append(out, InterfaceIdMember(module, name));
  Append(out, "\n    {0x");
  Append(out, Hex8(spec.id));
  Append(out, "u,\n     \"");
  Append(out, module);
  Append(out, "\",\n     {\"");
  Append(out, name);
  Append(out, "\", nullptr, nullptr, nullptr},\n     0x");
  Append(out, Hex8(spec.module_hash));
  Append(out, "u,  // module_hash\n     0x");
  Append(out, Hex8(spec.name_hash));
  Append(out, "u,  // name_hash\n     InterfaceFeature::");
  Append(out, EngineFeatureToken(spec.feature));
  Append(out, ",\n     InterfaceCallStatus::");
  Append(out, EngineCallStatusToken(spec.status));
  Append(out, ",\n     ");
  Append(out, spec.vt_probe ? "true" : "false");
  Append(out, "},\n");
}

} // namespace

const char *EngineFeatureToken(EngineFeature feature) noexcept {
  switch (feature) {
  case EngineFeature::Schema:
    return "Schema";
  case EngineFeature::Localization:
    return "Localization";
  case EngineFeature::Input:
    return "Input";
  case EngineFeature::Particles:
    return "Particles";
  case EngineFeature::Cvars:
    return "Cvars";
  case EngineFeature::Panorama:
    return "Panorama";
  case EngineFeature::Resources:
    return "Resources";
  case EngineFeature::Navigation:
    return "Navigation";
  }
  return "Unknown";
}

const char *EngineCallStatusToken(EngineCallStatus status) noexcept {
  switch (status) {
  case EngineCallStatus::StatusOnly:
    return "StatusOnly";
  case EngineCallStatus::LookupOnly:
    return "LookupOnly";
  case EngineCallStatus::Callable:
    return "Callable";
  }
  return "StatusOnly";
}

EngineInterfaceRegistry BuildEngineInterfaceRegistry(std::string &error) {
  error.clear();
  EngineInterfaceRegistry registry;
  registry.source = "ida_contracts";
  const std::span<const EngineInterfaceDescriptor> seed = EngineInterfaceSeed();
  registry.specs.assign(seed.begin(), seed.end());
  for (Spec &spec : registry.specs) {
    if (spec.module == nullptr || spec.names[0] == nullptr) {
      continue; // Validate reports the missing field with the row index.
    }
    spec.module_hash = Fnv1a32(std::string_view{spec.module});
    spec.name_hash = Fnv1a32(std::string_view{spec.names[0]});
    spec.id = Fnv1a32(InterfaceIdKey(spec.module, spec.names[0]));
  }
  std::sort(registry.specs.begin(), registry.specs.end(), SpecLess);
  if (!ValidateEngineInterfaceRegistry(registry, error)) {
    registry.specs.clear();
  }
  return registry;
}

bool ValidateEngineInterfaceRegistry(const EngineInterfaceRegistry &registry,
                                     std::string &error) {
  error.clear();
  if (registry.specs.empty()) {
    error = "engine interface registry is empty";
    return false;
  }
  if (registry.specs.size() != registry.committed_count ||
      registry.specs.size() != kCommittedEngineInterfaceCount) {
    error = "descriptor count " + std::to_string(registry.specs.size()) +
            " != committed pin " +
            std::to_string(kCommittedEngineInterfaceCount);
    return false;
  }

  std::map<std::uint32_t, std::size_t> seen_ids;
  for (std::size_t index = 0; index < registry.specs.size(); ++index) {
    const Spec &spec = registry.specs[index];
    const std::string label = RowLabel(spec, index);
    if (spec.module == nullptr || spec.names[0] == nullptr) {
      error = label + ": module and names[0] are required";
      return false;
    }
    const std::string_view module{spec.module};
    const std::string_view name{spec.names[0]};
    if (ModuleStem(module).empty()) {
      error = label + ": module must be a *.dll name";
      return false;
    }
    if (name.empty()) {
      error = label + ": names[0] must be non-empty";
      return false;
    }
    for (std::size_t rung = 1; rung < kEngineInterfaceLadderSize; ++rung) {
      if (spec.names[rung] != nullptr) {
        error = label + ": ladder rung " + std::to_string(rung) +
                " must stay null (no unverified fallback version)";
        return false;
      }
    }
    if (spec.module_hash != Fnv1a32(module)) {
      error = label + ": module_hash is not FNV-1a 32(module)";
      return false;
    }
    if (spec.name_hash != Fnv1a32(name)) {
      error = label + ": name_hash is not FNV-1a 32(names[0])";
      return false;
    }
    if (spec.id != Fnv1a32(InterfaceIdKey(module, name))) {
      error = label + ": id is not FNV-1a 32(\"" +
              InterfaceIdKey(module, name) + "\")";
      return false;
    }
    if (spec.vt_probe != (spec.status != EngineCallStatus::StatusOnly)) {
      error = label + ": vt_probe must be true exactly when the status is "
                      "Callable or LookupOnly";
      return false;
    }
    if (!seen_ids.emplace(spec.id, index).second) {
      error = label + ": duplicate id 0x" + Hex8(spec.id);
      return false;
    }
    if (index != 0 && !SpecLess(registry.specs[index - 1], spec)) {
      error = label + ": rows must be sorted by (module, names[0])";
      return false;
    }
  }
  return true;
}

bool RenderEngineInterfaces(const EngineInterfaceRegistry &registry,
                            std::string &out, std::string &error) {
  error.clear();
  out.clear();
  if (registry.specs.empty()) {
    error = "refusing to render an empty engine interface registry";
    return false;
  }

  std::size_t callable = 0;
  std::size_t lookup_only = 0;
  std::size_t status_only = 0;
  for (const Spec &spec : registry.specs) {
    switch (spec.status) {
    case EngineCallStatus::Callable:
      ++callable;
      break;
    case EngineCallStatus::LookupOnly:
      ++lookup_only;
      break;
    case EngineCallStatus::StatusOnly:
      ++status_only;
      break;
    }
  }

  Append(
      out,
      "// Auto-generated by fenv-codegen --emit engine-interfaces (C++20, no "
      "Python).\n"
      "// Do not edit. Registry v2: version ladders + feature/status/"
      "callability.\n"
      "//\n"
      "// Every row is a Source 2 `CreateInterface` descriptor. Facts and "
      "their\n"
      "// provenance live in docs/ida_contracts/interfaces_full.md; the "
      "generator's\n"
      "// seed table is tools/fenv-codegen/src/interface_registry.cpp. The "
      "engine\n"
      "// strings below are the only copy a consumer needs: nothing here is "
      "an RVA,\n"
      "// a vtable index or a field offset.\n"
      "//\n"
      "// id          FNV-1a 32(\"<module_stem>_dll::<name>\") == "
      "dota::InterfaceId member\n"
      "// module_hash FNV-1a 32(module)\n"
      "// name_hash   FNV-1a 32(names[0])\n"
      "// names[4]    CreateInterface ladder, primary first, unused rungs "
      "null\n"
      "// vt_probe    run the vtable readability probe before publishing the "
      "pointer\n"
      "//\n"
      "// Status: Callable ");
  Append(out, std::to_string(callable));
  Append(out, ", LookupOnly ");
  Append(out, std::to_string(lookup_only));
  Append(out, ", StatusOnly ");
  Append(out, std::to_string(status_only));
  Append(out, " (see docs/ida_contracts/interfaces_full.md, section 9).\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::engine_interfaces {\n"
              "\n"
              "inline constexpr std::uint32_t kInterfaceRegistryVersion = ");
  Append(out, std::to_string(kEngineInterfaceRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kInterfaceLadderSize = ");
  Append(out, std::to_string(kEngineInterfaceLadderSize));
  Append(out, "u;\ninline constexpr std::size_t kInterfaceDescriptorCount = ");
  Append(out, std::to_string(registry.specs.size()));
  Append(
      out,
      "u;\n"
      "\n"
      "// FNV-1a 32 over UTF-8 bytes: the project hash (dota::Hash32), same\n"
      "// algorithm as tools/schema_manifest.py:fnv1a_32.\n"
      "constexpr std::uint32_t Fnv1a32(const char* text) noexcept {\n"
      "    if (text == nullptr) {\n"
      "        return 0u;\n"
      "    }\n"
      "    std::uint32_t hash = 2166136261u;\n"
      "    for (const char* cursor = text; *cursor != '\\0'; ++cursor) {\n"
      "        hash ^= static_cast<std::uint32_t>(\n"
      "            static_cast<std::uint8_t>(*cursor));\n"
      "        hash *= 16777619u;\n"
      "    }\n"
      "    return hash;\n"
      "}\n"
      "\n"
      "enum class InterfaceFeature : std::uint8_t {\n"
      "    Schema = 0,\n"
      "    Localization = 1,\n"
      "    Input = 2,\n"
      "    Particles = 3,\n"
      "    Cvars = 4,\n"
      "    Panorama = 5,\n"
      "    Resources = 6,\n"
      "    Navigation = 7,\n"
      "};\n"
      "\n"
      "constexpr const char* InterfaceFeatureName("
      "InterfaceFeature feature) noexcept {\n"
      "    switch (feature) {\n"
      "    case InterfaceFeature::Schema: return \"Schema\";\n"
      "    case InterfaceFeature::Localization: return \"Localization\";\n"
      "    case InterfaceFeature::Input: return \"Input\";\n"
      "    case InterfaceFeature::Particles: return \"Particles\";\n"
      "    case InterfaceFeature::Cvars: return \"Cvars\";\n"
      "    case InterfaceFeature::Panorama: return \"Panorama\";\n"
      "    case InterfaceFeature::Resources: return \"Resources\";\n"
      "    case InterfaceFeature::Navigation: return \"Navigation\";\n"
      "    }\n"
      "    return \"Unknown\";\n"
      "}\n"
      "\n"
      "// Callable: slot index, x64 argument order and return type read from\n"
      "// pseudocode, plus a call site in the same module.\n"
      "// LookupOnly: the lookup slots are callable, the value read/write\n"
      "// path is not an interface slot on this build.\n"
      "// StatusOnly: the object is reachable but no slot may be called by\n"
      "// guess.\n"
      "enum class InterfaceCallStatus : std::uint8_t {\n"
      "    StatusOnly = 0,\n"
      "    LookupOnly = 1,\n"
      "    Callable = 2,\n"
      "};\n"
      "\n"
      "constexpr const char* InterfaceCallStatusName(\n"
      "    InterfaceCallStatus status) noexcept {\n"
      "    switch (status) {\n"
      "    case InterfaceCallStatus::StatusOnly: return \"StatusOnly\";\n"
      "    case InterfaceCallStatus::LookupOnly: return \"LookupOnly\";\n"
      "    case InterfaceCallStatus::Callable: return \"Callable\";\n"
      "    }\n"
      "    return \"StatusOnly\";\n"
      "}\n"
      "\n"
      "struct InterfaceSpec {\n"
      "    std::uint32_t id;\n"
      "    const char* module;\n"
      "    const char* names[kInterfaceLadderSize];\n"
      "    std::uint32_t module_hash;\n"
      "    std::uint32_t name_hash;\n"
      "    InterfaceFeature feature;\n"
      "    InterfaceCallStatus status;\n"
      "    bool vt_probe;\n"
      "};\n"
      "\n"
      "inline constexpr InterfaceSpec kInterfaceSpecs[] = {\n");
  for (const Spec &spec : registry.specs) {
    AppendRow(out, spec);
  }
  Append(out,
         "};\n"
         "\n"
         "inline constexpr std::size_t kInterfaceSpecCount =\n"
         "    sizeof(kInterfaceSpecs) / sizeof(kInterfaceSpecs[0]);\n"
         "static_assert(kInterfaceSpecCount == kInterfaceDescriptorCount,\n"
         "              \"engine_interfaces: descriptor count drifted from the "
         "committed pin\");\n"
         "static_assert(kInterfaceSpecCount > 0u,\n"
         "              \"engine_interfaces: empty descriptor table\");\n"
         "\n");

  for (std::size_t index = 0; index < registry.specs.size(); ++index) {
    const Spec &spec = registry.specs[index];
    const std::string index_text = std::to_string(index);
    const std::string label =
        spec.module == nullptr
            ? std::string("?")
            : std::string(spec.module) + "/" +
                  (spec.names[0] == nullptr ? std::string("?")
                                            : std::string(spec.names[0]));
    Append(out, "// ");
    Append(out, label);
    Append(out, "\nstatic_assert(kInterfaceSpecs[");
    Append(out, index_text);
    Append(out, "].name_hash == Fnv1a32(kInterfaceSpecs[");
    Append(out, index_text);
    Append(out, "].names[0]),\n              \"engine_interfaces ");
    Append(out, label);
    Append(out,
           ": name_hash != FNV(names[0])\");\nstatic_assert(kInterfaceSpecs[");
    Append(out, index_text);
    Append(out, "].module_hash == Fnv1a32(kInterfaceSpecs[");
    Append(out, index_text);
    Append(out, "].module),\n              \"engine_interfaces ");
    Append(out, label);
    Append(out, ": module_hash != FNV(module)\");\nstatic_assert(");
    for (std::size_t rung = 1; rung < kEngineInterfaceLadderSize; ++rung) {
      Append(out, "kInterfaceSpecs[");
      Append(out, index_text);
      Append(out, "].names[");
      Append(out, std::to_string(rung));
      Append(out, "] == nullptr");
      Append(out, rung + 1 < kEngineInterfaceLadderSize ? " &&\n              "
                                                        : ",\n              ");
    }
    Append(out, "\"engine_interfaces ");
    Append(out, label);
    Append(out, ": ladder must stay primary-only\");\n");
  }

  Append(
      out,
      "\n"
      "constexpr bool InterfaceIdsAreUnique() noexcept {\n"
      "    for (std::size_t i = 0; i < kInterfaceSpecCount; ++i) {\n"
      "        for (std::size_t j = i + 1; j < kInterfaceSpecCount; ++j) {\n"
      "            if (kInterfaceSpecs[i].id == kInterfaceSpecs[j].id) {\n"
      "                return false;\n"
      "            }\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(InterfaceIdsAreUnique(),\n"
      "              \"engine_interfaces: duplicated id\");\n"
      "\n"
      "constexpr bool InterfaceHashesMatchStrings() noexcept {\n"
      "    for (const InterfaceSpec& spec : kInterfaceSpecs) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.names[0])) {\n"
      "            return false;\n"
      "        }\n"
      "        if (spec.module_hash != Fnv1a32(spec.module)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(InterfaceHashesMatchStrings(),\n"
      "              \"engine_interfaces: hash/string mismatch\");\n"
      "\n"
      "constexpr std::size_t InterfaceLadderCount(\n"
      "    const InterfaceSpec& spec) noexcept {\n"
      "    std::size_t count = 0;\n"
      "    for (std::size_t rung = 0; rung < kInterfaceLadderSize; ++rung) {\n"
      "        if (spec.names[rung] != nullptr) {\n"
      "            ++count;\n"
      "        }\n"
      "    }\n"
      "    return count;\n"
      "}\n"
      "\n"
      "constexpr const InterfaceSpec* FindInterfaceSpec("
      "std::uint32_t id) noexcept {\n"
      "    for (const InterfaceSpec& spec : kInterfaceSpecs) {\n"
      "        if (spec.id == id) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const InterfaceSpec* FindInterfaceByNameHash(\n"
      "    std::uint32_t name_hash) noexcept {\n"
      "    for (const InterfaceSpec& spec : kInterfaceSpecs) {\n"
      "        if (spec.name_hash == name_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "}  // namespace dota::engine_interfaces\n");
  return true;
}

bool WriteEngineInterfacesArtifact(const EngineInterfaceRegistry &registry,
                                   const fs::path &out_dir,
                                   std::size_t &bytes_written,
                                   std::string &error) {
  std::string text;
  if (!RenderEngineInterfaces(registry, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kEngineInterfacesArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

EngineInterfaceParity
CheckCommittedEngineInterfaceParity(const EngineInterfaceRegistry &registry,
                                    const fs::path &committed_dir) {
  EngineInterfaceParity parity;
  const fs::path interfaces_path =
      committed_dir / kEngineInterfacesArtifactName;
  const fs::path ids_path = committed_dir / "domain_ids.gen.hpp";
  if (!PathIsFile(interfaces_path) || !PathIsFile(ids_path)) {
    parity.reason = "committed engine_interfaces/domain_ids header missing";
    return parity;
  }
  std::string interfaces_text;
  std::string ids_text;
  std::string error;
  if (!ReadTextFileUtf8(interfaces_path, interfaces_text, error)) {
    parity.reason = "cannot read " + PathForLog(interfaces_path) + ": " + error;
    return parity;
  }
  if (!ReadTextFileUtf8(ids_path, ids_text, error)) {
    parity.reason = "cannot read " + PathForLog(ids_path) + ": " + error;
    return parity;
  }

  std::map<std::string, CommittedDescriptor> committed;
  ParseCommittedInterfaces(interfaces_text, committed);
  std::map<std::string, std::uint32_t> enum_ids;
  ParseCommittedInterfaceIds(ids_text, enum_ids);
  if (committed.empty() || enum_ids.empty()) {
    parity.reason =
        "committed headers carry no InterfaceDescriptor/InterfaceId "
        "rows";
    return parity;
  }
  parity.available = true;
  parity.committed_enum_rows = enum_ids.size();

  for (const EngineInterfaceDescriptor &spec : registry.specs) {
    const std::string_view module = spec.module == nullptr
                                        ? std::string_view{}
                                        : std::string_view{spec.module};
    const std::string_view name = spec.names[0] == nullptr
                                      ? std::string_view{}
                                      : std::string_view{spec.names[0]};
    const std::string member = InterfaceIdMember(module, name);
    const auto descriptor_it = committed.find(member);
    const auto id_it = enum_ids.find(member);
    ++parity.compared;
    if (descriptor_it == committed.end() || id_it == enum_ids.end()) {
      ++parity.missing;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back(member + ": absent from the committed "
                                             "v1 header");
      }
      continue;
    }
    bool row_ok = true;
    if (id_it->second != spec.id) {
      ++parity.id_mismatched;
      row_ok = false;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back(member + ": id 0x" + Hex8(spec.id) +
                                    " != committed 0x" + Hex8(id_it->second));
      }
    }
    const CommittedDescriptor &row = descriptor_it->second;
    if (row.module_hash != spec.module_hash) {
      ++parity.hash_mismatched;
      row_ok = false;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back(member + ": module_hash 0x" +
                                    Hex8(spec.module_hash) +
                                    " != committed 0x" + Hex8(row.module_hash));
      }
    }
    if (row.name_hash != spec.name_hash) {
      ++parity.hash_mismatched;
      row_ok = false;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back(member + ": name_hash 0x" +
                                    Hex8(spec.name_hash) + " != committed 0x" +
                                    Hex8(row.name_hash));
      }
    }
    if (row_ok) {
      ++parity.matched;
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
