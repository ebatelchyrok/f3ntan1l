#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_BLOB_SURFACE_HPP
#define FENTANYL_CODEGEN_EMIT_BLOB_SURFACE_HPP

// `--emit blob-surface` -> blob_surface.gen.hpp.
//
// The opaque BLOB fields the static SDK surface reads through overlay structs
// (see CNPC::CurrentOrder). Each pinned row is an (alias, raw dump name, byte
// size) triple mirrored from the reference generator's BLOB_SURFACE_FIELDS
// (tools/gen_domain_sdk.py). Resolution input is the normalized DumpIR: the
// raw name must be present with the pinned wire size among the dump fields,
// otherwise regen fails with a non-zero exit instead of emitting a stale id.
//
// A patch that renames one of these fields, or changes its size, therefore
// breaks regen loudly instead of silently reading garbage at runtime. Blob
// sizes are asserted from dump wire sizes. Everything is sorted by alias, so
// two runs over the same dump produce identical bytes. Artifacts are written
// under the caller's output directory only; nothing here may touch
// sdk/include.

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

inline constexpr char kBlobSurfaceArtifactName[] = "blob_surface.gen.hpp";

// One pinned opaque field: the `dota::blobs::k<Alias>` constant exposing
// `schema::blob::<raw_name>` with a `<size>`-byte overlay struct.
struct BlobSurfacePin {
  std::string_view alias;
  std::string_view raw_name;
  std::int32_t size = 0;
};

// The pinned rows (mirrors BLOB_SURFACE_FIELDS in tools/gen_domain_sdk.py).
// A row is emitted only when the dump carries its raw field at exactly this
// wire size; any other outcome is a fail-closed regen error, never a guess.
inline constexpr BlobSurfacePin kBlobSurfacePins[] = {
    {"CurrentQueuedOrder", "m_CurrentQueuedOrder", 64},
};

struct BlobSurfaceEntry {
  std::string alias;
  std::string raw_name;
  std::int32_t size = 0;
};

struct BlobSurfaceTables {
  std::vector<BlobSurfaceEntry> entries; // sorted by alias
  std::map<std::string, std::int64_t> counts; // family -> emitted rows
  std::map<std::string, std::int64_t> skips;  // counter -> occurrences
};

// Resolves the surface from the normalized DumpIR. Every pinned raw name must
// be present with its pinned wire size among the dump fields (instance and
// static alike, like the reference generator's FIELD_BLOB scan); otherwise
// returns false with `error` (non-zero exit at the command level).
bool BuildBlobSurfaceTables(const DumpIR &ir, BlobSurfaceTables &tables,
                            std::string &error);

// Renders blob_surface.gen.hpp byte-identical to the reference generator's
// text for the same entry set (same banner, same row shapes, LF, one trailing
// newline). False when the tables are empty.
bool RenderBlobSurface(const BlobSurfaceTables &tables, std::string &out,
                       std::string &error);

// Renders and writes `<out_dir>/blob_surface.gen.hpp`. Returns false (with
// `error`) on I/O failure; `bytes_written` receives the artifact size.
bool WriteBlobSurfaceArtifact(const BlobSurfaceTables &tables,
                              const fs::path &out_dir,
                              std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed header
// ---------------------------------------------------------------------------

struct BlobSurfaceParity {
  bool available = false;
  std::string reason;
  std::size_t committed = 0;
  std::size_t emitted = 0;
  std::size_t matched = 0;
  std::size_t missing = 0;
  std::size_t extra = 0;
  std::size_t mismatched = 0;
  std::vector<std::string> mismatches; // human-readable, capped
};

// Reads sdk/include/dota/generated/blob_surface.gen.hpp read-only and
// compares every row. `committed_dir` is the `sdk/include/dota/generated`
// directory.
BlobSurfaceParity CheckCommittedBlobSurfaceParity(
    const BlobSurfaceTables &tables, const fs::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_BLOB_SURFACE_HPP
