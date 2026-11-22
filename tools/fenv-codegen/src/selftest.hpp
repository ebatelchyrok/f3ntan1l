#pragma once
#ifndef FENTANYL_CODEGEN_SELFTEST_HPP
#define FENTANYL_CODEGEN_SELFTEST_HPP

// Self-test contract shared by the per-domain self-test TUs.
//
// The self-test used to be one 3500-line function. It is now a fixed sequence
// of per-domain groups (RunSelfTest in selftest_runner.cpp) that keep the
// original block order, so the PASS/FAIL stream, the check count and the skip
// decisions are unchanged. Each group receives the shared TestState plus the
// resolved CLI only when it actually reads it.

#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

#include "cli.hpp"
#include "pipeline.hpp"

struct TestState {
  int checks = 0;
  int failures = 0;

  void Check(bool ok, const std::string &name,
             const std::string &detail = std::string()) {
    ++checks;
    if (ok) {
      std::fprintf(stdout, "[%s] PASS %s\n", kTool, name.c_str());
      return;
    }
    ++failures;
    std::fprintf(stdout, "[%s] FAIL %s", kTool, name.c_str());
    if (!detail.empty()) {
      std::fprintf(stdout, " -- %s", detail.c_str());
    }
    std::fputc('\n', stdout);
  }
};

// One full load -> normalize -> manifest run over an explicit input set, with
// environment discovery disabled so the result is a function of the arguments.
struct PipelineRun {
  bool ok = false;
  std::string error;
  DumpIR normalized;
  NormalizeReport report;
  Json manifest;
  std::string text;
};

PipelineRun RunOnce(const fs::path &repo_root, const fs::path &dump_dir,
                    const fs::path &vpk_dir, const fs::path &vpk_cache);

bool ReadBaseline(const fs::path &path, std::string &out, std::string &error);

bool JsonIsUnsigned(const Json &value, std::uint64_t expected);

const Json &JsonField(const Json &object, std::string_view key);

bool HasDiffRow(const std::vector<std::string> &diffs, std::string_view needle);

// The golden fixture: its root plus the single manifest run over it. Several
// groups assert against the same run (schema/events/domain parity), so it is
// produced once by the driver and handed to them unchanged.
struct GoldenFixture {
  fs::path root;
  PipelineRun run;
};

GoldenFixture LoadGoldenFixture(const Cli &cli);

// Groups, called by RunSelfTest in this exact order (output order contract).
void SelfTestCore(TestState &test, const GoldenFixture &fixture);
void SelfTestSchema(TestState &test, const Cli &cli,
                    const GoldenFixture &fixture);
void SelfTestEvents(TestState &test, const Cli &cli,
                    const GoldenFixture &fixture);
void SelfTestDomain(TestState &test, const GoldenFixture &fixture);
void SelfTestGameDatabase(TestState &test, const Cli &cli);
void SelfTestAbilitySpecials(TestState &test, const Cli &cli);
void SelfTestMap(TestState &test, const Cli &cli);
void SelfTestIr(TestState &test, const GoldenFixture &fixture);
void SelfTestEngineInterfaces(TestState &test, const Cli &cli);
void SelfTestNetprops(TestState &test, const Cli &cli);
void SelfTestWireIds(TestState &test, const Cli &cli);
void SelfTestHud(TestState &test);
// BEGIN feat/cg-batch2 groups (resources | script-ids | netmsgs).
void SelfTestResources(TestState &test);
void SelfTestScriptIds(TestState &test, const Cli &cli);
void SelfTestNetMsgs(TestState &test, const Cli &cli);
// END feat/cg-batch2 groups.
void SelfTestGlobals(TestState &test, const GoldenFixture &fixture,
                     const Cli &cli);
void SelfTestPlayersTeams(TestState &test, const Cli &cli);
void SelfTestEntitiesRoles(TestState &test, const Cli &cli);
void SelfTestScriptSurface(TestState &test, const Cli &cli);
void SelfTestBlobSurface(TestState &test, const Cli &cli);
void SelfTestSchemaEnums(TestState &test, const Cli &cli,
                         const GoldenFixture &fixture);
void SelfTestProtobuf(TestState &test, const Cli &cli);

int RunSelfTest(const Cli &cli);

#endif // FENTANYL_CODEGEN_SELFTEST_HPP
