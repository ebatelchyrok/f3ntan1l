// fenv-codegen: the IR -> normalize pipeline plus the shared command helpers
// (source labels, summary lines, manifest rendering and the sdk/include guard).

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

LoadOptions MakeLoadOptions(const Cli &cli) {
  LoadOptions options;
  options.repo_root = cli.repo_root;
  options.dump_dir = cli.dump_dir;
  options.vpk_dir = cli.vpk_dir;
  options.vpk_cache = cli.vpk_cache;
  options.allow_env = cli.allow_env;
  return options;
}

PipelineResult RunPipeline(const Cli &cli, fentanyl::codegen::DiagSink &diag) {
  PipelineResult result;
  DumpIR ir = fentanyl::codegen::LoadIr(MakeLoadOptions(cli), diag);
  result.normalized =
      fentanyl::codegen::Normalize(std::move(ir), result.report);
  return result;
}

std::string SourceOf(const DumpIR &ir, const std::string &category) {
  const auto it = ir.meta.sources.find(category);
  return it == ir.meta.sources.end() ? "none" : it->second;
}

void PrintSummary(const DumpIR &ir, std::FILE *stream) {
  std::uint64_t fields = 0;
  std::uint64_t static_fields = 0;
  for (const auto &field : ir.fields) {
    if (field.is_static) {
      ++static_fields;
    } else {
      ++fields;
    }
  }
  std::fprintf(stream,
               "[%s] schema=%s id=0x%08x modules=%zu classes=%zu fields=%llu "
               "static=%llu enums=%zu globals=%zu netprops=%zu vdata=%zu "
               "events=%zu loc=%zu\n",
               kTool, SourceOf(ir, "schema").c_str(),
               static_cast<unsigned>(ir.meta.schema_dump_id), ir.modules.size(),
               ir.classes.size(), static_cast<unsigned long long>(fields),
               static_cast<unsigned long long>(static_fields), ir.enums.size(),
               ir.globals.size(), ir.netprops.size(), ir.vdata.size(),
               ir.events.size(), ir.loc.size());
  std::string sources;
  for (const auto &[key, value] : ir.meta.sources) {
    if (!sources.empty()) {
      sources.push_back(' ');
    }
    sources += key;
    sources.push_back('=');
    sources += value;
  }
  std::fprintf(stream, "[%s] sources: %s\n", kTool, sources.c_str());
}

void PrintReportWarnings(const NormalizeReport &report) {
  if (!report.collisions.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: %zu FNV-1a collision group(s); see manifest\n",
                 kTool, report.collisions.size());
  }
  for (const std::string &problem : report.problems) {
    std::fprintf(stderr, "[%s] WARN: %s\n", kTool, problem.c_str());
  }
}

bool RenderManifestOrReport(const DumpIR &ir, const NormalizeReport &report,
                            std::string &text) {
  const Json manifest = fentanyl::codegen::BuildManifest(ir, report);
  std::string error;
  if (!fentanyl::codegen::RenderManifest(manifest, text, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return false;
  }
  return true;
}

std::string AsciiLower(std::string text) {
  for (char &c : text) {
    if (c >= 'A' && c <= 'Z') {
      c = static_cast<char>(c - 'A' + 'a');
    }
  }
  return text;
}

// Generated schema headers must never land in the shipped SDK tree.
// Both sides are resolved to absolute canonical paths first: a relative
// --repo-root must not be able to bypass the guard just because the out-dir is
// absolute (or vice versa).
bool IsUnderSdkInclude(const fs::path &repo_root, const fs::path &out_dir) {
  std::error_code error;
  const fs::path absolute_out = fs::weakly_canonical(out_dir, error);
  if (error) {
    return false;
  }
  std::error_code root_error;
  const fs::path absolute_root =
      fs::weakly_canonical(repo_root / "sdk" / "include", root_error);
  if (root_error) {
    return false;
  }
  const std::string root = AsciiLower(absolute_root.generic_string());
  const std::string target = AsciiLower(absolute_out.generic_string());
  if (target.size() < root.size() ||
      target.compare(0, root.size(), root) != 0) {
    return false;
  }
  return target.size() == root.size() || target[root.size()] == '/';
}
