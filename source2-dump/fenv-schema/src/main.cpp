/**
 * fenv-schema - CLI entry point
 *
 * Commands:
 *   scan       IR for every *.dll in the game bin directory (default)
 *   self-test  end-to-end checks against schemasystem.dll / localize.dll
 *   locate     print the auto-detected bin directory
 *
 * The tool only reads DLL files as bytes. It never calls LoadLibrary, never
 * maps an image and never executes game code - the self-test asserts that
 * neither probed module ends up loaded in this process.
 */
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <shellapi.h>

#include "game_locate.hpp"
#include "ir_json.hpp"
#include "module_probe.hpp"
#include "pe_exports.hpp"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

namespace {

struct Options {
  std::string command = "scan";
  std::filesystem::path bin_dir;
  std::filesystem::path out_path;
  std::vector<std::string> modules;
  bool compact = false;
  bool no_strings = false;
  bool quiet = false;
  bool verbose = false;
};

std::string Utf8FromWide(const std::wstring &text) {
  if (text.empty())
    return {};
  const int needed = ::WideCharToMultiByte(CP_UTF8, 0, text.data(),
                                           static_cast<int>(text.size()),
                                           nullptr, 0, nullptr, nullptr);
  if (needed <= 0)
    return {};
  std::string out(static_cast<std::size_t>(needed), '\0');
  ::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), needed, nullptr, nullptr);
  return out;
}

std::string Utf8FromPath(const std::filesystem::path &path) {
  return Utf8FromWide(path.wstring());
}

void PrintUsage() {
  std::printf(
      "fenv-schema %s - Source 2 IR dump foundation (read-only, no DLL "
      "loading)\n"
      "\n"
      "Usage:\n"
      "  fenv-schema scan       [--bin-dir <dir>] [--module <name.dll>]...\n"
      "                         [--out <file>] [--compact] [--no-strings] "
      "[--verbose]\n"
      "  fenv-schema self-test  [--bin-dir <dir>] [--out <file>] "
      "[--no-strings] [--verbose]\n"
      "  fenv-schema locate\n"
      "  fenv-schema --version | --help\n"
      "\n"
      "scan reads every *.dll in the game bin directory and emits "
      "deterministic\n"
      "JSON: modules (PE timestamp / SizeOfImage / checksum), export tables "
      "and\n"
      "interface-like names (*_001 / *Version001). Without --out the JSON goes "
      "to\n"
      "stdout and the summary to stderr.\n"
      "\n"
      "self-test parses schemasystem.dll and localize.dll, checks the "
      "discovered\n"
      "exports/interfaces and proves byte-identical output across two scans.\n"
      "\n"
      "The bin directory is resolved from --bin-dir, then "
      "$FENTANYL_DOTA2_BIN_DIR,\n"
      "then the Steam registry and libraryfolders.vdf.\n",
      fenv::kToolVersion);
}

bool ParseArgs(const std::vector<std::wstring> &argv, Options &options,
               std::string &error) {
  for (std::size_t i = 1; i < argv.size(); ++i) {
    const std::wstring &arg = argv[i];
    if (arg == L"scan" || arg == L"self-test" || arg == L"locate") {
      options.command = Utf8FromWide(arg);
      continue;
    }
    if (arg == L"--self-test") {
      options.command = "self-test";
      continue;
    }
    if (arg == L"--help" || arg == L"-h") {
      options.command = "help";
      continue;
    }
    if (arg == L"--version") {
      options.command = "version";
      continue;
    }
    if (arg == L"--bin-dir" || arg == L"--out" || arg == L"--module") {
      if (i + 1 >= argv.size()) {
        error = "missing value for " + Utf8FromWide(arg);
        return false;
      }
      const std::wstring &value = argv[++i];
      if (arg == L"--bin-dir") {
        options.bin_dir = std::filesystem::path(value);
      } else if (arg == L"--out") {
        options.out_path = std::filesystem::path(value);
      } else {
        options.modules.push_back(Utf8FromWide(value));
      }
      continue;
    }
    if (arg == L"--compact") {
      options.compact = true;
      continue;
    }
    if (arg == L"--no-strings") {
      options.no_strings = true;
      continue;
    }
    if (arg == L"--quiet") {
      options.quiet = true;
      continue;
    }
    if (arg == L"--verbose") {
      options.verbose = true;
      continue;
    }
    error = "unknown argument: " + Utf8FromWide(arg);
    return false;
  }
  return true;
}

