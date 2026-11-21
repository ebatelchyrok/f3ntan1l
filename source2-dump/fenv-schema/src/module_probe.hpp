/**
 * fenv-schema — module probe
 *
 * Walks a game `bin` directory, parses every `*.dll` as data (see
 * `pe_exports.hpp`), and derives the IR collections: modules, exports and
 * interface-like names.
 *
 * Interface-like names come from two sources:
 *   1. PE export names matching the version pattern;
 *   2. NUL-delimited identifier strings inside non-executable sections
 *      matching `*_001` (Source 2 style, e.g. `SchemaSystem_001`) or
 *      `*Version001` (e.g. `InputSystemVersion001`).
 *
 * Deduplication inside a module is by name, keeping the strongest source
 * (`ExportName` > `StringSuffix` > `StringVersionWord`).
 */
#pragma once
#ifndef FENV_MODULE_PROBE_HPP
#define FENV_MODULE_PROBE_HPP

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "fenv/ir.hpp"

namespace fenv {

struct ProbeOptions {
  // Restrict the scan to these file names (case-insensitive). Empty means
  // "every *.dll in the directory".
  std::vector<std::string> only_modules;
  // Inspect non-executable sections for interface-like strings.
  bool scan_embedded_strings = true;
  std::size_t min_candidate_len = 4;
  std::size_t max_candidate_len = 128;
};

struct ProbeFailure {
  std::string module;
  std::string error;
};

struct ProbeReport {
  DumpIR ir;
  std::vector<ProbeFailure>
      failures; // per-module parse/IO errors, scan continues
  std::uint32_t dll_files_found = 0; // *.dll seen in the directory
  std::uint32_t modules_probed = 0;  // modules successfully parsed into the IR
  bool fatal = false;                // directory-level failure
  std::string fatal_error;
};

// Collects the IR for `bin_dir`. The returned collections are in discovery
// order; call `fenv::Canonicalize` (or `Serialize`, which does it internally)
// before comparing or writing output.
ProbeReport ProbeDirectory(const std::filesystem::path &bin_dir,
                           const ProbeOptions &options = {});

// Pattern predicates shared with the self-test.
bool IsInterfaceSuffixName(const std::string &name); // "SchemaSystem_001"
bool IsInterfaceVersionWordName(
    const std::string &name); // "InputSystemVersion001"

} // namespace fenv

#endif // FENV_MODULE_PROBE_HPP
