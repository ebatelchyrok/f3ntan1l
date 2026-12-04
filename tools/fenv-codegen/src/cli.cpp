// fenv-codegen: argument parsing and usage text.
//
// The CLI is the tool's public contract (`just fenv-codegen-*` and CI call it
// directly); it stays a single TU so the flag table cannot drift.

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

#include "cli.hpp"
#include "fentanyl/codegen/text_io.hpp"

namespace {
fs::path FindRepoRoot() {
  std::error_code error;
  const fs::path start = fs::current_path(error);
  if (error) {
    return {};
  }
  fs::path probe = start;
  for (;;) {
    if (fentanyl::codegen::PathIsFile(probe / "tools" / "fentanyl_codegen" /
                                      "PROTOTYPE.md")) {
      return probe;
    }
    const fs::path parent = probe.parent_path();
    if (parent.empty() || parent == probe) {
      break;
    }
    probe = parent;
  }
  return start;
}

bool SetAction(Cli &cli, Action action) {
  if (cli.action != Action::None) {
    cli.error = "only one action flag is allowed";
    return false;
  }
  cli.action = action;
  return true;
}

bool TakeValue(const std::string &argument, const std::string &name, int argc,
               char **argv, int &index, std::string &value) {
  const std::string prefix = name + "=";
  if (argument.rfind(prefix, 0) == 0) {
    value = argument.substr(prefix.size());
    return !value.empty();
  }
  if (argument == name) {
    if (index + 1 >= argc) {
      return false;
    }
    value = argv[++index];
    return true;
  }
  return false;
}
} // namespace

bool ParseCli(int argc, char **argv, Cli &cli) {
  for (int i = 1; i < argc; ++i) {
    const std::string argument = argv[i];
    std::string value;
    if (argument == "--help" || argument == "-h") {
      if (!SetAction(cli, Action::Help)) {
        return false;
      }
      continue;
    }
    if (argument == "--version") {
      if (!SetAction(cli, Action::Version)) {
        return false;
      }
      continue;
    }
    if (argument == "--self-test") {
      if (!SetAction(cli, Action::SelfTest)) {
        return false;
      }
      continue;
    }
    if (argument == "--emit-manifest") {
      if (!SetAction(cli, Action::EmitManifest)) {
        return false;
      }
      continue;
    }
    if (argument == "--check-drift") {
      if (!SetAction(cli, Action::CheckDrift)) {
        return false;
      }
      continue;
    }
    if (argument == "--no-env") {
      cli.allow_env = false;
      continue;
    }
    if (argument == "--allow-env") {
      cli.allow_env = true;
      continue;
    }
    if (TakeValue(argument, "--emit", argc, argv, i, value)) {
      if (!SetAction(cli, Action::Emit)) {
        return false;
      }
      cli.family = value;
      continue;
    }
    if (argument == "--emit") {
      cli.error = "--emit requires a family name";
      return false;
    }
    if (TakeValue(argument, "--repo-root", argc, argv, i, value)) {
      cli.repo_root = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--dump-dir", argc, argv, i, value)) {
      cli.dump_dir = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--vpk-dir", argc, argv, i, value)) {
      cli.vpk_dir = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--vpk-cache", argc, argv, i, value)) {
      cli.vpk_cache = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--map", argc, argv, i, value)) {
      cli.map_vpk = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--lua-lib", argc, argv, i, value)) {
      cli.lua_lib = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--wrapper-zip", argc, argv, i, value)) {
      cli.wrapper_zip = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--out", argc, argv, i, value)) {
      cli.out = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--out-dir", argc, argv, i, value)) {
      cli.out_dir = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--manifest", argc, argv, i, value)) {
      cli.manifest = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--golden", argc, argv, i, value)) {
      cli.golden = fs::path(value);
      continue;
    }
    cli.error = "unknown argument: " + argument;
    return false;
  }

  if (cli.action == Action::None) {
    cli.action = Action::Help;
  }
  if (cli.repo_root.empty()) {
    cli.repo_root = FindRepoRoot();
  }
  if (cli.out.empty()) {
    cli.out =
        cli.repo_root / "tools" / "fenv-codegen" / "build" / "manifest.json";
  }
  if (cli.out_dir.empty()) {
    cli.out_dir = cli.repo_root / "tools" / "fenv-codegen" / "build" / "out";
  }
  if (cli.manifest.empty()) {
    cli.manifest = cli.out;
  }
  if (cli.golden.empty()) {
    cli.golden = cli.repo_root / "tools" / "fentanyl_codegen" / "tests" /
                 "fixtures" / "golden";
  }
  if (cli.action == Action::Emit && cli.family.empty()) {
    cli.error = "--emit requires a family name";
    return false;
  }
  return true;
}

void PrintUsage(std::FILE *stream) {
  std::fprintf(
      stream,
      "usage: %s [options] <action>\n"
      "\n"
      "actions:\n"
      "  --self-test            golden-fixture semantics + determinism checks\n"
      "  --emit-manifest        load IR, normalize, write manifest v2\n"
      "  --check-drift          fail (exit 1) when the manifest drifted\n"
      "  --emit <family>        schema-fields|schema-arrays|schema-blobs|\n"
      "                         schema-strings|schema-enums|protobuf-fields|\n"
      "                         events|event-payloads|event-fire|loc|\n"
      "                         domain-ids|recipes|talents|facets|items|\n"
      "                         abilities|buffs|heroes|units-buildings|\n"
      "                         ability-specials|special-kinds|map|hud|\n"
      "                         game-database|engine-interfaces|netprops|\n"
      "                         resources|script-ids|netmsgs|\n"
      "                         script-surface|blob-surface\n"
      "                         globals|players-teams|entities-roles\n"
      "                         write their registry header into --out-dir;\n"
      "                         the remaining families (schema|interfaces|\n"
      "                         vdata) are stubs (exit 3)\n"
      "\n"
      "options:\n"
      "  --repo-root <dir>      repository root (default: discovered from "
      "cwd)\n"
      "  --dump-dir <dir>       schema dump directory (default: discover)\n"
      "  --vpk-dir <dir>        directory with pak01_dir.vpk\n"
      "  --vpk-cache <dir>      extracted VPK snapshot root\n"
      "  --map <path>           explicit maps/dota.vpk (default: --vpk-dir/"
      "maps/dota.vpk)\n"
      "  --lua-lib <dir>        Lua gameplay dump dir (item/ability/hero/"
      "threat data)\n"
      "  --wrapper-zip <path>   wrapper-master.zip snapshot (explicit path; "
      "missing = none)\n"
      "  --out <path>           manifest output (default: tools/fenv-codegen/"
      "build/manifest.json)\n"
      "  --out-dir <dir>        generated schema headers (default: tools/"
      "fenv-codegen/build/out)\n"
      "  --manifest <path>      baseline manifest for --check-drift\n"
      "  --golden <dir>         golden fixture root for --self-test\n"
      "  --no-env               ignore FENTANYL_* environment discovery\n"
      "  --help, --version\n",
      kTool);
}
