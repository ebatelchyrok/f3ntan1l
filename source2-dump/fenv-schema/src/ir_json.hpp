/**
 * fenv-schema - deterministic IR JSON writer
 */
#pragma once
#ifndef FENV_IR_JSON_HPP
#define FENV_IR_JSON_HPP

#include <string>

#include "fenv/ir.hpp"

namespace fenv {

// Serializes `ir` into deterministic ASCII JSON.
//
// The input is canonicalized into a private copy first, so the caller does not
// have to sort anything: identical inputs always produce identical bytes
// (no timestamps, no locale-dependent number formatting, ASCII-only output).
// `pretty` selects two-space indentation; the compact form is a single line.
// Both forms end with exactly one trailing newline.
std::string Serialize(const DumpIR &ir, bool pretty = true);

// Structural scan for the emitted JSON: balanced containers, no unterminated
// string, at least one value. This is a cheap shape check, not a full parser.
bool JsonWellFormed(const std::string &text);

// Facts recovered from an IR document by `ValidateIrDocument`.
struct IrDocumentInfo {
  int format_version = 0;
  std::string mode; // "static" (probe) or "live" (worker)
  std::uint32_t module_count = 0;
  std::uint32_t schema_class_count = 0;
  std::uint32_t schema_field_count = 0;
};

// Validates a worker-produced IR document before it is accepted as a dump:
// well-formed JSON, every top-level key present, `format_version` matching
// kIrFormatVersion and `meta.mode == "live"`. Returns false with `error` and
// still fills `info` with whatever was readable, so callers can report a
// partial result instead of guessing.
bool ValidateIrDocument(const std::string &text, IrDocumentInfo &info,
                        std::string &error);

} // namespace fenv

#endif // FENV_IR_JSON_HPP
