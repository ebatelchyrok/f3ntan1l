#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_PROTOBUF_FIELDS_HPP
#define FENTANYL_CODEGEN_EMIT_PROTOBUF_FIELDS_HPP

// Protobuf field emitter (`--emit protobuf-fields`).
//
// Input: dump `sdk/client/_protobuf` + `sdk/server/_protobuf` `*.hpp` files
// (first file wins per basename, sorted scan), parsed for
// `namespace <Msg>_fields { constexpr int <field> = <N>; }` rows.
// Fallback: committed headers are NOT re-read here -- the caller falls back
// to the committed `sdk/include/dota/generated/protobuf_fields.gen.hpp`
// byte content (warn+skip, never clobber) when the dump carries no
// `_protobuf` input. Missing dump input is warn+skip: the existing artifact
// is left untouched.
//
// Emission rules (mirror write_protobuf_fields_header() 1:1):
//   * one `namespace dota::proto {` root, one nested namespace per message;
//   * duplicate message namespaces: first wins (sorted basename order);
//   * duplicate constant names within a message: `_`-suffixed until unique;
//   * `constexpr int` values preserved verbatim (signed 32-bit).
//
// No RVA/offset emission: only FNV-1a-adjacent field-number identity from
// the engine's own protobuf descriptors. Artifacts land under the caller's
// --out-dir only. Deterministic: sorted keys, LF, one trailing newline.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kProtobufFieldsArtifactName[] =
    "protobuf_fields.gen.hpp";

// One parsed `constexpr int <name> = <value>;` row.
struct ProtobufFieldConst {
  std::string name; // sanitized, `_`-suffixed until unique within the message
  std::int32_t value = 0;
};

// One parsed `namespace <Msg>_fields { ... }` block.
struct ProtobufMessage {
  std::string ns; // e.g. "CBaseUserCmdPB_fields"
  std::vector<ProtobufFieldConst> consts; // dump order, sanitized unique
};

struct ProtobufFieldTables {
  std::vector<ProtobufMessage> messages; // sorted by namespace
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
  std::string source; // dump_sdk_protobuf | none
};

// Scans `dump_dir/sdk/{client,server}/_protobuf/*.hpp` (sorted, first file
// wins per basename) and builds the tables. Returns false (with `error`)
// only on I/O failure; an absent/empty `_protobuf` tree is not an error
// (the caller reports SKIP instead of writing an empty registry).
ProtobufFieldTables BuildProtobufFieldTables(const fs::path &dump_dir,
                                             const fs::path &repo_root);

// Parses one dump `_protobuf/*.hpp` file for `<Msg>_fields` namespaces.
// Returns false (with `error`) only on I/O failure.
bool ParseProtobufFieldsFile(const fs::path &path,
                             std::vector<ProtobufMessage> &out,
                             std::map<std::string, std::int64_t> &skips,
                             std::string &error);

// Sanitizes an identifier like the reference generator (non-alnum -> `_`,
// leading digit gets `_` prefix, C++ keyword/macro clash gets `_` suffix).
std::string SanitizeProtobufIdent(std::string_view raw);

bool RenderProtobufFields(const ProtobufFieldTables &tables, std::string &out,
                          std::string &error);

bool WriteProtobufFieldsArtifact(const ProtobufFieldTables &tables,
                                 const fs::path &out_dir,
                                 std::size_t &bytes_written,
                                 std::string &error);

// True when the tables carry at least one message (evidence gate shared by
// the emit command and the self-test).
bool ProtobufFieldTablesHaveEvidence(const ProtobufFieldTables &tables);

// ---------------------------------------------------------------------------
// Parity against the committed header
// ---------------------------------------------------------------------------

struct ProtobufParity {
  bool available = false;
  std::string reason;
  std::size_t committed = 0; // messages in the committed header
  std::size_t emitted = 0;   // messages in the dump-derived tables
  std::size_t compared = 0;  // messages present on both sides
  std::size_t matched = 0;   // value-identical messages
  std::size_t mismatched = 0; // same message, different consts
  std::size_t missing = 0;   // committed-only messages
  std::size_t extra = 0;     // emitted-only messages
  std::vector<std::string> mismatches; // human-readable, capped at 12
};

// Reads the committed `protobuf_fields.gen.hpp` read-only and compares every
// message present in both tables. `committed_path` is the full header path.
ProtobufParity
CheckCommittedProtobufParity(const ProtobufFieldTables &tables,
                             const fs::path &committed_path);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_PROTOBUF_FIELDS_HPP
