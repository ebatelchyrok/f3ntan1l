/**
 * fenv-schema — offline x64 decode/emulation (bddisasm + bdshemu)
 *
 * Pure byte-buffer helpers used by the `disasm` command: decode one/linear
 * instructions from a PE file image and emulate straight-line code without
 * touching process memory or the game. No Windows headers here, so the
 * smoke test compiles on the host toolchain without a PE fixture.
 */
#pragma once
#ifndef FENV_X86_DECODE_HPP
#define FENV_X86_DECODE_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace fenv {

struct DecodedInstruction {
  std::uint64_t rva = 0;
  std::uint32_t length = 0;
  std::string bytes; // uppercase hex bytes, space separated
  std::string text;  // Intel-syntax mnemonic/operands
};

struct EmulationResult {
  bool ok = false;
  std::uint32_t status = 0;
  std::string status_name;
  std::uint32_t instructions = 0;
  std::uint64_t rax = 0;
  std::uint64_t rip = 0;
  std::string error;
};

// Decodes one x64 instruction from code[0..size). `rip` is the module-relative
// address used to format RIP-relative operands.
bool DecodeInstruction(const std::uint8_t *code, std::size_t size,
                       std::uint64_t rip, DecodedInstruction &out,
                       std::string &error);

// Decodes up to max_count instructions linearly from code[0..size), starting
// at start_rva. Stops cleanly at the end of the buffer.
bool DecodeInstructions(const std::uint8_t *code, std::size_t size,
                        std::uint64_t start_rva, std::size_t max_count,
                        std::vector<DecodedInstruction> &out,
                        std::string &error);

// Emulates up to max_instructions in a private copy of code. External memory
// accesses are rejected (abort) because the tool is offline.
EmulationResult EmulateInstructions(const std::uint8_t *code, std::size_t size,
                                    std::uint64_t start_rva,
                                    std::uint32_t max_instructions);

} // namespace fenv

#endif // FENV_X86_DECODE_HPP
