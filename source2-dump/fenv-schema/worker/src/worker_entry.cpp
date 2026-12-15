/**
 * fenv-schema worker — injected DLL entry point
 *
 * On attach it starts one dump thread, resolves `SchemaSystem_001` through the
 * module's own `CreateInterface`, walks every type scope, scans RTTI, writes
 * `%TEMP%\fenv-ir.json` and signals `%TEMP%\fenv-schema-done`. Then it unloads.
 *
 * Delivery is `fenv-schema dump`: the host-side manual-map injector
 * (`src/injector.cpp`, `--self-inject` covered without a game) maps this
 * image into the client, the walker runs against the synthetic
 * in-memory scope in `fenv-walker-self-test`.
 *
 * Read-only: no hooks, no patches, no writes into game memory.
 */
#include "fenv/ir.hpp"
#include "convars_collector.hpp"
#include "game_probes.hpp"
#include "globals_collector.hpp"
#include "ir_builder.hpp"
#include "ir_json.hpp"
#include "module_list.hpp"
#include "netprops_collector.hpp"
#include "rtti_scan.hpp"
#include "schema_walker.hpp"
#include "seh_memory.hpp"
#include "wire_capture.hpp"
#include "worker_log.hpp"
#include "worker_paths.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <cstdio>
#include <exception>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr wchar_t kIrFileName[] = L"fenv-ir.json";
constexpr wchar_t kDoneFileName[] = L"fenv-schema-done";
constexpr char kLogName[] = "fenv-schema-worker";

using CreateInterfaceFn = void *(*)(const char *, int *);

void *ResolveSchemaSystem() {
  HMODULE module = ::GetModuleHandleA("schemasystem.dll");
  if (module == nullptr) {
    fenv::worker::LogLine("schemasystem.dll is not loaded");
    return nullptr;
  }

  const auto create_interface = reinterpret_cast<CreateInterfaceFn>(
      ::GetProcAddress(module, "CreateInterface"));
  if (create_interface == nullptr) {
    fenv::worker::LogLine("CreateInterface export is missing");
    return nullptr;
  }

  int error = 0;
  void *schema_system = create_interface("SchemaSystem_001", &error);
  if (schema_system == nullptr) {
    fenv::worker::LogLine("SchemaSystem_001 unavailable (error=%d)", error);
    return nullptr;
  }
  fenv::worker::LogLine("SchemaSystem_001 = %p", schema_system);
  return schema_system;
}

// Scans RTTI in every non-system loaded image. Schema modules are included:
// their RTTI is what supplies the C++ parent chain and vtable locations.
std::vector<fenv::worker::RttiRecord>
ScanAllRtti(const std::vector<fenv::worker::LoadedModule> &modules) {
  std::vector<fenv::worker::RttiRecord> records;

  for (const fenv::worker::LoadedModule &module : modules) {
    if (fenv::worker::IsSystemModulePath(module.path))
      continue;
    if (module.size < 0x10000)
      continue;

    std::vector<fenv::worker::RttiClass> classes =
        fenv::worker::ScanRttiModule(module.base, module.size);
    for (fenv::worker::RttiClass &entry : classes) {
      records.push_back(
          fenv::worker::RttiRecord{module.name, std::move(entry)});
    }
    if (!classes.empty()) {
      fenv::worker::LogLine("rtti: %s -> %d classes", module.name.c_str(),
                            static_cast<int>(classes.size()));
    }
  }

  return records;
}

// Reads the PE identity of a LOADED image: `e_lfanew`, then the COFF
// `TimeDateStamp` and the optional-header `SizeOfImage`. These are file facts
// (the loader does not rewrite them), so they equal what the offline
// `scan` reads from the same binaries on disk and feed the same
// `meta.build_id`. Returns false when any read fails; the caller logs.
bool ReadLoadedPeFacts(const fenv::worker::LoadedModule &module,
                       std::uint32_t &timestamp, std::uint32_t &size_of_image) {
  timestamp = 0;
  size_of_image = 0;
  std::uint32_t pe_offset = 0;
  if (!fenv::worker::ReadBytes(module.base + 0x3C, &pe_offset,
                               sizeof(pe_offset)) ||
      pe_offset > 0x1000) {
    return false;
  }
  std::uint32_t signature = 0;
  return fenv::worker::ReadBytes(module.base + pe_offset, &signature,
                                 sizeof(signature)) &&
         fenv::worker::ReadBytes(module.base + pe_offset + 8, &timestamp,
                                 sizeof(timestamp)) &&
         fenv::worker::ReadBytes(module.base + pe_offset + 24 + 56,
                                 &size_of_image, sizeof(size_of_image));
}

