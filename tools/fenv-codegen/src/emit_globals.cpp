// `--emit globals` -> globals.gen.hpp.
//
// The engine global registry is identity only: symbol/class name, owning
// module, discovered kind and the declaring class size when the schema class
// census states one. RVAs, vtable RVAs, function counts and field offsets are
// deliberately absent — they are build- or process-specific addresses, not
// identity. Every hash is FNV-1a 32 over the engine spelling.

#include "fentanyl/codegen/emit_globals.hpp"

#include <algorithm>
#include <cstdio>
#include <string_view>
#include <tuple>
#include <utility>

#include "fentanyl/codegen/emit_domain.hpp" // EscapeCppString
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

std::string Hex8(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::uint64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%llu",
                                    static_cast<unsigned long long>(value));
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendCppString(std::string &out, const std::string &value) {
  out.push_back('"');
  out += EscapeCppString(value);
  out.push_back('"');
}

const char *KindLiteral(GlobalKind kind) noexcept {
  switch (kind) {
  case GlobalKind::Static:
    return "GlobalKind::Static";
  case GlobalKind::Pointer:
    return "GlobalKind::Pointer";
  case GlobalKind::Pattern:
    break;
  }
  return "GlobalKind::Pattern";
}

void Bump(std::map<std::string, std::uint64_t> &counts, const char *key) {
  ++counts[key];
}

} // namespace

GlobalsTables BuildGlobalsTables(const DumpIR &ir) {
  GlobalsTables tables;
  const auto source_it = ir.meta.sources.find("globals");
  tables.source =
      source_it == ir.meta.sources.end() ? "none" : source_it->second;

  // Class sizes come from the schema class census; no layout is synthesized.
  std::map<std::string, std::uint32_t> class_sizes;
  for (const ClassIR &class_ir : ir.classes) {
    if (class_ir.name.empty() || class_ir.size <= 0) {
      continue;
    }
    class_sizes.emplace(class_ir.name,
                        static_cast<std::uint32_t>(class_ir.size));
  }

  for (const GlobalIR &global : ir.globals) {
    if (global.name.empty()) {
      Bump(tables.skips, "global_name_empty");
      continue;
    }
    if (global.module.empty()) {
      // Module is part of the identity: an unowned symbol cannot be pinned.
      Bump(tables.skips, "global_module_unstated");
      continue;
    }
    GlobalRow row;
    row.name = global.name;
    row.name_hash = Fnv1a32(std::string_view(global.name));
    row.module = global.module;
    row.kind = global.kind;
    const auto size_it = class_sizes.find(global.name);
    if (size_it != class_sizes.end()) {
      row.size = size_it->second;
      row.size_known = row.size != 0;
    }
    if (!row.size_known) {
      Bump(tables.skips, "global_size_unstated");
    }
    tables.rows.push_back(std::move(row));
  }

  std::sort(tables.rows.begin(), tables.rows.end(),
            [](const GlobalRow &lhs, const GlobalRow &rhs) {
              return std::tie(lhs.name_hash, lhs.name, lhs.module, lhs.kind) <
                     std::tie(rhs.name_hash, rhs.name, rhs.module, rhs.kind);
            });
  {
    std::vector<GlobalRow> deduped;
    deduped.reserve(tables.rows.size());
    for (const GlobalRow &row : tables.rows) {
      if (!deduped.empty() && deduped.back().name == row.name &&
          deduped.back().module == row.module) {
        if (deduped.back().kind == row.kind) {
          Bump(tables.skips, "global_duplicate_rows");
        } else {
          // One symbol cannot be two kinds; keep the lowest enum order and
          // report the conflict instead of merging it away.
          Bump(tables.skips, "global_kind_conflict");
        }
        continue;
      }
      deduped.push_back(row);
    }
    tables.rows = std::move(deduped);
  }

  tables.counts["global_rows"] = tables.rows.size();
  std::uint64_t static_rows = 0;
  std::uint64_t pointer_rows = 0;
  std::uint64_t pattern_rows = 0;
  std::uint64_t size_known = 0;
  for (const GlobalRow &row : tables.rows) {
    switch (row.kind) {
    case GlobalKind::Static:
      ++static_rows;
      break;
    case GlobalKind::Pointer:
      ++pointer_rows;
      break;
    case GlobalKind::Pattern:
      ++pattern_rows;
      break;
    }
    size_known += row.size_known ? 1u : 0u;
  }
  tables.counts["global_static"] = static_rows;
  tables.counts["global_pointer"] = pointer_rows;
  tables.counts["global_pattern"] = pattern_rows;
  tables.counts["global_size_known"] = size_known;
  return tables;
}

