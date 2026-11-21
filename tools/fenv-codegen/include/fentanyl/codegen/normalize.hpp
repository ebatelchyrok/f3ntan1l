#pragma once
#ifndef FENTANYL_CODEGEN_NORMALIZE_HPP
#define FENTANYL_CODEGEN_NORMALIZE_HPP

// Deterministic ordering, dedupe and FNV-1a collision audit.
//
// The loader preserves source order; this stage sorts every table by an
// explicit key (matching tools/fentanyl_codegen/normalize.py), drops exact
// duplicates with a counter, and reports hash collisions without ever dropping
// them. The returned IR plus report is a pure function of the input IR.

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

DumpIR Normalize(DumpIR ir, NormalizeReport &report);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_NORMALIZE_HPP
