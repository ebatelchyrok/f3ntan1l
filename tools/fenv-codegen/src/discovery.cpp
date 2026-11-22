// fenv-codegen: input discovery (dump dirs, fenv IR dump dir, wire blob dir).
//
// Explicit CLI paths win, then the fenv-schema build output, then the newest
// schema-dump entry. Nothing here fails: an absent input returns an empty path
// and the caller reports SKIP.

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

#include "discovery.hpp"
#include "fentanyl/codegen/text_io.hpp"

// Newest repository dump that carries a dezlock `_all-modules.json` (the same
// shape the loader discovers). Empty when the machine has no dump, in which
// case the schema parity check is skipped instead of failing.
fs::path FindRepoDumpDir(const fs::path &repo_root) {
  const fs::path root = repo_root / "source2-dump" / "schema-dump";
  if (!fentanyl::codegen::PathIsDirectory(root)) {
    return {};
  }
  std::error_code error;
  fs::directory_iterator it(root, error);
  if (error) {
    return {};
  }
  const fs::directory_iterator end;
  fs::path best;
  fs::file_time_type best_time{};
  bool have_best = false;
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    if (!fentanyl::codegen::PathIsFile(it->path() / "_all-modules.json")) {
      continue;
    }
    std::error_code time_error;
    const fs::file_time_type time = fs::last_write_time(it->path(), time_error);
    if (!have_best || (!time_error && time > best_time)) {
      best = it->path();
      best_time = time;
      have_best = true;
    }
  }
  return best;
}

// Dump directory with a project-dumper `fenv-ir.json`: the only source that
// can carry flattened-serializer netprop rows. Explicit --dump-dir wins, then
// the fenv-schema build output, then the newest schema-dump entry. Empty when
// none exists, in which case the live netprop check reports SKIP.
fs::path FindFenvIrDumpDir(const Cli &cli) {
  if (!cli.dump_dir.empty() &&
      fentanyl::codegen::PathIsFile(cli.dump_dir / "fenv-ir.json")) {
    return cli.dump_dir;
  }
  const fs::path build =
      cli.repo_root / "source2-dump" / "fenv-schema" / "build";
  if (fentanyl::codegen::PathIsFile(build / "fenv-ir.json")) {
    return build;
  }
  const fs::path root = cli.repo_root / "source2-dump" / "schema-dump";
  if (!fentanyl::codegen::PathIsDirectory(root)) {
    return {};
  }
  std::error_code error;
  fs::directory_iterator it(root, error);
  if (error) {
    return {};
  }
  const fs::directory_iterator end;
  fs::path best;
  fs::file_time_type best_time{};
  bool have_best = false;
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    if (!fentanyl::codegen::PathIsFile(it->path() / "fenv-ir.json")) {
      continue;
    }
    std::error_code time_error;
    const fs::file_time_type time = fs::last_write_time(it->path(), time_error);
    if (!have_best || (!time_error && time > best_time)) {
      best = it->path();
      best_time = time;
      have_best = true;
    }
  }
  return best;
}

// Directory with raw FileDescriptorProto blobs (`wire/*.bin`, `*.fdpb`) —
// the only input that can carry wire message IDs. Explicit --dump-dir wins,
// then the fenv-schema build output, then the newest schema-dump entry.
// Empty when none exists, in which case the wire-ID check reports SKIP.
fs::path FindWireBlobDir(const Cli &cli) {
  if (!cli.dump_dir.empty() &&
      fentanyl::codegen::PathIsDirectory(cli.dump_dir / "wire")) {
    return cli.dump_dir / "wire";
  }
  const fs::path build =
      cli.repo_root / "source2-dump" / "fenv-schema" / "build" / "wire";
  if (fentanyl::codegen::PathIsDirectory(build)) {
    return build;
  }
  const fs::path dump = FindFenvIrDumpDir(cli);
  if (!dump.empty() && fentanyl::codegen::PathIsDirectory(dump / "wire")) {
    return dump / "wire";
  }
  if (!cli.dump_dir.empty()) {
    return cli.dump_dir / "wire";
  }
  if (!dump.empty()) {
    return dump / "wire";
  }
  return cli.repo_root / "source2-dump" / "fenv-schema" / "build" / "wire";
}