bool GlobalsTablesHaveEvidence(const GlobalsTables &tables) {
  return !tables.rows.empty();
}

bool ValidateGlobalsTables(const GlobalsTables &tables, std::string &error) {
  error.clear();
  if (!GlobalsTablesHaveEvidence(tables)) {
    error = "global registry has no collected rows";
    return false;
  }
  for (std::size_t i = 0; i < tables.rows.size(); ++i) {
    const GlobalRow &row = tables.rows[i];
    const std::string label = "global row " + std::to_string(i);
    if (row.name.empty()) {
      error = label + " has an empty name";
      return false;
    }
    if (row.module.empty()) {
      error = label + " has an empty module";
      return false;
    }
    if (row.name_hash != Fnv1a32(std::string_view(row.name))) {
      error = label + " name_hash is not FNV-1a 32(name)";
      return false;
    }
    if (row.size_known != (row.size != 0)) {
      error = label + " size_known disagrees with size";
      return false;
    }
    switch (row.kind) {
    case GlobalKind::Static:
    case GlobalKind::Pointer:
    case GlobalKind::Pattern:
      break;
    default:
      error = label + " kind is outside the emitted enum";
      return false;
    }
    if (i != 0) {
      const GlobalRow &prev = tables.rows[i - 1];
      const bool ordered =
          std::tie(prev.name_hash, prev.name, prev.module, prev.kind) <
          std::tie(row.name_hash, row.name, row.module, row.kind);
      if (!ordered) {
        error = "global rows must be sorted by (name_hash, name, module, kind)";
        return false;
      }
      if (row.name == prev.name && row.module == prev.module) {
        error = "global row " + std::to_string(i) +
                " duplicates an earlier (name, module) identity";
        return false;
      }
    }
  }
  return true;
}

