/**
 * fenv-schema - CLI entry point
 *
 * Commands:
 *   scan       IR for every *.dll in the game bin directory (default)
 *   self-test  end-to-end checks against schemasystem.dll / localize.dll
 *   locate     print the auto-detected bin directory
 *   disasm     offline x64 decode/emulate at a module RVA
 *   dump       manual-map the live worker into the game client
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
#include "injector.hpp"
#include "ir_json.hpp"
#include "module_probe.hpp"
#include "pe_exports.hpp"
#include "x86_decode.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

namespace {

// Upper bound for --timeout/--wait. The wait loops multiply seconds by ten
// (100 ms polls), so the value is capped before any multiplication to keep the
// poll count inside a signed 32-bit range and to bound the CLI's wall clock.
constexpr int kMaxWaitSeconds = 24 * 60 * 60;
constexpr int kMaxDisasmInstructions = 4096;

struct Options {
  std::string command = "scan";
  std::filesystem::path bin_dir;
  std::filesystem::path out_path;
  std::vector<std::string> modules;
  bool compact = false;
  bool no_strings = false;
  bool quiet = false;
  bool verbose = false;

  // disasm (offline bddisasm/bdshemu)
  bool has_rva = false;
  std::uint32_t rva = 0;
  int count = 10;
  int emulate = 0;

  // dump (manual-map live worker)
  std::filesystem::path worker_path;
  std::wstring process_name = L"dota2.exe";
  int timeout_sec = 120;
  int wait_sec = 0;
  bool dry_run = false;
  bool dump_self_test = false;
  bool self_inject = false;
  bool unmap = false;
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

std::wstring WideFromUtf8(const std::string &text) {
  if (text.empty())
    return {};
  const int needed = ::MultiByteToWideChar(CP_UTF8, 0, text.data(),
                                           static_cast<int>(text.size()),
                                           nullptr, 0);
  if (needed <= 0)
    return {};
  std::wstring out(static_cast<std::size_t>(needed), L'\0');
  ::MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), needed);
  return out;
}

std::string Utf8FromPath(const std::filesystem::path &path) {
  return Utf8FromWide(path.wstring());
}

void PrintUsage() {
  std::printf(
      "fenv-schema %s - Source 2 IR dump (offline PE probe + live worker)\n"
      "\n"
      "Usage:\n"
      "  fenv-schema scan       [--bin-dir <dir>] [--module <name.dll>]...\n"
      "                         [--out <file>] [--compact] [--no-strings] "
      "[--verbose]\n"
      "  fenv-schema self-test  [--bin-dir <dir>] [--out <file>] "
      "[--no-strings] [--verbose]\n"
      "  fenv-schema locate\n"
      "  fenv-schema dump       [--process <exe>] [--worker <dll>]\n"
      "                         [--timeout <sec>] [--wait <sec>] [--out "
      "<file>]\n"
      "                         [--dry-run] [--self-test] [--self-inject] "
      "[--unmap] [--verbose]\n"
      "  fenv-schema disasm     --module <name.dll> --rva <hex|dec>\n"
      "                         [--count <n>] [--emulate <n>] "
      "[--bin-dir <dir>]\n"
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
      "disasm decodes x64 instructions at a module RVA from the file bytes "
      "(bddisasm)\n"
      "and optionally emulates them offline (bdshemu). It never loads the DLL; "
      "the\n"
      "formatter gets module-relative RVAs, matching the IDA contracts.\n"
      "\n"
      "dump manual-maps fenv-schema-worker.dll into the running Dota 2 "
      "client,\n"
      "waits for %%TEMP%%\\fenv-ir.json + %%TEMP%%\\fenv-schema-done, "
      "validates "
      "the\n"
      "live IR and reports the schema counts. --dry-run validates the worker "
      "DLL\n"
      "path and PE headers without touching any process. dump --self-test runs "
      "the\n"
      "host-side injector checks (PE validation, malformed variants, "
      "shellcode\n"
      "position independence). dump --self-inject maps the worker into "
      "fenv-schema\n"
      "itself; the expected marker is 'error: SchemaSystem_001 not found', "
      "which\n"
      "proves the relocation/import/DllMain path on any machine. --unmap asks "
      "for\n"
      "a best-effort remote release instead of leaving the manual map in the "
      "game.\n"
      "\n"
      "The bin directory is resolved from --bin-dir, then "
      "$FENTANYL_DOTA2_BIN_DIR,\n"
      "then the Steam registry and libraryfolders.vdf. The worker DLL is "
      "resolved\n"
      "from --worker, then $FENV_SCHEMA_WORKER, then the fenv-schema "
      "directory, "
      "then\n"
      "the CMake build output directory.\n",
      fenv::kToolVersion);
}

bool ParseInt(const std::wstring &text, int &value) {
  if (text.empty())
    return false;
  wchar_t *end = nullptr;
  const long parsed = std::wcstol(text.c_str(), &end, 10);
  if (end == text.c_str() || *end != L'\0' || parsed < 0 ||
      parsed > 0x7FFFFFFFL) {
    return false;
  }
  value = static_cast<int>(parsed);
  return true;
}

bool ParseArgs(const std::vector<std::wstring> &argv, Options &options,
               std::string &error) {
  for (std::size_t i = 1; i < argv.size(); ++i) {
    const std::wstring &arg = argv[i];
    if (arg == L"scan" || arg == L"self-test" || arg == L"locate" ||
        arg == L"dump" || arg == L"disasm") {
      options.command = Utf8FromWide(arg);
      continue;
    }
    if (arg == L"--self-test") {
      options.dump_self_test = true;
      if (options.command != "dump") {
        options.command = "self-test";
      }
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
    if (arg == L"--bin-dir" || arg == L"--out" || arg == L"--module" ||
        arg == L"--worker" || arg == L"--process" || arg == L"--timeout" ||
        arg == L"--wait" || arg == L"--rva" || arg == L"--count" ||
        arg == L"--emulate") {
      if (i + 1 >= argv.size()) {
        error = "missing value for " + Utf8FromWide(arg);
        return false;
      }
      const std::wstring &value = argv[++i];
      if (arg == L"--bin-dir") {
        options.bin_dir = std::filesystem::path(value);
      } else if (arg == L"--out") {
        options.out_path = std::filesystem::path(value);
      } else if (arg == L"--module") {
        options.modules.push_back(Utf8FromWide(value));
      } else if (arg == L"--worker") {
        options.worker_path = std::filesystem::path(value);
      } else if (arg == L"--process") {
        options.process_name = value;
      } else if (arg == L"--rva") {
        wchar_t *end = nullptr;
        const unsigned long long parsed = std::wcstoull(value.c_str(), &end, 0);
        if (value.empty() || end == value.c_str() || *end != L'\0' ||
            parsed > 0xFFFFFFFFull) {
          error = "invalid value for --rva (expected 0x... or decimal RVA)";
          return false;
        }
        options.has_rva = true;
        options.rva = static_cast<std::uint32_t>(parsed);
      } else if (arg == L"--count" || arg == L"--emulate") {
        int parsed = 0;
        if (!ParseInt(value, parsed) || parsed < 1 ||
            parsed > kMaxDisasmInstructions) {
          error = "invalid integer for " + Utf8FromWide(arg) +
                  " (expected 1.." + std::to_string(kMaxDisasmInstructions) +
                  ")";
          return false;
        }
        if (arg == L"--count") {
          options.count = parsed;
        } else {
          options.emulate = parsed;
        }
      } else {
        int parsed = 0;
        if (!ParseInt(value, parsed) || parsed < 0 ||
            parsed > kMaxWaitSeconds) {
          error = "invalid integer for " + Utf8FromWide(arg) +
                  " (expected 0.." + std::to_string(kMaxWaitSeconds) + ")";
          return false;
        }
        if (arg == L"--timeout") {
          options.timeout_sec = parsed;
        } else {
          options.wait_sec = parsed;
        }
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
    if (arg == L"--dry-run") {
      options.dry_run = true;
      continue;
    }
    if (arg == L"--self-inject") {
      options.self_inject = true;
      continue;
    }
    if (arg == L"--unmap") {
      options.unmap = true;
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

// Reads a whole file as bytes. Returns false with `error` on I/O failure.
bool ReadTextFile(const std::filesystem::path &path, std::string &out,
                  std::string &error) {
  out.clear();
  std::ifstream stream(path, std::ios::binary);
  if (!stream) {
    error = "cannot open " + Utf8FromPath(path) + " for reading";
    return false;
  }
  stream.seekg(0, std::ios::end);
  const std::streamoff size = stream.tellg();
  if (size < 0) {
    error = "cannot size " + Utf8FromPath(path);
    return false;
  }
  stream.seekg(0, std::ios::beg);
  out.resize(static_cast<std::size_t>(size));
  if (size > 0) {
    stream.read(out.data(), static_cast<std::streamsize>(size));
    if (!stream) {
      out.clear();
      error = "short read from " + Utf8FromPath(path);
      return false;
    }
  }
  return true;
}

// Number of 100 ms polls for a timeout in seconds. The clamp keeps the product
// inside a signed 32-bit range for any int input (signed overflow is UB), and
// WaitForFile/wait loops use the 64-bit result directly.
long long PollCount(int timeout_sec) {
  const long long seconds =
      std::min<long long>(std::max(timeout_sec, 0), kMaxWaitSeconds);
  return seconds * 10;
}

// Polls for a marker file; returns true as soon as it exists.
bool WaitForFile(const std::filesystem::path &path, int timeout_sec) {
  const long long polls = PollCount(timeout_sec);
  for (long long i = 0; i < polls; ++i) {
    if (ExistsNoThrow(path))
      return true;
    ::Sleep(100);
  }
  return ExistsNoThrow(path);
}

bool StartsWithError(const std::string &text) {
  return text.compare(0, 6, "error:") == 0 || text.compare(0, 5, "error") == 0;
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

// Offline disassembly/emulation of one function window (bddisasm + bdshemu).
// Reads the DLL as bytes only; never loads it or touches game memory.
int RunDisasm(const Options &options) {
  if (options.modules.size() != 1) {
    std::fprintf(
        stderr,
        "fenv-schema: disasm requires exactly one --module <name.dll>\n");
    return 2;
  }
  if (!options.has_rva) {
    std::fprintf(stderr, "fenv-schema: disasm requires --rva <hex|dec>\n");
    return 2;
  }
  const std::filesystem::path bin_dir = ResolveBinDir(options);
  if (bin_dir.empty()) {
    std::fprintf(stderr,
                 "fenv-schema: could not locate the Dota 2 bin directory.\n"
                 "Pass --bin-dir <dir> or set FENTANYL_DOTA2_BIN_DIR.\n");
    return 1;
  }
  const std::filesystem::path module_path =
      bin_dir / WideFromUtf8(options.modules.front());
  std::vector<std::byte> image;
  std::string error;
  if (!fenv::LoadFile(module_path, image, error)) {
    std::fprintf(stderr, "fenv-schema: %s: %s\n",
                 Utf8FromPath(module_path).c_str(), error.c_str());
    return 1;
  }
  fenv::PeExports pe;
  if (!fenv::ParsePeExports(image, options.modules.front(), pe, error)) {
    std::fprintf(stderr, "fenv-schema: %s: %s\n",
                 Utf8FromPath(module_path).c_str(), error.c_str());
    return 1;
  }
  if (pe.arch != fenv::PeArch::X64) {
    std::fprintf(stderr, "fenv-schema: %s is not PE32+ (x64)\n",
                 options.modules.front().c_str());
    return 1;
  }
  fenv::PeRvaSpan span;
  if (!fenv::MapRvaToFileSpan(pe, options.rva, span)) {
    std::fprintf(stderr,
                 "fenv-schema: RVA 0x%X is not backed by file bytes in %s\n",
                 options.rva, options.modules.front().c_str());
    return 1;
  }

  const int want = std::max(options.count, options.emulate);
  std::size_t window = static_cast<std::size_t>(std::min<std::uint64_t>(
      span.size, static_cast<std::uint64_t>(want) * 15u + 16u));
  if (window > 64u * 1024u)
    window = 64u * 1024u;
  const std::uint8_t *code = reinterpret_cast<const std::uint8_t *>(
      image.data() + static_cast<std::size_t>(span.offset));

  std::vector<fenv::DecodedInstruction> instructions;
  if (!fenv::DecodeInstructions(code, window, options.rva,
                                static_cast<std::size_t>(options.count),
                                instructions, error)) {
    std::fprintf(stderr, "fenv-schema: disasm at 0x%X: %s\n", options.rva,
                 error.c_str());
    return 1;
  }
  for (const fenv::DecodedInstruction &ins : instructions) {
    std::printf("0x%08llX  %-32s  %s\n",
                static_cast<unsigned long long>(ins.rva), ins.bytes.c_str(),
                ins.text.c_str());
  }
  if (options.emulate > 0) {
    const fenv::EmulationResult em = fenv::EmulateInstructions(
        code, window, options.rva, static_cast<std::uint32_t>(options.emulate));
    std::printf("emulation: status=%s(0x%X) ok=%d instructions=%u "
                "rax=0x%llX rip=0x%llX\n",
                em.status_name.c_str(), em.status, em.ok ? 1 : 0,
                em.instructions, static_cast<unsigned long long>(em.rax),
                static_cast<unsigned long long>(em.rip));
    if (!em.ok) {
      if (!em.error.empty())
        std::fprintf(stderr, "fenv-schema: %s\n", em.error.c_str());
      return 1;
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
  checker.Check(fenv::JsonWellFormed(pretty_first),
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

std::string OneLine(const std::string &text) {
  std::string out = text;
  while (!out.empty() && (out.back() == '\n' || out.back() == '\r' ||
                          out.back() == ' ' || out.back() == '\t')) {
    out.pop_back();
  }
  return out;
}

// Replaces the first occurrence of `from`; returns false when it is absent
// (self-test mutations must fail loudly instead of throwing).
bool ReplaceOnce(std::string &text, const char *from, const char *to) {
  const std::size_t position = text.find(from);
  if (position == std::string::npos)
    return false;
  text.replace(position, std::strlen(from), to);
  return true;
}

void PrintWorkerImage(const fenv::inject::PeImage &image, bool verbose) {
  std::printf("worker: %s\n", Utf8FromPath(image.path).c_str());
  std::printf("  PE32+ x64, file=%llu bytes, SizeOfImage=0x%X, "
              "SizeOfHeaders=0x%X\n",
              static_cast<unsigned long long>(image.bytes.size()),
              image.size_of_image, image.size_of_headers);
  std::printf("  image base=0x%llX, entry RVA=0x%X, sections=%u\n",
              static_cast<unsigned long long>(image.preferred_base),
              image.entry_point_rva,
              static_cast<unsigned>(image.sections.size()));
  std::printf("  reloc=0x%X/%u, imports=0x%X/%u, pdata=0x%X/%u, tls=0x%X/%u\n",
              image.relocations.rva, image.relocations.size, image.imports.rva,
              image.imports.size, image.exceptions.rva, image.exceptions.size,
              image.tls.rva, image.tls.size);
  if (verbose) {
    for (const fenv::inject::PeSection &section : image.sections) {
      std::printf("    %-8s va=0x%08X vsize=0x%08X raw=0x%08X/0x%08X\n",
                  section.name.c_str(), section.virtual_address,
                  section.virtual_size, section.raw_offset, section.raw_size);
    }
  }
}

int RunInjectorSelfTest(const Options &options) {
  Checker checker;
  const fenv::inject::WorkerLocation location =
      fenv::inject::ResolveWorkerDll(options.worker_path);
  checker.Check(!location.path.empty(), "worker DLL located",
                Utf8FromPath(location.path));
  if (location.path.empty()) {
    for (const std::string &tried : location.tried) {
      std::printf("       tried %s\n", tried.c_str());
    }
  } else {
    for (const fenv::inject::SelfTestCheck &check :
         fenv::inject::SelfTest(location.path)) {
      checker.Check(check.ok, check.name, check.detail);
    }
  }

  // IR validation is what turns a worker-written file into an accepted dump, so
  // exercise the accept and reject paths on synthetic documents.
  {
    const std::string live_ir =
        "{\"meta\":{\"tool\":\"fenv-schema\",\"tool_version\":\"0.1.0\","
        "\"format_version\":1,\"mode\":\"live\",\"scan_root\":\"\","
        "\"module_count\":3,\"export_count\":0,\"interface_count\":0,"
        "\"schema_class_count\":7,\"schema_field_count\":9,"
        "\"schema_static_field_count\":0,\"schema_enum_count\":0,"
        "\"schema_enumerator_count\":0,\"rtti_class_count\":0},"
        "\"modules\":[],\"exports\":[],\"interfaces\":[],\"classes\":[],"
        "\"fields\":[],\"statics\":[],\"enums\":[],\"rtti_classes\":[],"
        "\"netprops\":[]}\n";

    fenv::IrDocumentInfo info;
    std::string why;
    const bool accepted = fenv::ValidateIrDocument(live_ir, info, why);
    checker.Check(accepted && info.format_version == fenv::kIrFormatVersion &&
                      info.mode == "live" && info.module_count == 3 &&
                      info.schema_class_count == 7,
                  "live IR validator accepts a worker-shaped document", why);

    std::string static_ir = live_ir;
    const bool patched_static =
        ReplaceOnce(static_ir, "\"mode\":\"live\"", "\"mode\":\"static\"");
    checker.Check(patched_static &&
                      !fenv::ValidateIrDocument(static_ir, info, why),
                  "live IR validator rejects offline probe output", why);

    std::string missing_key = live_ir;
    const bool patched_key =
        ReplaceOnce(missing_key, "\"fields\":[]", "\"fieldz\":[]");
    checker.Check(patched_key &&
                      !fenv::ValidateIrDocument(missing_key, info, why),
                  "live IR validator rejects a missing top-level key", why);

    const std::string truncated = live_ir.substr(0, live_ir.size() / 2);
    checker.Check(!fenv::ValidateIrDocument(truncated, info, why),
                  "live IR validator rejects truncated JSON", why);
  }

  // Interface-name predicates: the underscore suffix accepts the shortest real
  // form ("X_001"), and the Version marker must not underflow its digit check
  // when it terminates the name.
  checker.Check(fenv::IsInterfaceSuffixName("X_001"),
                "suffix pattern accepts the shortest interface name");
  checker.Check(!fenv::IsInterfaceSuffixName("_001"),
                "suffix pattern still requires a prefix");
  checker.Check(!fenv::IsInterfaceSuffixName("X_001x"),
                "suffix pattern requires a trailing digit run");
  checker.Check(!fenv::IsInterfaceVersionWordName("AVersion"),
                "version-word pattern rejects a marker without digits");
  checker.Check(fenv::IsInterfaceVersionWordName("XVersion001"),
                "version-word pattern accepts XVersion001");

  // --timeout/--wait handling: values are bounded at parse time and the poll
  // count saturates, so `seconds * 10` can never overflow a signed int.
  {
    Options parsed;
    std::string parse_error;
    checker.Check(
        ParseArgs({L"fenv-schema", L"dump", L"--timeout", L"3600", L"--wait",
                   L"0", L"--unmap"},
                  parsed, parse_error) &&
            parsed.timeout_sec == 3600 && parsed.wait_sec == 0 && parsed.unmap,
        "dump parse accepts bounded --timeout/--wait and --unmap", parse_error);
    parse_error.clear();
    checker.Check(
        !ParseArgs({L"fenv-schema", L"dump", L"--timeout", L"2147483647"},
                   parsed, parse_error),
        "dump rejects an oversized --timeout", parse_error);
    parse_error.clear();
    checker.Check(!ParseArgs({L"fenv-schema", L"dump", L"--wait", L"-1"},
                             parsed, parse_error),
                  "dump rejects a negative --wait", parse_error);
    checker.Check(PollCount(0x7FFFFFFF) ==
                          static_cast<long long>(kMaxWaitSeconds) * 10 &&
                      PollCount(-5) == 0 &&
                      PollCount(kMaxWaitSeconds) ==
                          static_cast<long long>(kMaxWaitSeconds) * 10,
                  "poll count saturates instead of overflowing");

    // A missing marker yields false without an overflowed poll loop.
    const std::filesystem::path missing =
        fenv::inject::TempPath(L"fenv-schema-self-test-no-such-marker");
    checker.Check(!missing.empty() && !WaitForFile(missing, 0),
                  "WaitForFile reports a missing marker without polling");
  }
  std::printf("\n%d check(s) passed, %d failed\n", checker.passed,
              checker.failed);
  return checker.ExitCode();
}

// Maps the worker into fenv-schema itself. schemasystem.dll is not loaded here,
// so the worker must stop at its SchemaSystem probe and write
// "error: SchemaSystem_001 not found"; reaching that marker proves the whole
// relocation/import/SEH/DllMain path without touching the game.
int RunSelfInject(const Options &options, const fenv::inject::PeImage &image,
                  const std::filesystem::path &done_path,
                  const std::filesystem::path &log_path) {
  Checker checker;
  const DWORD own_pid = ::GetCurrentProcessId();

  ::DeleteFileW(done_path.c_str());
  std::vector<std::string> log;
  fenv::inject::InjectOptions inject_options;
  inject_options.log = &log;
  const fenv::inject::InjectResult injected =
      fenv::inject::Inject(own_pid, image, inject_options);
  for (const std::string &line : log) {
    std::printf("       %s\n", line.c_str());
  }
  checker.Check(injected.ok, "worker mapped into fenv-schema itself",
                injected.error);
  if (!injected.ok)
    return checker.ExitCode();

  checker.Check(WaitForFile(done_path, 25),
                "worker signalled completion from the mapped image");
  std::string marker;
  std::string error;
  if (ReadTextFile(done_path, marker, error)) {
    checker.Check(marker.rfind("error: SchemaSystem_001 not found", 0) == 0,
                  "mapped worker ran its SchemaSystem probe", OneLine(marker));
  } else {
    checker.Check(false, "completion marker is readable", error);
  }
  checker.Check(ExistsNoThrow(log_path), "worker log was written",
                Utf8FromPath(log_path));

  std::string release_error;
  const bool released = fenv::inject::ReleaseRemoteImage(
      own_pid, injected.image_base, image, injected.seh_registered, 500,
      release_error);
  checker.Check(released, "manual-mapped image released", release_error);
  ::DeleteFileW(done_path.c_str());
  (void)options;

  std::printf("\n%d check(s) passed, %d failed\n", checker.passed,
              checker.failed);
  return checker.ExitCode();
}

int RunDump(const Options &options) {
  const fenv::inject::WorkerLocation location =
      fenv::inject::ResolveWorkerDll(options.worker_path);
  if (location.path.empty()) {
    std::fprintf(stderr,
                 "fenv-schema: fenv-schema-worker.dll not found.\n"
                 "Pass --worker <dll> or set FENV_SCHEMA_WORKER, or build the "
                 "worker target.\n");
    for (const std::string &tried : location.tried) {
      std::fprintf(stderr, "  tried %s\n", tried.c_str());
    }
    return 1;
  }

  fenv::inject::PeImage image;
  std::string error;
  if (!fenv::inject::LoadPeImage(location.path, image, error) ||
      !fenv::inject::ValidatePeImage(image, error)) {
    std::fprintf(stderr, "fenv-schema: %s\n", error.c_str());
    return 1;
  }

  if (options.dump_self_test)
    return RunInjectorSelfTest(options);

  const std::filesystem::path ir_path = fenv::inject::TempPath(L"fenv-ir.json");
  const std::filesystem::path done_path =
      fenv::inject::TempPath(L"fenv-schema-done");
  const std::filesystem::path log_path =
      fenv::inject::TempPath(L"fenv-schema-worker.log");
  if (ir_path.empty() || done_path.empty() || log_path.empty()) {
    std::fprintf(stderr,
                 "fenv-schema: cannot resolve the %%TEMP%% directory\n");
    return 1;
  }

  if (options.dry_run) {
    PrintWorkerImage(image, options.verbose);
    std::printf("process: %s\n", Utf8FromWide(options.process_name).c_str());
    const DWORD pid = fenv::inject::FindProcess(options.process_name);
    if (pid != 0) {
      std::printf("  running, pid %lu\n", static_cast<unsigned long>(pid));
    } else {
      std::printf("  not running (dry run does not wait)\n");
    }
    std::printf("  elevated: %s\n",
                fenv::inject::IsProcessElevated() ? "yes" : "no");
    std::printf("artifacts: %s, %s\n", Utf8FromPath(ir_path).c_str(),
                Utf8FromPath(done_path).c_str());
    std::printf("dry run: PE validation passed; nothing was injected\n");
    return 0;
  }

  if (options.self_inject)
    return RunSelfInject(options, image, done_path, log_path);

  const int timeout_sec = options.timeout_sec > 0 ? options.timeout_sec : 120;

  DWORD pid = fenv::inject::FindProcess(options.process_name);
  if (pid == 0 && options.wait_sec > 0) {
    std::fprintf(stderr, "fenv-schema: waiting up to %d s for %s...\n",
                 options.wait_sec, Utf8FromWide(options.process_name).c_str());
    const long long wait_polls = PollCount(options.wait_sec);
    for (long long i = 0; i < wait_polls && pid == 0; ++i) {
      ::Sleep(100);
      pid = fenv::inject::FindProcess(options.process_name);
    }
  }
  if (pid == 0) {
    std::fprintf(stderr, "fenv-schema: %s is not running\n",
                 Utf8FromWide(options.process_name).c_str());
    return 1;
  }
  if (!fenv::inject::IsProcessElevated()) {
    std::fprintf(stderr,
                 "fenv-schema: warning: not running elevated; OpenProcess may "
                 "be denied\n");
  }

  ::DeleteFileW(done_path.c_str());
  ::DeleteFileW(ir_path.c_str());

  std::vector<std::string> log;
  fenv::inject::InjectOptions inject_options;
  inject_options.log = &log;
  const fenv::inject::InjectResult injected =
      fenv::inject::Inject(pid, image, inject_options);
  if (options.verbose) {
    for (const std::string &line : log) {
      std::fprintf(stderr, "  %s\n", line.c_str());
    }
  }
  if (!injected.ok) {
    std::fprintf(stderr, "fenv-schema: injection failed: %s\n",
                 injected.error.c_str());
    return 1;
  }
  if (!options.quiet) {
    std::fprintf(stderr,
                 "fenv-schema: worker mapped at 0x%llX (SEH %s); waiting for "
                 "%s\n",
                 static_cast<unsigned long long>(injected.image_base),
                 injected.seh_registered ? "registered" : "not registered",
                 Utf8FromPath(done_path).c_str());
  }

  // Every path that runs after the worker signalled completion still owns the
  // manual map, so --unmap must release it before the tool exits: marker
  // errors, unreadable/invalid/empty IR and output-write failures included.
  // (The timeout path is the exception: the worker may still be executing and
  // freeing live code would take the game down.)
  const auto release_worker = [&]() {
    if (!options.unmap)
      return;
    std::string release_error;
    if (fenv::inject::ReleaseRemoteImage(pid, injected.image_base, image,
                                         injected.seh_registered, 1500,
                                         release_error)) {
      if (!options.quiet)
        std::fprintf(stderr, "fenv-schema: worker image released\n");
    } else {
      std::fprintf(stderr, "fenv-schema: warning: %s\n", release_error.c_str());
    }
  };

  if (!WaitForFile(done_path, timeout_sec)) {
    std::fprintf(stderr,
                 "fenv-schema: timed out after %d s waiting for the worker "
                 "marker\n  worker log: %s\n  the manual map stays in the game "
                 "process\n",
                 timeout_sec, Utf8FromPath(log_path).c_str());
    return 1;
  }

  std::string marker;
  if (!ReadTextFile(done_path, marker, error)) {
    std::fprintf(stderr, "fenv-schema: warning: %s\n", error.c_str());
  } else if (StartsWithError(marker)) {
    std::fprintf(stderr, "fenv-schema: worker reported %s\n  worker log: %s\n",
                 OneLine(marker).c_str(), Utf8FromPath(log_path).c_str());
    release_worker();
    return 1;
  }

  std::string ir_text;
  if (!ReadTextFile(ir_path, ir_text, error)) {
    std::fprintf(stderr, "fenv-schema: %s\n  worker log: %s\n", error.c_str(),
                 Utf8FromPath(log_path).c_str());
    release_worker();
    return 1;
  }

  fenv::IrDocumentInfo info;
  std::string ir_error;
  if (!fenv::ValidateIrDocument(ir_text, info, ir_error)) {
    std::fprintf(stderr,
                 "fenv-schema: invalid live IR: %s\n  file: %s\n  worker log: "
                 "%s\n",
                 ir_error.c_str(), Utf8FromPath(ir_path).c_str(),
                 Utf8FromPath(log_path).c_str());
    release_worker();
    return 1;
  }
  if (info.schema_class_count == 0) {
    std::fprintf(stderr,
                 "fenv-schema: the worker produced 0 schema classes; the "
                 "SchemaSystem probe likely needs updating\n  worker log: %s\n",
                 Utf8FromPath(log_path).c_str());
    release_worker();
    return 1;
  }

  if (!options.out_path.empty()) {
    if (!WriteTextFile(options.out_path, ir_text, error)) {
      std::fprintf(stderr, "fenv-schema: %s\n", error.c_str());
      release_worker();
      return 1;
    }
  }

  release_worker();
  if (!options.unmap && !options.quiet) {
    std::fprintf(stderr,
                 "fenv-schema: the manual map stays in the game process until "
                 "it exits (pass --unmap for a best-effort release)\n");
  }

  ::DeleteFileW(done_path.c_str());

  std::printf("live IR: %s\n", Utf8FromPath(ir_path).c_str());
  if (!options.out_path.empty()) {
    std::printf("copied to: %s\n", Utf8FromPath(options.out_path).c_str());
  }
  std::printf("modules=%u classes=%u fields=%u marker=\"%s\" (%llu bytes)\n",
              info.module_count, info.schema_class_count,
              info.schema_field_count,
              marker.empty() ? "ok" : OneLine(marker).c_str(),
              static_cast<unsigned long long>(ir_text.size()));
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
  } else if (options.command == "dump") {
    exit_code = RunDump(options);
  } else if (options.command == "disasm") {
    exit_code = RunDisasm(options);
  } else {
    std::fprintf(stderr, "fenv-schema: unknown command '%s'\n\n",
                 options.command.c_str());
    PrintUsage();
    exit_code = 2;
  }
  return exit_code;
}
