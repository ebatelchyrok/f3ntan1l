#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_SCHEMA_HPP
#define FENTANYL_CODEGEN_EMIT_SCHEMA_HPP

// Schema registry emitters (fields / arrays / blobs / strings).
//
// Input is the same normalized DumpIR the manifest stage uses, so the SDK
// registries are derived from the schema dump instead of the decompiled
// internal-sdk headers. Rules mirror tools/gen_domain_sdk.py (the reference
// generator) so the emitted tables stay drop-in compatible with
// sdk/include/dota/field_traits.hpp:
//
//   * FieldId / FieldArrayId identifiers and FNV-1a 32 hashes of the dump
//     spelling;
//   * the canonical scalar table (Vec3 -> WorldPos for scalar fields,
//     Vec3 for array elements, CHandle -> Handle, void* -> uintptr_t);
//   * fixed inline arrays as FieldArrayTrait (element/count/wire stride);
//   * opaque containers/unknowns larger than a pointer as BlobTrait with a
//     coarse kind, plus the schema::blob hash constants;
//   * inline char[N] buffers and pointer-backed string carriers as
//     StringFieldTrait keyed by hash.
//
// Everything is sorted by an explicit key and rendered from the in-memory
// tables, so two runs over the same dump produce identical bytes. Artifacts
// are written under the caller's output directory only; nothing here may
// touch sdk/include (see --out-dir in main.cpp).

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

enum class SchemaFamily : std::uint8_t {
  Fields = 0,
  Arrays = 1,
  Blobs = 2,
  Strings = 3,
};

const char *ToString(SchemaFamily family) noexcept;
// `schema-fields` / `schema-arrays` / `schema-blobs` / `schema-strings`.
const char *SchemaFamilyFlag(SchemaFamily family) noexcept;
const char *SchemaArtifactName(SchemaFamily family) noexcept;
bool ParseSchemaFamily(std::string_view name, SchemaFamily &out) noexcept;

// One resolved scalar field. `ident` is the FieldId enumerator
// (schema_field_ident: the dump spelling, `_`-suffixed on a keyword clash).
struct SchemaScalarField {
  std::string name;
  std::string ident;
  std::uint32_t hash = 0;
  std::string value_type; // canonical SDK type
  std::string raw_type;   // schema_enum FQN when is_enum, else value_type
  // Declared width of the bound schema enum (forward declaration type).
  std::string raw_width;
  bool is_enum = false;
  // StringKind of the dump spelling, empty when the field is not a carrier.
  std::string string_kind;
  // Dump-declared width; -1 when the dump carried no usable size.
  std::int32_t dump_size = -1;
  // true when the dump width can be asserted (Handle keeps a 4-byte wire
  // width while the SDK value type is 8 bytes).
  bool dump_size_assertable = false;
  // Non-empty when the dump spelling is a curated scalar alias typedef.
  std::string alias_name;
  std::uint32_t alias_hash = 0;
  // The same spelling appeared with more than one resolved shape; the
  // representative was chosen by occurrence count (parity skips these).
  bool ambiguous = false;
};

struct SchemaArrayField {
  std::string name;
  std::string ident;
  std::string element; // SDK element type
  std::uint32_t hash = 0;
  std::int32_t count = 0;
  std::int32_t stride = 0;     // wire element stride
  std::int32_t dump_bytes = 0; // dump-declared total
  bool is_char_array = false;
  bool handle_wire = false;
  bool ambiguous = false;
};

struct SchemaBlobField {
  std::string name;
  std::string ident;
  std::string kind; // UtlVector | String | KeyValues | Opaque
  std::uint32_t hash = 0;
  std::int32_t size = 0;
  bool ambiguous = false;
};

struct SchemaStringField {
  std::string name;
  std::string kind; // CharArray | UtlString | UtlSymbolLarge | ...
  std::uint32_t hash = 0;
  std::int32_t capacity = 0;
  bool in_line = false;
  // The same field name is observed with more than one string/KV carrier
  // spelling in the dump; parity skips it rather than picking a tier.
  bool ambiguous = false;
};

struct SchemaEnumForward {
  std::string module;
  std::string name;
  std::string width;
};

struct SchemaTables {
  std::vector<SchemaScalarField> scalars;       // sorted by dump name
  std::vector<SchemaArrayField> arrays;         // sorted by dump name
  std::vector<SchemaBlobField> blobs;           // sorted by dump name
  std::vector<SchemaStringField> strings;       // sorted by hash
  std::vector<SchemaEnumForward> enum_forwards; // (module, name, width)
  std::int32_t array_probe_bytes = 2048;
  std::map<std::string, std::int64_t> counts; // family -> emitted rows
  std::map<std::string, std::int64_t> skips;  // counter -> occurrences
};

// Resolves the four registries from a normalized DumpIR. Deterministic:
// input order never influences the result beyond duplicate collapsing.
SchemaTables BuildSchemaTables(const DumpIR &ir);

bool RenderSchema(SchemaFamily family, const SchemaTables &tables,
                  std::string &out, std::string &error);

// Renders and writes `<out_dir>/schema_<family>.gen.hpp`. Returns false (with
// `error`) on I/O failure; `bytes_written` receives the artifact size.
bool WriteSchemaArtifact(SchemaFamily family, const SchemaTables &tables,
                         const std::filesystem::path &out_dir,
                         std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed headers
// ---------------------------------------------------------------------------

struct SchemaParityFamily {
  std::size_t committed = 0;
  std::size_t emitted = 0;
  std::size_t compared = 0;
  std::size_t matched = 0;
  std::size_t ambiguous = 0;
  // Rows that exist on one side only. `missing` = committed row with no
  // emitted counterpart, `extra` = emitted row absent from the committed
  // registry. They are only meaningful when the dump covers every module.
  std::size_t missing = 0;
  std::size_t extra = 0;
  // First few names on each side (capped like mismatches) so a drift
  // is diagnosable without re-running a diff: which rows are new,
  // which committed rows the dump no longer yields.
  std::vector<std::string> missing_names;
  std::vector<std::string> extra_names;
  // Value mismatches on rows present on both sides (not capped like
  // `mismatches`), so a test can assert "exact match" without reading text.
  std::size_t mismatched = 0;
  std::vector<std::string> mismatches; // human-readable, capped
};

struct SchemaParity {
  bool available = false;
  std::string reason;
  SchemaParityFamily fields;
  SchemaParityFamily arrays;
  SchemaParityFamily blobs;
  SchemaParityFamily strings;

  std::size_t Compared() const noexcept;
  std::size_t Matched() const noexcept;
  std::size_t Mismatched() const noexcept;
  std::size_t Missing() const noexcept;
  std::size_t Extra() const noexcept;
};

// Reads sdk/include/dota/generated/schema_{fields,arrays,blobs,strings}.gen.hpp
// read-only and compares every unambiguous entry that exists in both tables.
// `committed_dir` is the `sdk/include/dota/generated` directory.
SchemaParity
CheckCommittedSchemaParity(const SchemaTables &tables,
                           const std::filesystem::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_SCHEMA_HPP
