/**
 * fenv-schema — offline x64 decode/emulation (implementation)
 *
 * bddisasm decodes/formats instructions; bdshemu emulates them over a private
 * copy of the bytes. All addresses and sizes are module-relative; no external
 * memory is ever dereferenced (AccessMemory stays null and MemThreshold 0).
 */
#include "x86_decode.hpp"

#include <bddisasm.h>
#include <bdshemu.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <utility>

namespace fenv {
namespace {

constexpr ND_UINT32 kEmuStackSize = 0x2000;
constexpr ND_UINT64 kEmuStackBase = 0x100000;
constexpr std::size_t kMaxEmulationBytes = 64 * 1024;
constexpr char kHex[] = "0123456789ABCDEF";

std::string HexBytes(const std::uint8_t *bytes, std::size_t size) {
  std::string out;
  out.reserve(size * 3);
  for (std::size_t i = 0; i < size; ++i) {
    if (i != 0)
      out.push_back(' ');
    out.push_back(kHex[(bytes[i] >> 4) & 0x0F]);
    out.push_back(kHex[bytes[i] & 0x0F]);
  }
  return out;
}

const char *ShemuStatusNameImpl(std::uint32_t status) {
  switch (status) {
  case SHEMU_SUCCESS:
    return "SHEMU_SUCCESS";
  case SHEMU_ABORT_GLA_OUTSIDE:
    return "SHEMU_ABORT_GLA_OUTSIDE";
  case SHEMU_ABORT_BRANCH_OUTSIDE:
    return "SHEMU_ABORT_BRANCH_OUTSIDE";
  case SHEMU_ABORT_UNSUPPORTED_INSTRUX:
    return "SHEMU_ABORT_UNSUPPORTED_INSTRUX";
  case SHEMU_ABORT_INVALID_INSTRUX:
    return "SHEMU_ABORT_INVALID_INSTRUX";
  case SHEMU_ABORT_ADDRESSING_UNSUPPORTED:
    return "SHEMU_ABORT_ADDRESSING_UNSUPPORTED";
  case SHEMU_ABORT_REGISTER_NOT_SUPPORTED:
    return "SHEMU_ABORT_REGISTER_NOT_SUPPORTED";
  case SHEMU_ABORT_INVALID_PARAMETER:
    return "SHEMU_ABORT_INVALID_PARAMETER";
  case SHEMU_ABORT_OP_TOO_LARGE:
    return "SHEMU_ABORT_OP_TOO_LARGE";
  case SHEMU_ABORT_NO_PRIVILEGE:
    return "SHEMU_ABORT_NO_PRIVILEGE";
  case SHEMU_ABORT_CANT_EMULATE:
    return "SHEMU_ABORT_CANT_EMULATE";
  case SHEMU_ABORT_SHELLCODE_DETECTED:
    return "SHEMU_ABORT_SHELLCODE_DETECTED";
  default:
    return "SHEMU_UNKNOWN";
  }
}

} // namespace

bool DecodeInstruction(const std::uint8_t *code, std::size_t size,
                       std::uint64_t rip, DecodedInstruction &out,
                       std::string &error) {
  out = DecodedInstruction{};
  if (code == nullptr || size == 0) {
    error = "empty code buffer";
    return false;
  }
  INSTRUX ix{};
  const NDSTATUS status = NdDecodeEx(&ix, code, static_cast<ND_SIZET>(size),
                                     static_cast<ND_UINT8>(ND_CODE_64),
                                     static_cast<ND_UINT8>(ND_DATA_64));
  if (!ND_SUCCESS(status)) {
    char detail[32];
    std::snprintf(detail, sizeof(detail), "0x%08X",
                  static_cast<unsigned>(status));
    error = std::string("bddisasm decode failed (status ") + detail + ")";
    return false;
  }
  if (ix.Length == 0 || static_cast<std::size_t>(ix.Length) > size) {
    error = "bddisasm returned an invalid instruction length";
    return false;
  }
  char text[ND_MIN_BUF_SIZE] = {};
  const NDSTATUS format =
      NdToText(&ix, rip, static_cast<ND_UINT32>(sizeof(text)), text);
  if (!ND_SUCCESS(format)) {
    error = "bddisasm format failed";
    return false;
  }
  out.rva = rip;
  out.length = static_cast<std::uint32_t>(ix.Length);
  out.bytes = HexBytes(code, out.length);
  out.text = text;
  return true;
}

bool DecodeInstructions(const std::uint8_t *code, std::size_t size,
                        std::uint64_t start_rva, std::size_t max_count,
                        std::vector<DecodedInstruction> &out,
                        std::string &error) {
  out.clear();
  if (max_count == 0)
    return true;
  if (code == nullptr || size == 0) {
    error = "empty code buffer";
    return false;
  }
  std::size_t offset = 0;
  while (out.size() < max_count && offset < size) {
    DecodedInstruction ins;
    std::string why;
    if (!DecodeInstruction(code + offset, size - offset, start_rva + offset,
                           ins, why)) {
      char at[32];
      std::snprintf(at, sizeof(at), "0x%llX",
                    static_cast<unsigned long long>(offset));
      error = std::string("at +") + at + ": " + why;
      return false;
    }
    offset += ins.length;
    out.push_back(std::move(ins));
  }
  return true;
}

EmulationResult EmulateInstructions(const std::uint8_t *code, std::size_t size,
                                    std::uint64_t start_rva,
                                    std::uint32_t max_instructions) {
  EmulationResult result;
  auto reject = [&result](const char *why) {
    result.status = SHEMU_ABORT_INVALID_PARAMETER;
    result.status_name = ShemuStatusNameImpl(result.status);
    result.error = why;
    return result;
  };
  if (code == nullptr || size == 0)
    return reject("empty code buffer");
  if (max_instructions == 0)
    return reject("max_instructions must be greater than zero");
  if (size > kMaxEmulationBytes ||
      size > std::numeric_limits<ND_UINT32>::max() ||
      size + kEmuStackSize > std::numeric_limits<ND_UINT32>::max()) {
    return reject("code window too large for offline emulation");
  }

  // bdshemu may write to the shellcode buffer (self-modifying code); copy it.
  std::vector<ND_UINT8> shellcode(size);
  std::memcpy(shellcode.data(), code, size);
  std::vector<ND_UINT8> stack(kEmuStackSize, 0);
  std::vector<ND_UINT8> intbuf(size + kEmuStackSize, 0);

  SHEMU_CONTEXT ctx{};
  ctx.Shellcode = shellcode.data();
  ctx.ShellcodeBase = start_rva;
  ctx.ShellcodeSize = static_cast<ND_UINT32>(size);
  ctx.Stack = stack.data();
  ctx.StackBase = kEmuStackBase;
  ctx.StackSize = kEmuStackSize;
  ctx.Intbuf = intbuf.data();
  ctx.IntbufSize = static_cast<ND_UINT32>(intbuf.size());
  ctx.Registers.RegRsp = kEmuStackBase + kEmuStackSize / 2;
  ctx.Registers.RegFlags = static_cast<ND_UINT64>(NDR_RFLAG_IF | 2);
  ctx.Registers.RegRip = start_rva;
  ctx.Registers.RegCr0 = 0x0000000080050031ull;
  ctx.Registers.RegCr4 = 0x0000000000170678ull;
  ctx.Segments.Cs.Selector = 0x10;
  ctx.Segments.Ds.Selector = 0x28;
  ctx.Segments.Es.Selector = 0x28;
  ctx.Segments.Ss.Selector = 0x28;
  ctx.Segments.Fs.Selector = 0x30;
  ctx.Segments.Fs.Base = 0x7FFF0000ull;
  ctx.Segments.Gs.Selector = 0x30;
  ctx.Segments.Gs.Base = 0x7FFF0000ull;
  ctx.Mode = static_cast<ND_UINT8>(ND_CODE_64);
  ctx.Ring = 3;
  ctx.TibBase = ctx.Segments.Gs.Base;
  ctx.Flags = 0;
  ctx.Options = 0;
  ctx.MaxInstructionsCount = max_instructions;
  ctx.NopThreshold = SHEMU_DEFAULT_NOP_THRESHOLD;
  ctx.StrThreshold = SHEMU_DEFAULT_STR_THRESHOLD;
  ctx.MemThreshold = SHEMU_DEFAULT_MEM_THRESHOLD;
  // AccessMemory stays null: any access outside shellcode/stack aborts.

  result.status = static_cast<std::uint32_t>(ShemuEmulate(&ctx));
  result.ok = result.status == SHEMU_SUCCESS;
  result.status_name = ShemuStatusNameImpl(result.status);
  // bdshemu increments InstructionsCount in the loop condition: on success it
  // is MaxInstructionsCount + 1, on abort it counts the failing iteration.
  if (result.ok) {
    result.instructions = max_instructions;
  } else {
    result.instructions =
        ctx.InstructionsCount > 0 ? ctx.InstructionsCount - 1 : 0;
  }
  result.rax = ctx.Registers.RegRax;
  result.rip = ctx.Registers.RegRip;
  if (!result.ok)
    result.error = "emulation stopped: " + result.status_name;
  return result;
}

} // namespace fenv
