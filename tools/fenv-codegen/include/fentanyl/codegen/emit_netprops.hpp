#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_NETPROPS_HPP
#define FENTANYL_CODEGEN_EMIT_NETPROPS_HPP

// `--emit netprops` -> netprops.gen.hpp.
//
// Input: the project dumper's flattened-serializer netprop rows
// (`fenv::NetpropIR`, DumpIR `netprops`, collected from
// `CreateInterface("FlattenedSerializersVersion001")` in networksystem.dll;
// see docs/ida_contracts/netprops_full.md). The registry is a value table:
//
//   * identity is hashed, not an address: `class_hash = FNV-1a 32(table)` and
//     `field_path_hash = FNV-1a 32(path)` with the canonical
//     `path = "<table>.<field>"`;
//   * rows are sorted by `(class_hash, field_path_hash)` and the generated
//     header exposes `FindNetprop` / `FindNetpropByClass`;
//   * storage offsets, offset deltas and every RVA are excluded — this file
//     describes the serializer graph, not a memory layout;
//   * engine-side indices (priority, change tag, user-group index, polymorphic
//     count) are kept in `detail::kNetpropEngineIndices` as private data,
//     aligned by row, and are never used by lookup.
//
// The emitter refuses to invent rows: an empty input yields an empty table and
// the caller reports SKIP instead of writing a plausible-but-empty artifact.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

inline constexpr char kNetpropsArtifactName[] = "netprops.gen.hpp";

// `netprops.gen.hpp` contract version.
inline constexpr std::uint32_t kNetpropRegistryVersion = 1;

// One emitted row. Fields mirror the generated `dota::netprops::NetpropSpec`
// plus the engine indices the generator publishes only as private data.
struct NetpropRow {
  std::string module;
  std::string class_name; // serializer / table name
  std::string field_name;
  std::string field_path; // canonical "<class_name>.<field_name>"
  std::string type;
  std::string encoder;
  std::string user_group;
  std::string change_callback;
  std::uint32_t class_hash = 0;      // FNV-1a 32(class_name)
  std::uint32_t field_path_hash = 0; // FNV-1a 32(field_path)
  std::uint32_t flags = 0;           // field +0xD0 bits
  std::uint32_t bit_count = 0;       // encoder wire width, 0 if unknown
  std::uint32_t encode_flags = 0;    // QFE_* bits
  std::uint32_t priority = 0;        // 7-bit field priority (private data)
  std::int32_t serializer_version = 0;
  std::uint32_t change_tag = 0; // first change callback tag (private data)
  std::uint8_t group_index = 0; // user-group index (private data)
  std::int32_t polymorphic_count = 0; // variant count (private data)
};

struct NetpropTables {
  // Sorted by (class_hash, field_path_hash) then a deterministic total order.
  std::vector<NetpropRow> rows;
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
};

struct NetpropClassRange {
  const NetpropRow *first = nullptr;
  std::size_t count = 0;
};

// Derives hashes, canonicalizes `path`, drops exact duplicate rows (counting
// them) and sorts. Rows with an empty table/field name or a path that does not
// equal `<table>.<field>` are skipped and counted; nothing is repaired
// silently.
NetpropTables BuildNetpropTables(const DumpIR &ir);

// Every invariant the generated header asserts: non-empty rows, hashes
// recomputed from the strings, canonical path, 7-bit priority, non-negative
// polymorphic count, strict sort order, no duplicate row, and no FNV collision
// that would make a lookup ambiguous.
bool ValidateNetpropTables(const NetpropTables &tables, std::string &error);

bool RenderNetprops(const NetpropTables &tables, std::string &out,
                    std::string &error);

bool WriteNetpropsArtifact(const NetpropTables &tables,
                           const std::filesystem::path &out_dir,
                           std::size_t &bytes_written, std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const NetpropRow *FindNetprop(const NetpropTables &tables,
                              std::uint32_t class_hash,
                              std::uint32_t field_path_hash) noexcept;
NetpropClassRange FindNetpropByClass(const NetpropTables &tables,
                                     std::uint32_t class_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_NETPROPS_HPP
