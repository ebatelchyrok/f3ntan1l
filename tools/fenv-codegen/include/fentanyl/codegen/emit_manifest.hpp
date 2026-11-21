#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_MANIFEST_HPP
#define FENTANYL_CODEGEN_EMIT_MANIFEST_HPP

// Manifest v2 builder + deterministic writer + drift diff.
//
// Byte contract (tools/fentanyl_codegen/PROTOTYPE.md §7):
//   sorted keys, 2-space indent, ASCII-only, integers only, LF, one trailing
//   newline, no absolute paths and no run timestamp. The golden fixture
//   tools/fentanyl_codegen/tests/fixtures/golden/expected/manifest.json is the
//   acceptance artifact.

#include <cstddef>
#include <string>
#include <vector>

#include "fentanyl/codegen/ir.hpp"
#include "fentanyl/codegen/json_io.hpp"

namespace fentanyl::codegen {

Json BuildManifest(const DumpIR &ir, const NormalizeReport &report);

bool RenderManifest(const Json &manifest, std::string &out, std::string &error);

// Human-readable drift rows (expected -> actual), mirroring the prototype's
// diff_manifests: schema, sources, counts, per-module rows, skips, collisions,
// problems.
std::vector<std::string> DiffManifests(const Json &expected, const Json &actual,
                                       std::size_t limit = 200);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_MANIFEST_HPP
