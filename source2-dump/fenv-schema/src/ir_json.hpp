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

} // namespace fenv

#endif // FENV_IR_JSON_HPP