// Logs the PE fingerprint of an image a probe relies on. Layout facts are
// build-specific, and the probes never use absolute addresses, but correlating
// a dump with the exact image it came from is what makes a later offset
// mismatch diagnosable instead of mysterious.
void LogModuleFingerprint(const fenv::worker::LoadedModule &module) {
  std::uint32_t timestamp = 0;
  std::uint32_t size_of_image = 0;
  if (!ReadLoadedPeFacts(module, timestamp, size_of_image)) {
    fenv::worker::LogLine("build %s: PE header unreadable",
                          module.name.c_str());
    return;
  }
  fenv::worker::LogLine(
      "build %s: image=0x%X timestamp=0x%08X size=0x%X", module.name.c_str(),
      static_cast<unsigned>(size_of_image), static_cast<unsigned>(timestamp),
      static_cast<unsigned>(module.size));
}

void SignalDone(const char *status) {
  const std::wstring path = fenv::worker::TempPathW(kDoneFileName);
  if (path.empty())
    return;
  fenv::worker::WriteTextFileW(
      path, std::string(status != nullptr ? status : "") + "\n");
}

DWORD WINAPI WorkerThread(void *parameter) {
  const HMODULE module = static_cast<HMODULE>(parameter);

  fenv::worker::LogInit(kLogName);
  fenv::worker::LogLine("fenv-schema worker attached");

  // schemasystem.dll is the module that owns CreateInterface. An injector is
  // expected to inject after it is loaded; wait briefly instead of failing on a
  // race with process startup.
  for (int attempt = 0; attempt < 100; ++attempt) {
    if (::GetModuleHandleA("schemasystem.dll") != nullptr)
      break;
    ::Sleep(100);
  }

  void *schema_system = ResolveSchemaSystem();
  if (schema_system == nullptr) {
    SignalDone("error: SchemaSystem_001 not found");
    fenv::worker::LogShutdown();
    ::FreeLibraryAndExitThread(module, 1);
    return 1;
  }

  fenv::worker::SchemaWalker walker(schema_system);
  const int schema_modules = walker.WalkAllModules();

  // One module snapshot feeds RTTI, the gameplay probes and the descriptor
  // capture: enumerating it three times could see three different module sets.
  const std::vector<fenv::worker::LoadedModule> modules =
      fenv::worker::ListLoadedModules();
  for (const char *name : {"client.dll", "server.dll", "engine2.dll",
                           "networksystem.dll", "schemasystem.dll"}) {
    if (const fenv::worker::LoadedModule *fingerprint_module =
            fenv::worker::FindLoadedModule(modules, name))
      LogModuleFingerprint(*fingerprint_module);
  }
  const std::vector<fenv::worker::RttiRecord> rtti = ScanAllRtti(modules);

  fenv::DumpIR ir;
  fenv::worker::BuildDumpIR(walker, rtti, ir);

  // The IR modules carry only names out of `BuildDumpIR`; fill the PE facts
  // from the loaded images in this process so `meta.build_id` (computed by
  // `Canonicalize` at serialization) equals the offline `scan` of the same
  // binaries. A module whose headers are unreadable keeps zeros and is
  // logged: its `build_id` will then differ from the offline one on purpose.
  for (fenv::ModuleIR &row : ir.modules) {
    const fenv::worker::LoadedModule *loaded =
        fenv::worker::FindLoadedModule(modules, row.name.c_str());
    if (loaded == nullptr) {
      continue;
    }
    std::uint32_t timestamp = 0;
    std::uint32_t size_of_image = 0;
    if (ReadLoadedPeFacts(*loaded, timestamp, size_of_image)) {
      row.pe_timestamp = timestamp;
      row.size_of_image = size_of_image;
    } else {
      fenv::worker::LogLine("build %s: PE facts unreadable, kept zero",
                            row.name.c_str());
    }
  }

  // Engine globals are resolved by documented interface name only (never an
  // RVA). A module that is absent, a name that is not registered or a pointer
  // that fails validation is a counted skip; the collection stays empty rather
  // than carrying a guess. The RTTI rows above are the name source, so a row
  // here always has a matching `rtti_classes` entry.
  //
  // Logging is unconditional: `begin` is emitted before any allocation, `done`
  // runs after a normal return or a caught failure, and every interface emits
  // its own resolved/skip line. A zero-row or aborted collection therefore
  // cannot be mistaken for a binary that never ran this code.
  const std::span<const fenv::worker::InterfaceSpec> globals_specs =
      fenv::worker::DocumentedInterfaces();
  const fenv::worker::GlobalsHost globals_host =
      fenv::worker::MakeProcessGlobalsHost();
  fenv::worker::LogGlobalsBegin(
      static_cast<int>(globals_specs.size()), static_cast<int>(modules.size()),
      static_cast<int>(rtti.size()), globals_host.create_interface != nullptr);

  fenv::worker::GlobalsStats global_stats;
  global_stats.specs = static_cast<int>(globals_specs.size());
  try {
    fenv::worker::GlobalsCollector globals_collector(
        modules, rtti, &walker, globals_host, globals_specs);
    globals_collector.Collect(ir.globals);
    global_stats = globals_collector.stats();
  } catch (const std::exception &error) {
    ir.globals.clear();
    fenv::worker::LogLine("globals: failed stage=collect exception=%s",
                          error.what());
  } catch (...) {
    ir.globals.clear();
    fenv::worker::LogLine("globals: failed stage=collect exception=unknown");
  }

  // A globals row must not name a module the IR does not carry: a consumer
  // attaches rows through `modules[]`, and a module with no schema/RTTI row
  // would otherwise make the row unattributable.
  for (const fenv::GlobalIR &row : ir.globals) {
    bool known = false;
    for (const fenv::ModuleIR &module_entry : ir.modules) {
      if (module_entry.name == row.module) {
        known = true;
        break;
      }
    }
    if (!known) {
      fenv::ModuleIR new_module;
      new_module.name = row.module;
      ir.modules.push_back(std::move(new_module));
    }
  }
  fenv::worker::LogGlobalsDone(global_stats);

  // Console variables are enumerated through the documented `ICvar` lookup
  // path only (`VEngineCvar007` from tier0.dll, slots 18/19/44). Every engine
  // read is SEH-guarded and fail-closed: a missing module, singleton, vtable
  // slot or record is a counted skip, and a fault in any vtable call aborts
  // the walk keeping the rows emitted so far. Value access is STATUS-ONLY:
  // no slot yields the value or declared type. Log lines are unconditional so
  // a zero-row dump cannot be mistaken for code that never ran.
  fenv::worker::ConVarHost convar_host =
      fenv::worker::MakeProcessConVarHost();
  fenv::worker::LogConVarsBegin(convar_host.resolve_singleton != nullptr);
  fenv::worker::ConVarCollector convar_collector(modules, convar_host);
  convar_collector.Collect(ir.convars);
  fenv::worker::LogConVarsDone(convar_collector.stats());

  // Flattened serializers live in networksystem.dll, not in SchemaSystem.
  // Resolution is by interface name only (no RVA); an unavailable module or an
  // empty set is a zero-row result, never a failure of the schema dump.
  int netprop_rows = 0;
  void *flattened_serializers =
      fenv::worker::NetpropsCollector::ResolveSingleton();
  if (flattened_serializers != nullptr) {
    fenv::worker::NetpropsCollector collector(flattened_serializers);
    collector.Collect(ir.netprops);
    const fenv::worker::NetpropsStats &stats = collector.stats();
    netprop_rows = stats.rows;
    fenv::worker::LogLine(
        "netprops: rows=%d serializers=%d permutations=%d pages=%d "
        "page_errors=%d page_entries=%d duplicate_entries=%d cycles=%d "
        "invalid_serializers=%d truncated_chains=%d fields=%d "
        "invalid_fields=%d unreadable_strings=%d user_group_missing=%d "
        "encoder_unavailable=%d bitcount_unavailable=%d callback_truncated=%d",
        stats.rows, stats.serializers, stats.permutations, stats.pages,
        stats.page_errors, stats.page_entries, stats.duplicate_entries,
        stats.cycles, stats.invalid_serializers, stats.truncated_chains,
        stats.fields, stats.invalid_fields, stats.unreadable_strings,
        stats.user_group_missing, stats.encoder_unavailable,
        stats.bitcount_unavailable, stats.callback_truncated);
  }

  // Read-only gameplay observation. Every probe emits a row even when it could
  // not run, so the IR distinguishes "absent" from "not attempted".
  fenv::worker::GameProbeContext probe_context;
  probe_context.modules = &modules;
  probe_context.walker = &walker;
  fenv::worker::GameProbeOutput probe_output;
  fenv::worker::RunGameProbes(probe_context, probe_output);
  ir.probes = std::move(probe_output.probes);

  // Embedded FileDescriptorProto blobs are the live input for wire message ids.
  fenv::worker::WireCaptureStats wire_stats;
  fenv::worker::CaptureWireDescriptors(modules, ir.wire, wire_stats);
  ir.probes.push_back(fenv::worker::ProbeWireDescriptors(
      static_cast<std::uint32_t>(ir.wire.size()),
      static_cast<std::uint32_t>(wire_stats.modules_scanned),
      static_cast<std::uint32_t>(wire_stats.rejected + wire_stats.oversized)));

  // Write the raw blobs next to the IR as `<module>__<name>.bin`, the form
  // `fenv-codegen --emit wire-ids` scans for. The IR row always keeps the
  // digest and the base64 copy, so a failed write degrades the handoff without
  // invalidating the dump (it is counted and logged).
  int wire_files = 0;
  int wire_write_failures = 0;
  for (fenv::WireBlobIR &blob : ir.wire) {
    const std::string base =
        fenv::worker::SanitizeFileName(blob.module.c_str()) + "__" +
        fenv::worker::SanitizeFileName(blob.name.c_str()) + ".bin";
    const std::wstring wide_name(base.begin(), base.end());
    const std::wstring path =
        fenv::worker::TempSubdirectoryFileW(L"fenv-wire", wide_name.c_str());
    if (path.empty() || !fenv::worker::WriteBinaryFileW(path, blob.data)) {
      ++wire_write_failures;
      continue;
    }
    blob.file = "fenv-wire/" + base;
    ++wire_files;
  }
  // The raw copies are worker-side only; the JSON carries `data_base64`.
  for (fenv::WireBlobIR &blob : ir.wire)
    blob.data.clear();

  for (const fenv::ProbeIR &probe : ir.probes) {
    fenv::worker::LogLine(
        "probe %s: status=%s reason=%s observed=%u resolved=%u skipped=%u "
        "anchors=%d",
        probe.name.c_str(), fenv::ToString(probe.status), probe.reason.c_str(),
        probe.observed, probe.resolved, probe.skipped,
        static_cast<int>(probe.anchors.size()));
  }
  fenv::worker::LogLine(
      "wire: blobs=%d bytes=%d modules=%d candidates=%d rejected=%d "
      "duplicates=%d oversized=%d unreadable=%d files=%d write_failures=%d",
      wire_stats.blobs, static_cast<int>(wire_stats.bytes),
      wire_stats.modules_scanned, wire_stats.candidates, wire_stats.rejected,
      wire_stats.duplicates, wire_stats.oversized, wire_stats.unreadable,
      wire_files, wire_write_failures);

  const std::string json = fenv::Serialize(ir, /*pretty=*/true);
  const std::wstring output_path = fenv::worker::TempPathW(kIrFileName);
  if (output_path.empty() || !fenv::worker::WriteTextFileW(output_path, json)) {
    fenv::worker::LogLine("failed to write fenv-ir.json");
    SignalDone("error: cannot write fenv-ir.json");
    fenv::worker::LogShutdown();
    ::FreeLibraryAndExitThread(module, 1);
    return 1;
  }

  char summary[400];
  std::snprintf(
      summary, sizeof(summary),
      "ok modules=%d classes=%d fields=%d statics=%d enums=%d "
      "rtti=%d globals=%d convars=%d netprops=%d probes=%d wire=%d bytes=%d",
      schema_modules, static_cast<int>(ir.classes.size()),
      static_cast<int>(ir.fields.size()), static_cast<int>(ir.statics.size()),
      static_cast<int>(ir.enums.size()),
      static_cast<int>(ir.rtti_classes.size()),
      static_cast<int>(ir.globals.size()), static_cast<int>(ir.convars.size()),
      netprop_rows,
      static_cast<int>(ir.probes.size()), static_cast<int>(ir.wire.size()),
      static_cast<int>(json.size()));
  fenv::worker::LogLine("%s", summary);
  SignalDone(summary);

  fenv::worker::LogShutdown();
  ::FreeLibraryAndExitThread(module, 0);
  return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    ::DisableThreadLibraryCalls(module);
    // Raw Win32 thread: DllMain runs under the loader lock, so no CRT thread
    // machinery is used here.
    HANDLE thread =
        ::CreateThread(nullptr, 0, &WorkerThread, module, 0, nullptr);
    if (thread != nullptr)
      ::CloseHandle(thread);
  }
  return TRUE;
}
