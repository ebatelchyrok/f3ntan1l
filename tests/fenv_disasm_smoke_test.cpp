// Offline bddisasm/bdshemu smoke test for the fenv-schema consumer.
//
// Proves the vendored decoder/formatter/emulator link into the dumper's
// helper library and behave on malformed input: linear decoding, truncated
// instructions, straight-line emulation, external-memory abort and bounded
// instruction count. No game process or PE fixture is needed.
#include "x86_decode.hpp"

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace {

int g_failures = 0;

void check(bool condition, const char *what) {
  if (condition) {
    std::printf("  PASS  %s\n", what);
  } else {
    std::printf("  FAIL  %s\n", what);
    ++g_failures;
  }
}

} // namespace

int main() {
  std::printf("fenv-schema bddisasm/bdshemu smoke test\n");

  {
    const std::uint8_t code[] = {0xB8, 0x01, 0x00, 0x00, 0x00};
    fenv::DecodedInstruction ins;
    std::string error;
    const bool ok = fenv::DecodeInstruction(code, sizeof(code), 0x1000, ins,
                                            error);
    check(ok, "decodes mov eax, 1");
    check(error.empty(), "decode reports no error");
    check(ins.length == 5 && ins.rva == 0x1000, "instruction address/length");
    check(ins.bytes == "B8 01 00 00 00", "raw bytes are formatted as hex");
    check(ins.text.find("eax") != std::string::npos,
          "text names the destination register");
  }

  {
    // mov qword ptr [rsp+8], rbx — the worker's probe-anchor prologue shape.
    const std::uint8_t code[] = {0x48, 0x89, 0x5C, 0x24, 0x08};
    fenv::DecodedInstruction ins;
    std::string error;
    const bool ok = fenv::DecodeInstruction(code, sizeof(code), 0x2000, ins,
                                            error);
    check(ok && ins.length == 5, "decodes stack-store prologue");
    check(ins.text.find("rsp") != std::string::npos,
          "formats the memory operand");
  }

  {
    const std::uint8_t code[] = {0xB8, 0x01, 0x00, 0x00, 0x00, 0x83,
                                 0xC0, 0x02, 0x90};
    std::vector<fenv::DecodedInstruction> out;
    std::string error;
    const bool ok = fenv::DecodeInstructions(code, sizeof(code), 0x1000, 10,
                                             out, error);
    check(ok && out.size() == 3, "linearly decodes all instructions");
    check(out.size() == 3 && out[0].length == 5 && out[1].length == 3 &&
              out[2].length == 1,
          "per-instruction lengths agree");
    check(out.size() == 3 && out[0].rva == 0x1000 && out[1].rva == 0x1005 &&
              out[2].rva == 0x1008,
          "instruction RVAs advance by length");
    check(out.size() == 3 && out[2].text.find("NOP") != std::string::npos,
          "formats the last instruction");
  }

  {
    const std::uint8_t code[] = {0x90, 0x90, 0x90};
    std::vector<fenv::DecodedInstruction> out;
    std::string error;
    const bool ok =
        fenv::DecodeInstructions(code, sizeof(code), 0x3000, 2, out, error);
    check(ok && out.size() == 2, "count limit bounds the decode loop");
  }

  {
    const std::uint8_t truncated[] = {0x48};
    fenv::DecodedInstruction ins;
    std::string error;
    check(!fenv::DecodeInstruction(truncated, sizeof(truncated), 0x4000, ins,
                                   error),
          "truncated instruction is rejected");
    check(!error.empty(), "rejection carries a diagnostic");

    const std::uint8_t short_mov[] = {0xB8, 0x01};
    error.clear();
    check(!fenv::DecodeInstruction(short_mov, sizeof(short_mov), 0x4000, ins,
                                   error),
          "truncated immediate is rejected");

    error.clear();
    check(!fenv::DecodeInstruction(nullptr, 0, 0, ins, error),
          "empty buffer is rejected");
  }

  {
    const std::uint8_t code[] = {0xB8, 0x01, 0x00, 0x00, 0x00, 0x83,
                                 0xC0, 0x02, 0x90};
    const fenv::EmulationResult em =
        fenv::EmulateInstructions(code, sizeof(code), 0x1000, 3);
    check(em.ok && em.status == 0 && em.status_name == "SHEMU_SUCCESS",
          "emulates mov/add/nop to success");
    check(em.instructions == 3, "reports the requested instruction count");
    check(em.rax == 3, "emulated accumulator equals 3");
    check(em.rip == 0x1000 + 9, "emulated RIP advanced by the code length");

    const std::uint8_t external_read[] = {0x8B, 0x04, 0x25, 0x78,
                                          0x56, 0x34, 0x12};
    const fenv::EmulationResult aborted = fenv::EmulateInstructions(
        external_read, sizeof(external_read), 0x2000, 1);
    check(!aborted.ok && aborted.status_name == "SHEMU_ABORT_GLA_OUTSIDE",
          "external memory access aborts offline emulation");
    check(aborted.instructions == 0 && !aborted.error.empty(),
          "aborted emulation reports no completed instructions");

    const fenv::EmulationResult bounded =
        fenv::EmulateInstructions(code, sizeof(code), 0x1000, 0);
    check(!bounded.ok && bounded.error.find("greater than zero") !=
                             std::string::npos,
          "zero instruction budget is rejected");
  }

  if (g_failures != 0) {
    std::printf("RESULT: FAIL (%d check(s) failed)\n", g_failures);
    return 1;
  }
  std::printf("RESULT: PASS (decode + emulate, 0 failures)\n");
  return 0;
}
