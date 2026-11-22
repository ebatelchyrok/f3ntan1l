#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_SCHEMA_ENUMS_HPP
#define FENTANYL_CODEGEN_EMIT_SCHEMA_ENUMS_HPP

// Schema enum emitters (`--emit schema-enums*`).
//
// IR source of truth: DumpIR enums (`fenv::DumpIR` enums adapted by
// ir_load.cpp into `DumpIR::enums`) plus the dezlock `_all-modules.json`
// path, with committed `third_party/internal-sdk/**/_enums.hpp` as the
// offline fallback. No RVA/offset emission: only FNV-1a identity plus the
// enum member values and the normalized emission width. No hardcoded game
// constants: the deny lists below are a 1:1 port of the reference generator
// (tools/gen_domain_sdk.py SCHEMA_ENUM_DENY_EXACT / PREFIXES).
//
// Emission rules (mirror write_schema_enums() 1:1):
//   * parse every `third_party/internal-sdk/**/_enums.hpp` into
//     module -> [(sanitized name, underlying, [(member, value)])];
//   * drop empty enums, exact-denied names and prefix-denied names;
//   * shared:: dedupe when client and server carry member-identical enums;
//   * `_Client`/`_Server` suffix on conflicting client/server names;
//   * width normalization: int32_t when any value is negative and fits,
//     else uint32_t when everything fits, else the dump's original width;
//   * umbrella `schema_enums.gen.hpp` includes every per-module artifact;
//   * suggested-aliases sidecar is out of scope (manual curation only).
//
// Artifacts are written under the caller's output directory only; nothing
// here may touch sdk/include (see --out-dir in main.cpp). Deterministic:
// sorted keys, LF endings, one trailing newline.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kSchemaEnumsUmbrellaName[] = "schema_enums.gen.hpp";
inline constexpr char kSchemaEnumsArtifactPrefix[] = "schema_enums_";
inline constexpr char kSchemaEnumsArtifactSuffix[] = ".gen.hpp";

// Exact sanitized enum names that must never be emitted, with rationale.
// 1:1 port of SCHEMA_ENUM_DENY_EXACT in tools/gen_domain_sdk.py.
struct SchemaEnumDenyExact {
  std::string_view name;
  std::string_view reason;
};

inline constexpr SchemaEnumDenyExact kSchemaEnumDenyExact[] = {
    {"PulseTestEnumColor_t", "pulse test fixture, no gameplay meaning"},
    {"PulseTestEnumFlags_t", "pulse test fixture, no gameplay meaning"},
    {"PulseTestEnumFlagsAlt_t", "pulse test fixture, no gameplay meaning"},
    {"PulseTestEnumShape_t", "pulse test fixture, no gameplay meaning"},
    {"TestInputOutputCombinationsEnum_t", "particles test fixture"},
    {"DOTA_2013PassportSelectionIndices",
     "historical event junk, single use"},
};

// Sanitized-name prefixes that are never emitted, with rationale.
// 1:1 port of SCHEMA_ENUM_DENY_PREFIXES in tools/gen_domain_sdk.py.
struct SchemaEnumDenyPrefix {
  std::string_view prefix;
  std::string_view reason;
};

inline constexpr SchemaEnumDenyPrefix kSchemaEnumDenyPrefixes[] = {
    {"CMsg", "protobuf GC message ids/values (field tables live in "
             "protobuf_fields.gen.hpp)"},
    {"DOTAVisualNovel", "visual-novel presentation glue, no gameplay binding"},
};

// One parsed enum: sanitized emission name, dump underlying width spelling,
// and (member, value) rows in dump order (deduped by first occurrence,
// C++ implicit-increment semantics like the reference parser).
struct SchemaEnumMember {
  std::string name;
  std::int64_t value = 0;
};

struct SchemaEnumDecl {
  std::string name;      // sanitized emission name (module-local)
  std::string underlying; // dump spelling (e.g. "int32_t")
  std::vector<SchemaEnumMember> members;
};