bool RenderGlobals(const GlobalsTables &tables, std::string &out,
                   std::string &error) {
  error.clear();
  out.clear();
  if (!GlobalsTablesHaveEvidence(tables)) {
    error = "refusing to render an empty global registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit globals (C++20, no "
         "Python).\n"
         "// Do not edit. Registry v1: engine global identity (NOT schema "
         "layout).\n"
         "//\n"
         "// Source: DumpIR `globals` rows (dezlock `_all-modules.json`\n"
         "// globals/pattern_globals or the committed `_globals.hpp` "
         "fallback).\n"
         "// Identity only: symbol/class name, owning module, discovered kind "
         "and\n"
         "// the declaring class size when the schema class census states "
         "one.\n"
         "// RVAs, vtable RVAs, function counts and field offsets are "
         "deliberately\n"
         "// absent — they are addresses, not identity.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("global_rows")));
  Append(out, " | static: ");
  Append(out, Decimal(count_of("global_static")));
  Append(out, " | pointer: ");
  Append(out, Decimal(count_of("global_pointer")));
  Append(out, " | pattern: ");
  Append(out, Decimal(count_of("global_pattern")));
  Append(out, " | size known: ");
  Append(out, Decimal(count_of("global_size_known")));
  Append(out, "\n// Source: ");
  Append(out, tables.source);
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::globals {\n"
              "\n"
              "inline constexpr std::uint32_t kGlobalsRegistryVersion = ");
  Append(out, Decimal(kGlobalsRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kGlobalCount = ");
  Append(out, Decimal(count_of("global_rows")));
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
      "constexpr bool GlobalStrEq(const char* lhs, const char* rhs) noexcept "
      "{\n"
      "    if (lhs == nullptr || rhs == nullptr) {\n"
      "        return lhs == rhs;\n"
      "    }\n"
      "    std::size_t at = 0;\n"
      "    while (lhs[at] != '\\0' && rhs[at] != '\\0') {\n"
      "        if (lhs[at] != rhs[at]) {\n"
      "            return false;\n"
      "        }\n"
      "        ++at;\n"
      "    }\n"
      "    return lhs[at] == rhs[at];\n"
      "}\n"
      "\n"
      "// How the dumper discovered the global. Static and pointer rows are "
      "schema\n"
      "// singletons; pattern rows come from a source2-dump pattern resolver.\n"
      "enum class GlobalKind : std::uint8_t {\n"
      "    Static = 0,\n"
      "    Pointer = 1,\n"
      "    Pattern = 2,\n"
      "};\n"
      "\n"
      "struct GlobalSpec {\n"
      "    const char* name;\n"
      "    std::uint32_t name_hash;\n"
      "    const char* module;\n"
      "    GlobalKind kind;\n"
      "    std::uint32_t size;  // declaring class size; 0 == unknown\n"
      "    bool size_known;\n"
      "};\n"
      "\n"
      "inline constexpr GlobalSpec kGlobals[] = {\n");
  for (const GlobalRow &row : tables.rows) {
    Append(out, "    {");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.module);
    Append(out, ", ");
    Append(out, KindLiteral(row.kind));
    Append(out, ", ");
    Append(out, Decimal(row.size));
    Append(out, "u, ");
    Append(out, row.size_known ? "true" : "false");
    Append(out, "},\n");
  }
  Append(out,
         "};\n"
         "\n"
         "constexpr const GlobalSpec* FindGlobal(std::uint32_t name_hash) "
         "noexcept {\n"
         "    for (const GlobalSpec& spec : kGlobals) {\n"
         "        if (spec.name_hash == name_hash) {\n"
         "            return &spec;\n"
         "        }\n"
         "    }\n"
         "    return nullptr;\n"
         "}\n"
         "\n"
         "constexpr bool GlobalHashesMatchStrings() noexcept {\n"
         "    for (const GlobalSpec& spec : kGlobals) {\n"
         "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
         "            return false;\n"
         "        }\n"
         "    }\n"
         "    return true;\n"
         "}\n"
         "// NOTE: no static_assert(GlobalHashesMatchStrings()): a 17k-row\n"
         "// whole-table constexpr evaluation exceeds MSVC's constexpr step\n"
         "// limit (C2131). The host-side ValidateGlobalsTables enforces the\n"
         "// same invariant at codegen time and --self-test covers it.\n"
         "\n"
         "constexpr bool GlobalIdentitiesAreUnique() noexcept {\n"
         "    for (std::size_t i = 0; i < kGlobalCount; ++i) {\n"
         "        if (kGlobals[i].name[0] == '\\0' || kGlobals[i].module[0] == "
         "'\\0') {\n"
         "            return false;\n"
         "        }\n"
         "        if (kGlobals[i].size_known != (kGlobals[i].size != 0u)) {\n"
         "            return false;\n"
         "        }\n"
         "        for (std::size_t j = i + 1; j < kGlobalCount; ++j) {\n"
         "            if (GlobalStrEq(kGlobals[i].name, kGlobals[j].name) &&\n"
         "                GlobalStrEq(kGlobals[i].module, kGlobals[j].module)) "
         "{\n"
         "                return false;\n"
         "            }\n"
         "        }\n"
         "    }\n"
         "    return true;\n"
         "}\n"
         "// NOTE: no static_assert(GlobalIdentitiesAreUnique()): O(n^2) over\n"
         "// 17k rows exceeds MSVC's constexpr step limit (C2131). Enforced\n"
         "// at codegen time by ValidateGlobalsTables and --self-test.\n"
         "\n"
         "}  // namespace dota::globals\n");
  return true;
}

bool WriteGlobalsArtifact(const GlobalsTables &tables, const fs::path &out_dir,
                          std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderGlobals(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kGlobalsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const GlobalRow *FindGlobal(const GlobalsTables &tables,
                            std::uint32_t name_hash) noexcept {
  for (const GlobalRow &row : tables.rows) {
    if (row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