bool ExistsNoThrow(const std::filesystem::path &path) {
  std::error_code ec;
  const bool exists = std::filesystem::exists(path, ec);
  return exists && !ec;
}

bool WriteTextFile(const std::filesystem::path &path, const std::string &text,
                   std::string &error) {
  const std::filesystem::path parent = path.parent_path();
  if (!parent.empty()) {
    std::error_code ec;
    std::filesystem::create_directories(parent, ec);
    if (ec) {
      error = "cannot create " + Utf8FromPath(parent) + ": " + ec.message();
      return false;
    }
  }
  std::ofstream stream(path, std::ios::binary | std::ios::trunc);
  if (!stream) {
    error = "cannot open " + Utf8FromPath(path) + " for writing";
    return false;
  }
  stream.write(text.data(), static_cast<std::streamsize>(text.size()));
  if (!stream) {
    error = "short write to " + Utf8FromPath(path);
    return false;
  }
  return true;
}

// Structural sanity check for the emitted JSON: balanced containers, no
// unterminated string, non-empty document.
bool JsonWellFormed(const std::string &text) {
  int depth = 0;
  bool in_string = false;
  bool escaped = false;
  bool saw_value = false;
  for (char c : text) {
    if (in_string) {
      if (escaped) {
        escaped = false;
      } else if (c == '\\') {
        escaped = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    }
    switch (c) {
    case '"':
      in_string = true;
      saw_value = true;
      break;
    case '{':
    case '[':
      ++depth;
      saw_value = true;
      break;
    case '}':
    case ']':
      --depth;
      if (depth < 0)
        return false;
      break;
    case '\n':
    case '\r':
    case '\t':
    case ' ':
    case ',':
    case ':':
      break;
    default:
      saw_value = true;
      break;
    }
  }
  return !in_string && !escaped && depth == 0 && saw_value;
}

std::filesystem::path ResolveBinDir(const Options &options) {
  if (!options.bin_dir.empty())
    return options.bin_dir;
  const fenv::LocateResult located = fenv::LocateDotaBinDir();
  if (options.verbose) {
    for (const std::string &step : located.tried) {
      std::fprintf(stderr, "  locate: %s\n", step.c_str());
    }
  }
  return located.bin_dir;
}

fenv::ProbeOptions MakeProbeOptions(const Options &options) {
  fenv::ProbeOptions probe;
  probe.only_modules = options.modules;
  probe.scan_embedded_strings = !options.no_strings;
  return probe;
}

void PrintProbeSummary(const fenv::ProbeReport &report) {
  std::fprintf(
      stderr,
      "fenv-schema: %u/%u module(s) parsed, %d export(s), %d interface(s), "
      "%d failure(s)\n",
      report.modules_probed, report.dll_files_found,
      static_cast<int>(report.ir.exports.size()),
      static_cast<int>(report.ir.interfaces.size()),
      static_cast<int>(report.failures.size()));
}

int RunScan(const Options &options) {
  const std::filesystem::path bin_dir = ResolveBinDir(options);
  if (bin_dir.empty()) {
    std::fprintf(stderr,
                 "fenv-schema: could not locate the Dota 2 bin directory.\n"
                 "Pass --bin-dir <dir> or set FENTANYL_DOTA2_BIN_DIR.\n");
    return 1;
  }

  const fenv::ProbeReport report =
      fenv::ProbeDirectory(bin_dir, MakeProbeOptions(options));
  if (report.fatal) {
    std::fprintf(stderr, "fenv-schema: %s\n", report.fatal_error.c_str());
    return 1;
  }
  if (!options.quiet) {
    for (const fenv::ProbeFailure &failure : report.failures) {
      std::fprintf(stderr, "  skipped %s: %s\n", failure.module.c_str(),
                   failure.error.c_str());
    }
  }

  const std::string json = fenv::Serialize(report.ir, !options.compact);
  if (options.out_path.empty()) {
    std::fwrite(json.data(), 1, json.size(), stdout);
  } else {
    std::string error;
    if (!WriteTextFile(options.out_path, json, error)) {
      std::fprintf(stderr, "fenv-schema: %s\n", error.c_str());
      return 1;
    }
  }
  if (!options.quiet) {
    PrintProbeSummary(report);
    if (!options.out_path.empty()) {
      std::fprintf(stderr, "fenv-schema: wrote %s (%d bytes)\n",
                   Utf8FromPath(options.out_path).c_str(),
                   static_cast<int>(json.size()));
    }
  }
  return 0;
}

struct Checker {
  int passed = 0;
  int failed = 0;

  void Check(bool ok, const std::string &what,
             const std::string &detail = std::string()) {
    std::string line = std::string(ok ? "[PASS] " : "[FAIL] ") + what;
    if (!detail.empty())
      line += " (" + detail + ")";
    std::printf("%s\n", line.c_str());
    if (ok) {
      ++passed;
    } else {
      ++failed;
    }
  }

  int ExitCode() const { return failed == 0 ? 0 : 1; }
};

const fenv::ModuleIR *FindModule(const fenv::DumpIR &ir,
                                 const std::string &name) {
  for (const fenv::ModuleIR &module : ir.modules) {
    if (module.name == name)
      return &module;
  }
  return nullptr;
}

bool HasExport(const fenv::DumpIR &ir, const std::string &module,
               const std::string &name) {
  for (const fenv::ExportIR &entry : ir.exports) {
    if (entry.module == module && entry.name == name)
      return true;
  }
  return false;
}

bool HasInterface(const fenv::DumpIR &ir, const std::string &module,
                  const std::string &name) {
  for (const fenv::InterfaceIR &entry : ir.interfaces) {
    if (entry.module == module && entry.name == name)
      return true;
  }
  return false;
}

// Every export/interface must be attributed to a module that exists in
// `modules`, and the per-module counters must agree with the flat collections.
bool ProbeConsistent(const fenv::DumpIR &source, std::string &detail) {
  fenv::DumpIR ir = source;
  fenv::Canonicalize(ir);
  for (const fenv::ExportIR &entry : ir.exports) {
    if (FindModule(ir, entry.module) == nullptr) {
      detail = "export without module: " + entry.module + "!" + entry.name;
      return false;
    }
  }
  for (const fenv::InterfaceIR &entry : ir.interfaces) {
    if (FindModule(ir, entry.module) == nullptr) {
      detail = "interface without module: " + entry.module + "!" + entry.name;
      return false;
    }
  }
  for (const fenv::ModuleIR &module : ir.modules) {
    std::uint32_t exports = 0;
    std::uint32_t interfaces = 0;
    for (const fenv::ExportIR &entry : ir.exports) {
      if (entry.module == module.name)
        ++exports;
    }
    for (const fenv::InterfaceIR &entry : ir.interfaces) {
      if (entry.module == module.name)
        ++interfaces;
    }
    if (exports != module.export_count ||
        interfaces != module.interface_count) {
      detail = "counter mismatch for " + module.name;
      return false;
    }
  }
  if (ir.meta.module_count != ir.modules.size() ||
      ir.meta.export_count != ir.exports.size() ||
      ir.meta.interface_count != ir.interfaces.size()) {
    detail = "meta counters do not match the collections";
    return false;
  }
  return true;
}

int RunSelfTest(const Options &options) {
  Checker checker;

  const std::filesystem::path bin_dir = ResolveBinDir(options);
  checker.Check(!bin_dir.empty(), "game bin directory located",
                Utf8FromPath(bin_dir));
  if (bin_dir.empty()) {
    std::fprintf(
        stderr,
        "fenv-schema: pass --bin-dir <dir> or set FENTANYL_DOTA2_BIN_DIR.\n");
    return 1;
  }

  const std::string kSchemaDll = "schemasystem.dll";
  const std::string kLocalizeDll = "localize.dll";
  checker.Check(ExistsNoThrow(bin_dir / L"schemasystem.dll"),
                "schemasystem.dll present");
  checker.Check(ExistsNoThrow(bin_dir / L"localize.dll"),
                "localize.dll present");
  if (checker.failed != 0)
    return checker.ExitCode();

  fenv::ProbeOptions probe = MakeProbeOptions(options);
  probe.only_modules = {kSchemaDll, kLocalizeDll};

  const fenv::ProbeReport first = fenv::ProbeDirectory(bin_dir, probe);
  checker.Check(!first.fatal, "probe completed", first.fatal_error);
  if (first.fatal)
    return checker.ExitCode();
  checker.Check(first.failures.empty(), "no module parse failures",
                first.failures.empty() ? "" : first.failures.front().error);
  checker.Check(first.modules_probed == 2, "two modules parsed",
                std::to_string(first.modules_probed));

  // ---- PE headers -------------------------------------------------------
  for (const std::string &name : {kSchemaDll, kLocalizeDll}) {
    const fenv::ModuleIR *module = FindModule(first.ir, name);
    checker.Check(module != nullptr, "module in IR: " + name);
    if (module == nullptr)
      continue;
    checker.Check(module->arch == fenv::PeArch::X64, name + " is PE32+ (x64)",
                  fenv::ToString(module->arch));
    checker.Check(module->size_of_image > 0, name + " SizeOfImage read",
                  std::to_string(module->size_of_image));
    checker.Check(module->file_size > 0, name + " file size read",
                  std::to_string(module->file_size));
    checker.Check(module->export_count > 0, name + " export table non-empty",
                  std::to_string(module->export_count));
    if (options.verbose) {
      std::printf(
          "       %s: timestamp=0x%08X size_of_image=0x%X checksum=0x%08X "
          "exports=%u interfaces=%u\n",
          name.c_str(), module->pe_timestamp, module->size_of_image,
          module->checksum, module->export_count, module->interface_count);
    }
  }

  // ---- exports ----------------------------------------------------------
  checker.Check(HasExport(first.ir, kSchemaDll, "CreateInterface"),
                "schemasystem.dll exports CreateInterface");
  checker.Check(HasExport(first.ir, kSchemaDll, "InstallSchemaBindings"),
                "schemasystem.dll exports InstallSchemaBindings");
  checker.Check(HasExport(first.ir, kLocalizeDll, "Localize_Create"),
                "localize.dll exports Localize_Create");

  // ---- interfaces -------------------------------------------------------
  if (probe.scan_embedded_strings) {
    checker.Check(HasInterface(first.ir, kSchemaDll, "SchemaSystem_001"),
                  "schemasystem.dll declares SchemaSystem_001");
    checker.Check(HasInterface(first.ir, kLocalizeDll, "Localize_001"),
                  "localize.dll declares Localize_001");
    checker.Check(HasInterface(first.ir, kSchemaDll, "InputSystemVersion001"),
                  "schemasystem.dll declares an *Version001 interface");

    const fenv::ModuleIR *schema = FindModule(first.ir, kSchemaDll);
    const fenv::ModuleIR *localize = FindModule(first.ir, kLocalizeDll);
    checker.Check(schema != nullptr && schema->interface_count >= 20,
                  "schemasystem.dll interface set is populated",
                  schema ? std::to_string(schema->interface_count) : "n/a");
    checker.Check(localize != nullptr && localize->interface_count >= 20,
                  "localize.dll interface set is populated",
                  localize ? std::to_string(localize->interface_count) : "n/a");
  }

  // ---- pattern predicates ----------------------------------------------
  checker.Check(fenv::IsInterfaceSuffixName("SchemaSystem_001"),
                "suffix pattern accepts SchemaSystem_001");
  checker.Check(!fenv::IsInterfaceSuffixName("ends_with_000"),
                "suffix pattern rejects lowercase look-alikes");
  checker.Check(!fenv::IsInterfaceSuffixName("SchemaSystem_01"),
                "suffix pattern requires three digits");
  checker.Check(fenv::IsInterfaceVersionWordName("InputSystemVersion001"),
                "version-word pattern accepts InputSystemVersion001");
  checker.Check(!fenv::IsInterfaceVersionWordName("Version"),
                "version-word pattern rejects a bare marker");

  // ---- determinism ------------------------------------------------------
  const fenv::ProbeReport second = fenv::ProbeDirectory(bin_dir, probe);
  const std::string pretty_first = fenv::Serialize(first.ir, true);
  const std::string pretty_second = fenv::Serialize(second.ir, true);
  const std::string compact_first = fenv::Serialize(first.ir, false);
  const std::string compact_second = fenv::Serialize(second.ir, false);
  checker.Check(pretty_first == pretty_second, "pretty output is deterministic",
                std::to_string(pretty_first.size()) + " bytes");
  checker.Check(compact_first == compact_second,
                "compact output is deterministic",
                std::to_string(compact_first.size()) + " bytes");
  checker.Check(fenv::Serialize(first.ir, true) == pretty_first,
                "serializer is idempotent");

  // ---- structure --------------------------------------------------------
  checker.Check(JsonWellFormed(pretty_first),
                "JSON is structurally well formed");
  checker.Check(pretty_first.size() > 2 && pretty_first.front() == '{' &&
                    pretty_first.compare(pretty_first.size() - 2, 2, "}\n") ==
                        0,
                "JSON document boundaries are '{' ... '}\\n'");
  std::string detail;
  checker.Check(ProbeConsistent(first.ir, detail),
                "IR counters and attribution agree", detail);
  checker.Check(first.ir.classes.empty() && first.ir.fields.empty() &&
                    first.ir.statics.empty() && first.ir.enums.empty() &&
                    first.ir.rtti_classes.empty() && first.ir.netprops.empty(),
                "offline probe leaves the live schema collections empty");
  checker.Check(pretty_first.find("\"classes\": []") != std::string::npos &&
                    pretty_first.find("\"statics\": []") != std::string::npos &&
                    pretty_first.find("\"rtti_classes\": []") !=
                        std::string::npos,
                "empty live collections are serialized as []");

  // ---- full directory pass ---------------------------------------------
  fenv::ProbeOptions full = MakeProbeOptions(options);
  const fenv::ProbeReport everything = fenv::ProbeDirectory(bin_dir, full);
  checker.Check(!everything.fatal, "full bin directory scanned",
                everything.fatal_error);
  checker.Check(everything.failures.empty(), "every *.dll parsed as a PE image",
                everything.failures.empty()
                    ? std::to_string(everything.modules_probed) + " modules"
                    : everything.failures.front().module + ": " +
                          everything.failures.front().error);
  std::string full_detail;
  checker.Check(ProbeConsistent(everything.ir, full_detail),
                "full scan IR invariants", full_detail);
  if (options.verbose) {
    for (const fenv::ProbeFailure &failure : everything.failures) {
      std::printf("       skipped %s: %s\n", failure.module.c_str(),
                  failure.error.c_str());
    }
  }

  // ---- no execution -----------------------------------------------------
  checker.Check(::GetModuleHandleW(L"schemasystem.dll") == nullptr,
                "schemasystem.dll was never loaded into this process");
  checker.Check(::GetModuleHandleW(L"localize.dll") == nullptr,
                "localize.dll was never loaded into this process");

  if (!options.out_path.empty()) {
    std::string error;
    checker.Check(WriteTextFile(options.out_path, pretty_first, error),
                  "self-test IR written", Utf8FromPath(options.out_path));
    if (!error.empty())
      std::fprintf(stderr, "fenv-schema: %s\n", error.c_str());
  }

  std::printf("\n%d check(s) passed, %d failed\n", checker.passed,
              checker.failed);
  return checker.ExitCode();
}

int RunLocate(const Options &options) {
  const fenv::LocateResult located = fenv::LocateDotaBinDir();
  for (const std::string &step : located.tried) {
    std::fprintf(stderr, "  %s\n", step.c_str());
  }
  if (located.bin_dir.empty()) {
    std::fprintf(stderr, "fenv-schema: Dota 2 bin directory not found\n");
    return 1;
  }
  std::printf("%s\n", Utf8FromPath(located.bin_dir).c_str());
  (void)options;
  return 0;
}

} // namespace

