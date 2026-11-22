#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_NETPROPS_HPP
#define FENTANYL_CODEGEN_EMIT_NETPROPS_HPP

// `--emit netprops` -> netprops.gen.hpp (include-only umbrella) plus sharded
// `netprops/<module>/part-NNN.gen.hpp` headers and the shared
// `netprops/netprop_types.gen.hpp`.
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
//     surface exposes `FindNetprop` / `FindNetpropByClass`;
//   * storage offsets, offset deltas and every RVA are excluded — this file
//     describes the serializer graph, not a memory layout;
//   * engine-side indices (priority, change tag, user-group index, polymorphic
//     count) are kept in `detail::` shard tables as private data, aligned by
//     row, and are never used by lookup.
//
// Sharding mirrors the abilities/heroes precedent: one include-only umbrella at
// the artifact root plus per-module headers, with a per-module part split when
// one module would exceed the shard budget (a live networksystem-only dump is
// one module). Every shard is self-contained (it includes the shared types
// header) and carries the row-level compile-time asserts; the umbrella keeps
// only the aggregate counts, the shard views and the lookups.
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
inline constexpr char kNetpropsTypesArtifactName[] =
    "netprops/netprop_types.gen.hpp";
inline constexpr char kNetpropsShardDir[] = "netprops";

// `netprops.gen.hpp` contract version. v2 = sharded layout: the umbrella is
// include-only and the rows live in `netprops/<module>/part-NNN.gen.hpp`.
inline constexpr std::uint32_t kNetpropRegistryVersion = 2;

// Shard sizing. The planner estimates emitted bytes per class and cuts only at
// class boundaries so `FindNetpropByClass` keeps returning one contiguous
// block. A shard that still renders above the hard cap re-plans with a tighter
// budget; an artifact above the cap is an error, never a silent overshoot.
inline constexpr std::size_t kNetpropShardMaxBytes = 16u * 1024u * 1024u;
inline constexpr std::size_t kNetpropShardHardCapBytes = 20u * 1024u * 1024u;
// Include-only umbrella budget (mirrors tools/check_header_structure.py). The
// sdk script's 12k-line split budget is not reused here: this artifact is
// out-dir-only and the byte cap above is the compile-pressure bound.
inline constexpr std::size_t kNetpropUmbrellaMaxLines = 400;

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

// One deterministic shard: a contiguous run of whole serializer classes from
// the sorted registry, assigned to the module directory of its first class.
struct NetpropShard {
  std::string module;   // raw module string of the shard's first row
  std::string stem;     // filesystem-safe module stem (no directories, no '.')
  std::size_t part = 0; // 0-based part index within the module
  std::size_t first_row = 0;
  std::size_t row_count = 0;
  std::size_t emitted_bytes = 0;       // rendered shard size
  std::filesystem::path relative_path; // relative to --out-dir
};

// One rendered artifact file (umbrella, shared types or a shard).
struct NetpropArtifactFile {
  std::filesystem::path relative_path;
  std::string text;
};

// Derives hashes, canonicalizes `path`, drops duplicate rows (same emitted
// fields, counting them) and sorts. Rows with an empty table/field name or a
// path that does not equal `<table>.<field>` are skipped and counted; nothing
// is repaired silently.
NetpropTables BuildNetpropTables(const DumpIR &ir);

// Every invariant the generated header asserts: non-empty rows, hashes
// recomputed from the strings, canonical path, 7-bit priority, non-negative
// polymorphic count, strict sort order, no duplicate row, and no FNV collision
// that would make a lookup ambiguous.
bool ValidateNetpropTables(const NetpropTables &tables, std::string &error);

// Renders the include-only umbrella (`netprops.gen.hpp`) for the shard plan.
// The rows themselves live in the per-module shard headers; use
// RenderNetpropShardFiles (or WriteNetpropsArtifact) for the full set.
bool RenderNetprops(const NetpropTables &tables, std::string &out,
                    std::string &error);

// Plans the deterministic shard split: whole-class contiguous runs, grouped by
// module directory, cut when the estimated emitted bytes would exceed
// `max_shard_bytes` (0 = kNetpropShardMaxBytes). Concatenating the shards
// returns rows [0, rows.size()) in registry order with no gap and no overlap.
std::vector<NetpropShard>
PlanNetpropShards(const NetpropTables &tables,
                  std::size_t max_shard_bytes = kNetpropShardMaxBytes);

// Renders the umbrella (`netprops.gen.hpp`), the shared types header and every
// shard. Files are ordered umbrella, types, then shards in planned (registry)
// order. Any shard above `kNetpropShardHardCapBytes` re-plans with a tighter
// budget; an irreducible overshoot is an error.
bool RenderNetpropShardFiles(
    const NetpropTables &tables, std::vector<NetpropArtifactFile> &files,
    std::vector<NetpropShard> &shards, std::string &error,
    std::size_t max_shard_bytes = kNetpropShardMaxBytes);

// Structural gate over the rendered set (the netprops mirror of
// tools/check_header_structure.py): unique paths, umbrella is include-only and
// includes every shard exactly once, no per-row asserts in the umbrella, shard
// byte budget, row coverage equal to the registry, and every shard carrying its
// own count pin and row asserts.
bool ValidateNetpropsLayout(const NetpropTables &tables,
                            const std::vector<NetpropArtifactFile> &files,
                            const std::vector<NetpropShard> &shards,
                            std::string &error);

// Writes the umbrella, the shared types header and every shard under out_dir
// (parent directories are created). `bytes_written` is the sum of every file.
// `shards_out` / `max_shard_bytes_out` optionally report the plan and the
// largest shard for CLI telemetry.
bool WriteNetpropsArtifact(const NetpropTables &tables,
                           const std::filesystem::path &out_dir,
                           std::size_t &bytes_written, std::string &error,
                           std::vector<NetpropShard> *shards_out = nullptr,
                           std::size_t *max_shard_bytes_out = nullptr);

// Host mirrors of the generated lookups, used by --self-test.
const NetpropRow *FindNetprop(const NetpropTables &tables,
                              std::uint32_t class_hash,
                              std::uint32_t field_path_hash) noexcept;
NetpropClassRange FindNetpropByClass(const NetpropTables &tables,
                                     std::uint32_t class_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_NETPROPS_HPP
