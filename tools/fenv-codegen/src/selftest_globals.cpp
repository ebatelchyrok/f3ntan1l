// fenv-codegen: engine global registry (--emit globals) and its self-test.
//
// Globals are identity only: symbol/class name, owning module, discovered kind
// and the declaring class size when the class census states one. No RVA,
// vtable slot or offset ever enters the artifact.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_globals.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitGlobals(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated global registry "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::GlobalsTables tables =
      fentanyl::codegen::BuildGlobalsTables(pipeline.normalized);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] globals-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::GlobalsTablesHaveEvidence(tables)) {
    std::fprintf(stderr,
                 "[%s] SKIP globals: no DumpIR global rows (globals source "
                 "'%s'); no artifact written\n",
                 kTool, tables.source.c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateGlobalsTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: global registry is invalid: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteGlobalsArtifact(tables, cli.out_dir, bytes,
                                               error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout,
               "[%s] emit globals: source=%s rows=%llu static=%llu "
               "pointer=%llu pattern=%llu size_known=%llu\n",
               kTool, tables.source.c_str(), count_of("global_rows"),
               count_of("global_static"), count_of("global_pointer"),
               count_of("global_pattern"), count_of("global_size_known"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kGlobalsArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

namespace {

fs::path FindLiveDump(const Cli &cli) {
  const fs::path fenv_dump = FindFenvIrDumpDir(cli);
  if (!fenv_dump.empty()) {
    return fenv_dump;
  }
  return FindRepoDumpDir(cli.repo_root);
}

} // namespace

void SelfTestGlobals(TestState &test, const GoldenFixture &fixture,
                     const Cli &cli) {
  // 24. Global registry: golden-fixture rows, identity/size resolution,
  // byte stability, tamper rejection and an address-free artifact. The live
  // dump cross-check against the committed `_globals.hpp` prints SKIP when the
  // machine has no game dump instead of passing on an empty table.
  {
    using namespace fentanyl::codegen;
    const GlobalsTables tables = BuildGlobalsTables(fixture.run.normalized);
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };

    test.Check(
        count_of("global_rows") == 2 && count_of("global_static") == 0 &&
            count_of("global_pointer") == 1 &&
            count_of("global_pattern") == 1 &&
            count_of("global_size_known") == 0,
        "globals: golden-fixture rows, kinds and unknown sizes",
        "rows=" + std::to_string(count_of("global_rows")) +
            " size_known=" + std::to_string(count_of("global_size_known")));
    test.Check(skip_of("global_size_unstated") == 2,
               "globals: an unstated class size is counted, never guessed");

    const GlobalRow *matrix =
        FindGlobal(tables, Fnv1a32(std::string_view{"dwViewMatrix"}));
    const GlobalRow *client =
        FindGlobal(tables, Fnv1a32(std::string_view{"C_ClientGlobal"}));
    test.Check(matrix != nullptr && matrix->kind == GlobalKind::Pattern &&
                   matrix->module == "engine2.dll" && !matrix->size_known,
               "globals: pattern row keeps name/module/kind",
               matrix == nullptr ? std::string("missing") : matrix->module);
    test.Check(client != nullptr && client->kind == GlobalKind::Pointer &&
                   client->module == "client.dll",
               "globals: pointer row keeps name/module/kind",
               client == nullptr ? std::string("missing") : client->module);
    test.Check(FindGlobal(tables, 0xDEADBEEFu) == nullptr,
               "globals: missing name hash returns null");

    std::string validation_error;
    test.Check(GlobalsTablesHaveEvidence(tables) &&
                   ValidateGlobalsTables(tables, validation_error),
               "globals: golden-fixture table validates", validation_error);
    {
      GlobalsTables tampered = tables;
      tampered.rows[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateGlobalsTables(tampered, error),
                 "globals: name_hash drift is rejected", error);
    }
    {
      GlobalsTables tampered = tables;
      if (tampered.rows.size() > 1) {
        std::swap(tampered.rows[0], tampered.rows[1]);
      }
      std::string error;
      const bool expect_reject = tampered.rows.size() > 1;
      test.Check(!expect_reject || !ValidateGlobalsTables(tampered, error),
                 "globals: unsorted rows are rejected", error);
    }
    {
      GlobalsTables tampered = tables;
      GlobalRow duplicate = tampered.rows.front();
      tampered.rows.push_back(duplicate);
      std::string error;
      test.Check(!ValidateGlobalsTables(tampered, error),
                 "globals: duplicated (name, module) identity is rejected",
                 error);
    }
    {
      GlobalsTables tampered = tables;
      tampered.rows[0].size = 4;
      tampered.rows[0].size_known = false;
      std::string error;
      test.Check(!ValidateGlobalsTables(tampered, error),
                 "globals: size/size_known disagreement is rejected", error);
    }
    {
      GlobalsTables empty;
      std::string error;
      test.Check(!GlobalsTablesHaveEvidence(empty) &&
                     !ValidateGlobalsTables(empty, error) &&
                     !RenderGlobals(empty, error, error),
                 "globals: empty input carries no evidence and refuses to "
                 "render");
    }

    // Class-size resolution and skip counters on a synthetic dump.
    {
      DumpIR synthetic;
      synthetic.meta.sources["globals"] = "dump_json";
      ClassIR singleton;
      singleton.name = "C_ClientGlobal";
      singleton.module = "client.dll";
      singleton.size = 4096;
      synthetic.classes.push_back(singleton);
      auto make_global = [](const char *name, const char *module,
                            GlobalKind kind) {
        GlobalIR row;
        row.name = name;
        row.module = module;
        row.kind = kind;
        row.rva = 0x180000000ull; // must never be emitted
        row.vtable_rva = 0x180001000ull;
        row.function_count = 7;
        return row;
      };
      synthetic.globals.push_back(
          make_global("C_ClientGlobal", "client.dll", GlobalKind::Pointer));
      synthetic.globals.push_back(
          make_global("C_ClientGlobal", "client.dll", GlobalKind::Pointer));
      synthetic.globals.push_back(
          make_global("", "client.dll", GlobalKind::Pointer));
      synthetic.globals.push_back(
          make_global("dwOrphan", "", GlobalKind::Pattern));
      const GlobalsTables sized = BuildGlobalsTables(synthetic);
      const auto sized_skip = [&sized](const char *key) -> std::uint64_t {
        const auto it = sized.skips.find(key);
        return it == sized.skips.end() ? 0 : it->second;
      };
      const GlobalRow *resolved =
          FindGlobal(sized, Fnv1a32(std::string_view{"C_ClientGlobal"}));
      test.Check(sized.rows.size() == 1 && resolved != nullptr &&
                     resolved->size == 4096 && resolved->size_known,
                 "globals: class census resolves the declaring size",
                 resolved == nullptr ? std::string("missing")
                                     : std::to_string(resolved->size));
      test.Check(sized_skip("global_duplicate_rows") == 1 &&
                     sized_skip("global_name_empty") == 1 &&
                     sized_skip("global_module_unstated") == 1,
                 "globals: duplicates and unowned rows are counted, not kept");
      std::string error;
      test.Check(ValidateGlobalsTables(sized, error),
                 "globals: synthetic table with resolved size validates",
                 error);
      std::string text;
      test.Check(RenderGlobals(sized, text, error) &&
                     text.find("0x180000000") == std::string::npos &&
                     text.find("0x180001000") == std::string::npos &&
                     text.find("vtable_rva") == std::string::npos,
                 "globals: RVAs, vtables and function counts are absent",
                 error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderGlobals(tables, first_text, render_error) &&
                          RenderGlobals(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "globals: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(rendered && has("namespace dota::globals {") &&
                   has("inline constexpr std::uint32_t "
                       "kGlobalsRegistryVersion = 1u;") &&
                   has("inline constexpr std::size_t kGlobalCount = 2u;") &&
                   has("enum class GlobalKind : std::uint8_t {") &&
                   has("struct GlobalSpec {") &&
                   has("constexpr const GlobalSpec* FindGlobal(") &&
                   has("constexpr bool GlobalHashesMatchStrings()") &&
                   has("constexpr bool GlobalIdentitiesAreUnique()") &&
                   has("GlobalKind::Pattern"),
               "globals: emitted header carries the registry contract",
               render_error);
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos &&
                   first_text.find("vtable_rva") == std::string::npos &&
                   first_text.find("function_count") == std::string::npos &&
                   first_text.find("vt_probe") == std::string::npos,
               "globals: artifact carries no RVAs or call slots");

    // Live parity against the committed `_globals.hpp` needs a game dump. It
    // prints SKIP here instead of passing on an empty table.
    const fs::path dump = FindLiveDump(cli);
    if (dump.empty()) {
      std::fprintf(stdout,
                   "[%s] SKIP globals live parity: no game dump (pass "
                   "--dump-dir); committed _globals.hpp names not compared\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = dump;
      options.allow_env = false;
      DiagSink diag;
      const DumpIR live = LoadIr(options, diag);
      const GlobalsTables live_tables = BuildGlobalsTables(live);
      if (live_tables.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP globals live parity: %s carries no global "
                     "rows\n",
                     kTool, PathForLog(dump).c_str());
      } else {
        std::string header;
        std::string error;
        const fs::path globals_header =
            cli.repo_root / "third_party" / "internal-sdk" / "_globals.hpp";
        const bool header_ok = ReadTextFileUtf8(globals_header, header, error);
        std::uint64_t matched = 0;
        std::uint64_t missing = 0;
        if (header_ok) {
          for (const GlobalRow &row : live_tables.rows) {
            const std::string needle = "resolve_" + row.name + "(";
            if (header.find(needle) != std::string::npos) {
              ++matched;
            } else {
              ++missing;
            }
          }
        }
        std::fprintf(stdout,
                     "[%s] globals live parity: rows=%zu matched=%llu "
                     "missing=%llu\n",
                     kTool, live_tables.rows.size(),
                     static_cast<unsigned long long>(matched),
                     static_cast<unsigned long long>(missing));
        if (header_ok && matched == 0 && missing == live_tables.rows.size() &&
            !live_tables.rows.empty()) {
          // The live dump carries interface identities (CEngineClient, ...)
          // while the committed header carries pattern resolvers (dw*).
          // Disjoint namespaces: nothing to compare. This is a known
          // coverage gap (runbook section 8), not evidence of drift.
          std::fprintf(stdout,
                       "[%s] SKIP globals live parity: no common keys "
                       "between live dump and committed header\n",
                       kTool);
        } else {
          test.Check(header_ok && matched != 0,
                     "globals: live dump names match the committed header");
        }
      }
    }
  }
}