struct SchemaEnumModule {
  std::string module; // sanitized module stem ("client", "server", ...)
  std::vector<SchemaEnumDecl> enums; // sorted by name
};

struct SchemaEnumTables {
  std::vector<SchemaEnumModule> modules; // sorted by module name
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
  std::string source; // dump_json | committed_headers | none
};

// Builds the tables from IR enums (fenv DumpIR adapted, or dezlock dump).
// Deterministic: input order never influences the result beyond duplicate
// collapsing. `repo_root` is used only to report the source label; no
// filesystem access happens here.
SchemaEnumTables BuildSchemaEnumTables(const DumpIR &ir,
                                       const fs::path &repo_root);

// Parses one `third_party/internal-sdk/**/_enums.hpp` file.
// Returns false (with `error`) only on I/O failure; unparseable lines are
// counted as skips and never fail the build.
bool ParseSchemaEnumsFile(const fs::path &path,
                          std::vector<SchemaEnumDecl> &out,
                          std::map<std::string, std::int64_t> &skips,
                          std::string &error);

// Loads the committed fallback: every `**/_enums.hpp` under
// `third_party/internal-sdk`. `out_source` receives "committed_headers".
// Returns false (with `error`) on I/O failure; an empty tree is not an
// error (the caller reports SKIP instead of writing an empty registry).
bool LoadCommittedSchemaEnums(const fs::path &repo_root,
                              SchemaEnumTables &out, std::string &error);

// Sanitizes a raw enum name: `::` -> `_`, non-alnum -> `_`, leading digit
// gets `_` prefix, C++ keyword/macro clash gets `_` suffix.
std::string SanitizeSchemaEnumName(std::string_view raw);

// Normalized emission width for one enum. `members` are (name, value);
// `original` is the dump's underlying width spelling.
std::string SchemaEnumWidth(const std::vector<SchemaEnumMember> &members,
                            std::string_view original);

// Renders the umbrella `schema_enums.gen.hpp`.
bool RenderSchemaEnumsUmbrella(const SchemaEnumTables &tables, std::string &out,
                               std::string &error);

// Renders one per-module `schema_enums_<mod>.gen.hpp`.
bool RenderSchemaEnumsModule(const SchemaEnumModule &module, std::string &out,
                             std::string &error);

// Writes the umbrella plus one artifact per module into `out_dir`.
// Returns false (with `error`) on I/O failure. `umbrella_bytes` receives
// the umbrella size; per-module sizes are counted in tables.counts.
bool WriteSchemaEnumsArtifacts(const SchemaEnumTables &tables,
                               const fs::path &out_dir,
                               std::size_t &umbrella_bytes, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed headers
// ---------------------------------------------------------------------------

struct SchemaEnumParityEnum {
  std::string fqn; // dota::schema_enum::<mod>::<name>
  std::string width;
  std::size_t members = 0;
};

struct SchemaEnumParity {
  bool available = false;
  std::string reason;
  std::size_t committed = 0; // enums in committed per-module headers
  std::size_t emitted = 0;   // enums in the dump-derived tables
  std::size_t compared = 0;   // names present on both sides
  std::size_t matched = 0;    // member-identical rows
  std::size_t mismatched = 0; // same name, different members/width
  std::size_t missing = 0;    // committed-only names
  std::size_t extra = 0;      // emitted-only names
  std::vector<std::string> mismatches; // human-readable, capped at 12

  std::size_t MismatchedCountForTest() const noexcept { return mismatched; }
};

// Reads the committed `sdk/include/dota/generated/schema_enums*.gen.hpp`
// headers read-only and compares every enum present in both tables.
// `committed_dir` is the `sdk/include/dota/generated` directory.
SchemaEnumParity
CheckCommittedSchemaEnumParity(const SchemaEnumTables &tables,
                               const fs::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_SCHEMA_ENUMS_HPP
