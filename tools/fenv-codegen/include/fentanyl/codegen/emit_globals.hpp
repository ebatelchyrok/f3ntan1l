#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_GLOBALS_HPP
#define FENTANYL_CODEGEN_EMIT_GLOBALS_HPP

// `--emit globals` -> globals.gen.hpp.
//
// Input: DumpIR `globals` rows — the engine's schema singletons discovered by
// the dumper (`_all-modules.json` `globals` / `pattern_globals`, or the
// committed `_globals.hpp` fallback; see docs/dota_internals/README.md).
//
// The registry is identity only. A row keeps the symbol/class name, the owning
// module, the discovered kind (static singleton, pointer singleton, pattern
// resolver) and the declaring class size when the schema class census states
// one. RVA, vtable RVA, function count and every field offset are excluded:
// those are build- and process-specific addresses, not identity. The generated
// header exposes `FindGlobal` over the FNV-1a 32 name hash and a compile-time
// assertion that every hash recomputes from its string.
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

namespace fs = std::filesystem;

inline constexpr char kGlobalsArtifactName[] = "globals.gen.hpp";

// `globals.gen.hpp` contract version.
inline constexpr std::uint32_t kGlobalsRegistryVersion = 1;

// One emitted row. `size` is the declaring schema class size when the class
// census states it; `size_known` distinguishes a stated size from "unknown".
struct GlobalRow {
  std::string name;            // engine symbol / singleton class name
  std::uint32_t name_hash = 0; // FNV-1a 32(name)
  std::string module;          // owning module file name
  GlobalKind kind = GlobalKind::Pattern;
  std::uint32_t size = 0; // class size in bytes, 0 when unknown
  bool size_known = false;
};

struct GlobalsTables {
  // Sorted by (name_hash, name, module); exact duplicates dropped and counted.
  std::vector<GlobalRow> rows;
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  std::string source = "none"; // dump_json | globals_header | none
};

// Resolves class sizes from `ir.classes`, derives the name hashes, drops exact
// duplicate (name, module, kind) rows (counted) and sorts. Rows with an empty
// name or module are skipped and counted; nothing is repaired silently.
GlobalsTables BuildGlobalsTables(const DumpIR &ir);

// True when at least one global row exists.
bool GlobalsTablesHaveEvidence(const GlobalsTables &tables);

// Every invariant the generated header asserts: non-empty rows, hashes
// recomputed from the strings, strict sort order, no duplicate (name, module)
// identity and a kind inside the emitted enum.
bool ValidateGlobalsTables(const GlobalsTables &tables, std::string &error);

bool RenderGlobals(const GlobalsTables &tables, std::string &out,
                   std::string &error);

bool WriteGlobalsArtifact(const GlobalsTables &tables, const fs::path &out_dir,
                          std::size_t &bytes_written, std::string &error);

// Host mirror of the generated lookup, used by --self-test.
const GlobalRow *FindGlobal(const GlobalsTables &tables,
                            std::uint32_t name_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_GLOBALS_HPP
