/**
 * fenv-schema worker — IR assembly
 *
 * Converts walker results plus RTTI rows into the shared `fenv::DumpIR`
 * contract so the live worker and the offline probe serialize through exactly
 * the same deterministic writer (`src/ir_json.cpp`).
 */
#pragma once
#ifndef FENV_WORKER_IR_BUILDER_HPP
#define FENV_WORKER_IR_BUILDER_HPP

#include <string>
#include <vector>

#include "fenv/ir.hpp"
#include "rtti_scan.hpp"
#include "schema_walker.hpp"

namespace fenv::worker {

struct RttiRecord {
  std::string module; // module file name, e.g. "client.dll"
  RttiClass info;
};

// Fills `out` from scratch. The caller is expected to pass an empty DumpIR;
// `Canonicalize` (called by `Serialize`) computes all counters and ordering.
void BuildDumpIR(const SchemaWalker &walker,
                 const std::vector<RttiRecord> &rtti, DumpIR &out);

} // namespace fenv::worker

#endif // FENV_WORKER_IR_BUILDER_HPP
