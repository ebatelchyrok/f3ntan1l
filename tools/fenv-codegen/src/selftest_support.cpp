// fenv-codegen: shared self-test helpers.
//
// RunOnce is environment-free by construction (allow_env = false) so every
// golden/parity check sees a function of its arguments only.

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fentanyl/codegen/emit_manifest.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/normalize.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

PipelineRun RunOnce(const fs::path &repo_root, const fs::path &dump_dir,
                    const fs::path &vpk_dir, const fs::path &vpk_cache) {
  PipelineRun run;
  LoadOptions options;
  options.repo_root = repo_root;
  options.dump_dir = dump_dir;
  options.vpk_dir = vpk_dir;
  options.vpk_cache = vpk_cache;
  options.allow_env = false;
  fentanyl::codegen::DiagSink diag;
  DumpIR ir = fentanyl::codegen::LoadIr(options, diag);
  run.normalized = fentanyl::codegen::Normalize(std::move(ir), run.report);
  run.manifest = fentanyl::codegen::BuildManifest(run.normalized, run.report);
  run.ok = fentanyl::codegen::RenderManifest(run.manifest, run.text, run.error);
  return run;
}

bool ReadBaseline(const fs::path &path, std::string &out, std::string &error) {
  std::string bytes;
  if (!fentanyl::codegen::ReadFileBytes(path, bytes, error)) {
    return false;
  }
  out = fentanyl::codegen::NormalizeNewlines(bytes);
  return true;
}

bool JsonIsUnsigned(const Json &value, std::uint64_t expected) {
  if (value.is_number_unsigned()) {
    return value.get<std::uint64_t>() == expected;
  }
  if (value.is_number_integer()) {
    return value.get<std::int64_t>() >= 0 &&
           static_cast<std::uint64_t>(value.get<std::int64_t>()) == expected;
  }
  return false;
}

const Json &JsonField(const Json &object, std::string_view key) {
  static const Json kNull;
  if (!object.is_object()) {
    return kNull;
  }
  const auto it = object.find(std::string(key));
  return it == object.end() ? kNull : *it;
}

bool HasDiffRow(const std::vector<std::string> &diffs,
                std::string_view needle) {
  for (const std::string &row : diffs) {
    if (row.find(needle) != std::string::npos) {
      return true;
    }
  }
  return false;
}

GoldenFixture LoadGoldenFixture(const Cli &cli) {
  GoldenFixture fixture;
  fixture.root = cli.golden;
  fixture.run =
      RunOnce(fixture.root, fixture.root / "dump", fixture.root / "missing-vpk",
              fixture.root / "vpk_cache");
  return fixture;
}
