// fenv-codegen — C++20 code-generation foundation for the Fentanyl SDK.
//
// Replaces the Python prototype (tools/fentanyl_codegen) as the production
// entry point for the IR -> manifest stage. It reads only existing inputs
// (schema dump JSON / project-dumper DumpIR, VPK or VPK snapshot, committed
// fallback headers) and writes only its own deterministic manifest. Generated
// SDK headers are written per family by `--emit <family>` into --out-dir; the
// remaining stub families exit with the documented "unimplemented" status
// instead of writing partial artifacts.
//
// This TU is the dispatch table only. The CLI contract lives in cli.hpp, the
// IR pipeline in pipeline.cpp, the per-family emitters and their self-test
// groups in selftest_*.cpp (one TU per domain) and the self-test driver in
// selftest_runner.cpp. Keeping the domains apart means a change to one family's
// checks recompiles that family instead of the whole 28-second TU.

#include <cstdio>

#include "cli.hpp"
#include "commands.hpp"
#include "fentanyl/codegen/emit_manifest.hpp"
#include "fentanyl/codegen/ir.hpp"
#include "selftest.hpp"

int main(int argc, char **argv) {
  Cli cli;
  if (!ParseCli(argc, argv, cli)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, cli.error.c_str());
    PrintUsage(stderr);
    return kExitUsage;
  }
  switch (cli.action) {
  case Action::Help:
    PrintUsage(stdout);
    return kExitOk;
  case Action::Version:
    std::fprintf(stdout, "%s %s (manifest v%u, ir v%u)\n", kTool, kVersion,
                 static_cast<unsigned>(fentanyl::codegen::kManifestVersion),
                 static_cast<unsigned>(fentanyl::codegen::kIrVersion));
    return kExitOk;
  case Action::SelfTest:
    return RunSelfTest(cli);
  case Action::EmitManifest:
    return CommandEmitManifest(cli);
  case Action::CheckDrift:
    return CommandCheckDrift(cli);
  case Action::Emit:
    return CommandEmit(cli);
  case Action::None:
    break;
  }
  PrintUsage(stderr);
  return kExitUsage;
}