int main() {
  int argc = 0;
  LPWSTR *argv = ::CommandLineToArgvW(::GetCommandLineW(), &argc);
  if (argv == nullptr) {
    std::fprintf(stderr, "fenv-schema: cannot read the command line\n");
    return 2;
  }

  std::vector<std::wstring> args;
  args.reserve(static_cast<std::size_t>(argc));
  for (int i = 0; i < argc; ++i) {
    args.emplace_back(argv[i]);
  }
  ::LocalFree(argv);

  Options options;
  std::string error;
  if (!ParseArgs(args, options, error)) {
    std::fprintf(stderr, "fenv-schema: %s\n\n", error.c_str());
    PrintUsage();
    return 2;
  }

  int exit_code = 0;
  if (options.command == "help") {
    PrintUsage();
  } else if (options.command == "version") {
    std::printf("fenv-schema %s (IR format %d)\n", fenv::kToolVersion,
                fenv::kIrFormatVersion);
  } else if (options.command == "locate") {
    exit_code = RunLocate(options);
  } else if (options.command == "self-test") {
    exit_code = RunSelfTest(options);
  } else if (options.command == "scan") {
    exit_code = RunScan(options);
  } else {
    std::fprintf(stderr, "fenv-schema: unknown command '%s'\n\n",
                 options.command.c_str());
    PrintUsage();
    exit_code = 2;
  }
  return exit_code;
}
